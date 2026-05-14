/*****************************************************************************
 * USB CDC ACM Virtual COM Port configuration for N32L40x
 *
 * Endpoint layout:
 *   EP0  : Control IN/OUT
 *   EP1  : Interrupt IN  (CDC notification, 8 bytes, optional use)
 *   EP2  : Bulk OUT      (CDC data RX from host)  + Bulk IN (CDC data TX to host)
 *
 * PMA (Packet Memory Area) layout (offsets in PMA, 384 bytes used of ~512):
 *   0x000 - 0x03F : BTABLE (8 bytes per physical endpoint x 3 = 24 bytes, reserved 64)
 *   0x040 - 0x07F : EP0 RX (64 bytes)
 *   0x080 - 0x0BF : EP0 TX (64 bytes)
 *   0x0C0 - 0x0C7 : EP1 TX (8  bytes, interrupt notification)
 *   0x100 - 0x13F : EP2 RX (64 bytes, bulk OUT data)
 *   0x140 - 0x17F : EP2 TX (64 bytes, bulk IN  data)
 ****************************************************************************/
#ifndef __USB_CONF_H__
#define __USB_CONF_H__

/*-------------------------------------------------------------*/
/* EP_NUM */
/* defines how many endpoints are used by the device */
/*-------------------------------------------------------------*/
#define EP_NUM (3)   /* EP0, EP1, EP2 */

/*-------------------------------------------------------------*/
/* --------------   Buffer Description Table  -----------------*/
/*-------------------------------------------------------------*/
#define BTABLE_ADDRESS (0x00)

/* EP0 control */
#define ENDP0_RXADDR (0x40)
#define ENDP0_TXADDR (0x80)

/* EP1 interrupt IN  - CDC notification (SerialState etc.) */
#define ENDP1_TXADDR (0xC0)

/* EP2 bulk OUT - CDC data from host */
#define ENDP2_RXADDR (0x100)
/* EP2 bulk IN  - CDC data to host */
#define ENDP2_TXADDR (0x140)

/* CDC bulk endpoint max packet size (USB FS) */
#define CDC_DATA_PACKET_SIZE     (64)
/* CDC notification endpoint max packet size */
#define CDC_NOTIFY_PACKET_SIZE   (8)

/*-------------------------------------------------------------*/
/* -------------------   STS events  -------------------------*/
/*-------------------------------------------------------------*/
#define IMR_MSK (CTRL_CTRSM | CTRL_WKUPM | CTRL_SUSPDM | CTRL_ERRORM | CTRL_SOFM \
                 | CTRL_ESOFM | CTRL_RSTM)

/* CTR service routines associated to defined endpoints.
 * EP1_IN  : CDC notification complete (rarely used, leave as NOP)
 * EP2_OUT : CDC data received from host  -> handled in usb_endp.c
 * EP2_IN  : CDC data sent to host        -> handled in usb_endp.c
 */
#define EP1_IN_Callback  USB_ProcessNop
#define EP3_IN_Callback  USB_ProcessNop
#define EP4_IN_Callback  USB_ProcessNop
#define EP5_IN_Callback  USB_ProcessNop
#define EP6_IN_Callback  USB_ProcessNop
#define EP7_IN_Callback  USB_ProcessNop

#define EP1_OUT_Callback USB_ProcessNop
#define EP3_OUT_Callback USB_ProcessNop
#define EP4_OUT_Callback USB_ProcessNop
#define EP5_OUT_Callback USB_ProcessNop
#define EP6_OUT_Callback USB_ProcessNop
#define EP7_OUT_Callback USB_ProcessNop
/* EP2_IN_Callback / EP2_OUT_Callback : defined in usb_endp.c */

#endif /*__USB_CONF_H__*/
