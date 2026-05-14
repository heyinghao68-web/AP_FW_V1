/*****************************************************************************
 * USB CDC ACM bulk endpoint callbacks + RX/TX FIFOs for N32L40x
 *
 * Endpoint usage:
 *   EP2 OUT : bulk RX from host  -> EP2_OUT_Callback drains PMA into rx_fifo
 *   EP2 IN  : bulk TX to   host  -> cdc_send() pushes into tx_fifo, then
 *                                   EP2_IN_Callback / cdc_send pump bytes
 *                                   out in 64-byte chunks driven by USB IRQ
 *
 * Both directions are non-blocking. Callers push/pop bytes; the USB ISR
 * shuttles them to/from PMA.
 ****************************************************************************/
#include "hw_config.h"
#include "usb_lib.h"
#include "usb_conf.h"
#include "usb_pwr.h"
#include "usb_istr.h"
#include <string.h>

/* ---------- RX side: ring buffer filled in EP2 OUT ISR ----------------- */

#define CDC_RX_FIFO_SIZE 512    /* must be a power of 2 */

static volatile uint8_t  cdc_rx_buf[CDC_RX_FIFO_SIZE];
static volatile uint16_t cdc_rx_head = 0;
static volatile uint16_t cdc_rx_tail = 0;

/* ---------- TX side: ring buffer drained by EP2 IN ISR ----------------- */

#define CDC_TX_FIFO_SIZE 512    /* must be a power of 2 */

static volatile uint8_t  cdc_tx_buf[CDC_TX_FIFO_SIZE];
static volatile uint16_t cdc_tx_head = 0;  /* producer (cdc_send) */
static volatile uint16_t cdc_tx_tail = 0;  /* consumer (cdc_tx_kick) */

static volatile uint8_t  cdc_tx_busy    = 0;  /* an EP2 IN transfer is in flight */
static volatile uint8_t  cdc_tx_need_zlp = 0; /* terminate full-size last packet */

/* ---------- Helpers ---------------------------------------------------- */

static inline uint16_t cdc_rx_count(void) { return (uint16_t)(cdc_rx_head - cdc_rx_tail); }
static inline uint16_t cdc_rx_free(void)  { return (uint16_t)(CDC_RX_FIFO_SIZE - cdc_rx_count()); }
static inline uint16_t cdc_tx_count(void) { return (uint16_t)(cdc_tx_head - cdc_tx_tail); }
static inline uint16_t cdc_tx_free(void)  { return (uint16_t)(CDC_TX_FIFO_SIZE - cdc_tx_count()); }

/* Move one packet's worth (up to 64 bytes) of TX FIFO -> PMA, arm EP2 IN.   */
static void cdc_tx_kick(void)
{
    uint16_t n;
    uint16_t i;
    uint8_t  tmp[CDC_DATA_PACKET_SIZE];

    if (cdc_tx_busy) return;            /* will be re-entered from EP2_IN cb */

    if (cdc_tx_count() == 0)
    {
        if (cdc_tx_need_zlp)
        {
            cdc_tx_need_zlp = 0;
            cdc_tx_busy     = 1;
            USB_SetEpTxCnt(ENDP2, 0);
            SetEPTxStatus(ENDP2, EP_TX_VALID);
        }
        return;
    }

    n = cdc_tx_count();
    if (n > CDC_DATA_PACKET_SIZE) n = CDC_DATA_PACKET_SIZE;

    for (i = 0; i < n; i++)
    {
        tmp[i] = cdc_tx_buf[cdc_tx_tail & (CDC_TX_FIFO_SIZE - 1)];
        cdc_tx_tail++;
    }

    USB_CopyUserToPMABuf(tmp, ENDP2_TXADDR, n);
    USB_SetEpTxCnt(ENDP2, n);
    cdc_tx_busy = 1;
    SetEPTxStatus(ENDP2, EP_TX_VALID);

    /* If this packet is full-size and the FIFO is now empty, schedule a
     * zero-length packet next round so the host doesn't keep buffering.    */
    cdc_tx_need_zlp = (n == CDC_DATA_PACKET_SIZE && cdc_tx_count() == 0) ? 1 : 0;
}

/* ---------- Endpoint callbacks (called from USB ISR) ------------------- */

void EP2_OUT_Callback(void)
{
    uint16_t n = USB_GetEpRxCnt(ENDP2);
    uint8_t  tmp[CDC_DATA_PACKET_SIZE];
    uint16_t i;

    if (n > CDC_DATA_PACKET_SIZE) n = CDC_DATA_PACKET_SIZE;

    USB_CopyPMAToUserBuf(tmp, ENDP2_RXADDR, n);

    for (i = 0; i < n; i++)
    {
        if (cdc_rx_free() == 0) break;
        cdc_rx_buf[cdc_rx_head & (CDC_RX_FIFO_SIZE - 1)] = tmp[i];
        cdc_rx_head++;
    }

    SetEPRxStatus(ENDP2, EP_RX_VALID);
}

void EP2_IN_Callback(void)
{
    cdc_tx_busy = 0;
    cdc_tx_kick();
}

/* ---------- Public API (declared in hw_config.h) ----------------------- */

void cdc_reset(void)
{
    cdc_rx_head     = 0;
    cdc_rx_tail     = 0;
    cdc_tx_head     = 0;
    cdc_tx_tail     = 0;
    cdc_tx_busy     = 0;
    cdc_tx_need_zlp = 0;
}

uint16_t cdc_recv(uint8_t* dst, uint16_t maxlen)
{
    uint16_t i;
    uint16_t avail = cdc_rx_count();
    uint16_t n     = (avail < maxlen) ? avail : maxlen;
    for (i = 0; i < n; i++)
    {
        dst[i] = cdc_rx_buf[cdc_rx_tail & (CDC_RX_FIFO_SIZE - 1)];
        cdc_rx_tail++;
    }
    return n;
}

uint16_t cdc_recv_avail(void)
{
    return cdc_rx_count();
}

/**
 * @brief  Push @p len bytes into the CDC TX FIFO. Returns the number of
 *         bytes actually queued (less than @p len if FIFO was full).
 *         Non-blocking; safe from main loop or ISR.
 *         Silently drops everything if USB isn't configured yet.
 */
uint8_t cdc_send(const uint8_t* buf, uint16_t len)
{
    uint16_t i;
    uint16_t room;

    if (bDeviceState != CONFIGURED) return 0;
    if (len == 0)                   return 1;

    room = cdc_tx_free();
    if (room == 0) return 0;
    if (len > room) len = room;

    for (i = 0; i < len; i++)
    {
        cdc_tx_buf[cdc_tx_head & (CDC_TX_FIFO_SIZE - 1)] = buf[i];
        cdc_tx_head++;
    }

    /* Kick the bulk-IN pipeline if it isn't already running. */
    if (!cdc_tx_busy) cdc_tx_kick();
    return 1;
}

/**
 * @brief  Non-zero while any TX is still in the FIFO or PMA waiting to be
 *         sent to the host. Useful only if a caller wants to ensure data is
 *         flushed before shutting USB down; do NOT busy-wait on this from
 *         normal paths - it can take milliseconds.
 */
uint8_t cdc_tx_in_progress(void)
{
    return (cdc_tx_busy || cdc_tx_count() != 0);
}
