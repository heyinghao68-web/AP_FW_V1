/*****************************************************************************
 * USB CDC ACM class request declarations for N32L40x
 ****************************************************************************/
#ifndef __USB_PROP_H__
#define __USB_PROP_H__
#include "stdint.h"
#include "usb_core.h"

/* CDC class-specific request codes (USB CDC PSTN spec 1.20, table 13) */
typedef enum
{
    CDC_SEND_ENCAPSULATED_COMMAND = 0x00,
    CDC_GET_ENCAPSULATED_RESPONSE = 0x01,
    CDC_SET_COMM_FEATURE          = 0x02,
    CDC_GET_COMM_FEATURE          = 0x03,
    CDC_CLEAR_COMM_FEATURE        = 0x04,
    CDC_SET_LINE_CODING           = 0x20,
    CDC_GET_LINE_CODING           = 0x21,
    CDC_SET_CONTROL_LINE_STATE    = 0x22,
    CDC_SEND_BREAK                = 0x23,
} CDC_REQUESTS;

/* CDC line coding structure (7 bytes on the wire, see CDC PSTN 6.3.11) */
typedef struct
{
    uint32_t bitrate;     /* Data terminal rate, in bits per second */
    uint8_t  format;      /* 0 = 1 stop bit, 1 = 1.5, 2 = 2 stop bits */
    uint8_t  parity;      /* 0 = None, 1 = Odd, 2 = Even, 3 = Mark, 4 = Space */
    uint8_t  datatype;    /* Data bits (5,6,7,8 or 16) */
} CDC_LineCoding_t;

extern CDC_LineCoding_t CDC_LineCoding;
extern uint16_t         CDC_ControlLineState;

/* DEVICE_PROP callbacks (assigned in Device_Property in usb_prop.c).
 * Names retained with "CustomHID_" prefix only so existing references in the
 * USB library keep linking; the implementations are CDC-specific.            */
void       CustomHID_init(void);
void       CustomHID_Reset(void);
void       CustomHID_SetConfiguration(void);
void       CustomHID_SetDeviceAddress(void);
void       CustomHID_Status_In(void);
void       CustomHID_Status_Out(void);
USB_Result CustomHID_Data_Setup(uint8_t);
USB_Result CustomHID_NoData_Setup(uint8_t);
USB_Result CustomHID_Get_Interface_Setting(uint8_t Interface, uint8_t AlternateSetting);
uint8_t*   CustomHID_GetDeviceDescriptor(uint16_t);
uint8_t*   CustomHID_GetConfigDescriptor(uint16_t);
uint8_t*   CustomHID_GetStringDescriptor(uint16_t);

#define CustomHID_GetConfiguration   USB_ProcessNop
#define CustomHID_GetInterface       USB_ProcessNop
#define CustomHID_SetInterface       USB_ProcessNop
#define CustomHID_GetStatus          USB_ProcessNop
#define CustomHID_ClearFeature       USB_ProcessNop
#define CustomHID_SetEndPointFeature USB_ProcessNop
#define CustomHID_SetDeviceFeature   USB_ProcessNop

#endif /* __USB_PROP_H__ */
