/*****************************************************************************
 * USB CDC ACM descriptor declarations for N32L40x
 ****************************************************************************/
#ifndef __USB_DESC_H__
#define __USB_DESC_H__
#include "stdint.h"

/* Standard descriptor type codes */
#define USB_DEVICE_DESCRIPTOR_TYPE        0x01
#define USB_CONFIGURATION_DESCRIPTOR_TYPE 0x02
#define USB_STRING_DESCRIPTOR_TYPE        0x03
#define USB_INTERFACE_DESCRIPTOR_TYPE     0x04
#define USB_ENDPOINT_DESCRIPTOR_TYPE      0x05
#define USB_IAD_DESCRIPTOR_TYPE           0x0B  /* Interface Association Descriptor */

/* CDC class-specific descriptor types */
#define CDC_CS_INTERFACE                  0x24
#define CDC_CS_ENDPOINT                   0x25

/* CDC functional descriptor subtypes */
#define CDC_FD_HEADER                     0x00
#define CDC_FD_CALL_MGMT                  0x01
#define CDC_FD_ACM                        0x02
#define CDC_FD_UNION                      0x06

/* Descriptor sizes */
#define CDC_SIZ_DEVICE_DESC               18
/* 9 (config) + 8 (IAD) + 9 + 5 + 5 + 4 + 5 + 7 (comm intf+functional+ep)
 * + 9 + 7 + 7 (data intf + 2 bulk eps) = 75 bytes                            */
#define CDC_SIZ_CONFIG_DESC               75
#define CDC_SIZ_STRING_LANGID             4
#define CDC_SIZ_STRING_VENDOR             38
#define CDC_SIZ_STRING_PRODUCT            34
#define CDC_SIZ_STRING_SERIAL             (26 + 16)

#define STANDARD_ENDPOINT_DESC_SIZE       0x09

/* Descriptor blobs (defined in usb_desc.c) */
extern const uint8_t CDC_DeviceDescriptor[CDC_SIZ_DEVICE_DESC];
extern const uint8_t CDC_ConfigDescriptor[CDC_SIZ_CONFIG_DESC];
extern const uint8_t CDC_StringLangID[CDC_SIZ_STRING_LANGID];
extern const uint8_t CDC_StringVendor[CDC_SIZ_STRING_VENDOR];
extern const uint8_t CDC_StringProduct[CDC_SIZ_STRING_PRODUCT];

/* String serial - kept under legacy name because app_comm.c writes to it */
extern uint8_t CustomHID_StringSerial[CDC_SIZ_STRING_SERIAL];

#endif /* __USB_DESC_H__ */
