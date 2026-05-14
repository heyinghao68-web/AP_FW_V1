/*****************************************************************************
 * USB CDC ACM descriptors for N32L40x
 *
 * VID/PID: 0x0483 / 0x5740  (STMicro CDC virtual COM port - for dev/test only)
 *
 * Configuration descriptor layout (67 bytes total):
 *   Configuration (9)
 *   IAD                          (8)   -> Win10+ auto usbser.sys binding
 *   Interface 0 - CDC Comm class (9)
 *     CDC Header  functional     (5)
 *     CDC ACM     functional     (4)
 *     CDC Union   functional     (5)
 *     CDC CallMgmt functional    (5)
 *     EP1 IN  (Interrupt notify) (7)
 *   Interface 1 - CDC Data class (9)
 *     EP2 OUT (Bulk data)        (7)
 *     EP2 IN  (Bulk data)        (7)
 ****************************************************************************/
#include "usb_lib.h"
#include "usb_desc.h"
#include "usb_conf.h"
#include "app_config.h"

/* ------------------------------------------------------------------------- */
/* Device descriptor                                                          */
/* ------------------------------------------------------------------------- */
const uint8_t CDC_DeviceDescriptor[CDC_SIZ_DEVICE_DESC] = {
    0x12,                         /* bLength */
    USB_DEVICE_DESCRIPTOR_TYPE,   /* bDescriptorType */
    0x00, 0x02,                   /* bcdUSB     = 2.00 */
    0xEF,                         /* bDeviceClass    = Misc */
    0x02,                         /* bDeviceSubClass = Common Class */
    0x01,                         /* bDeviceProtocol = IAD            */
    0x40,                         /* bMaxPacketSize0 = 64             */
    0x83, 0x04,                   /* idVendor  = 0x0483 (STMicro)     */
    0x40, 0x57,                   /* idProduct = 0x5740 (Virtual COM) */
    0x00, 0x02,                   /* bcdDevice = 2.00                 */
    1,                            /* iManufacturer */
    2,                            /* iProduct      */
    3,                            /* iSerialNumber */
    0x01                          /* bNumConfigurations */
};

/* ------------------------------------------------------------------------- */
/* Configuration + interfaces + functional + endpoints                        */
/* ------------------------------------------------------------------------- */
const uint8_t CDC_ConfigDescriptor[CDC_SIZ_CONFIG_DESC] = {
    /* ----- Configuration Descriptor (9 bytes) ----- */
    0x09,                                 /* bLength */
    USB_CONFIGURATION_DESCRIPTOR_TYPE,
    CDC_SIZ_CONFIG_DESC, 0x00,            /* wTotalLength */
    0x02,                                 /* bNumInterfaces = 2 (Comm + Data) */
    0x01,                                 /* bConfigurationValue */
    0x00,                                 /* iConfiguration */
    0x80,                                 /* bmAttributes = bus powered */
    0xFA,                                 /* bMaxPower = 500 mA */

    /* ----- IAD (8 bytes) - required by Windows 10+ for usbser.sys -----     */
    0x08,                                 /* bLength */
    USB_IAD_DESCRIPTOR_TYPE,              /* bDescriptorType = IAD (0x0B) */
    0x00,                                 /* bFirstInterface = 0 */
    0x02,                                 /* bInterfaceCount = 2 */
    0x02,                                 /* bFunctionClass    = CDC */
    0x02,                                 /* bFunctionSubClass = ACM */
    0x01,                                 /* bFunctionProtocol = AT */
    0x00,                                 /* iFunction */

    /* ----- Interface 0 : Communication Class (9 bytes) ----- */
    0x09,
    USB_INTERFACE_DESCRIPTOR_TYPE,
    0x00,                                 /* bInterfaceNumber */
    0x00,                                 /* bAlternateSetting */
    0x01,                                 /* bNumEndpoints = 1 (interrupt IN) */
    0x02,                                 /* bInterfaceClass    = CDC Comm */
    0x02,                                 /* bInterfaceSubClass = ACM */
    0x01,                                 /* bInterfaceProtocol = AT commands */
    0x00,                                 /* iInterface */

    /* ----- CDC Header Functional Descriptor (5 bytes) ----- */
    0x05,
    CDC_CS_INTERFACE,
    CDC_FD_HEADER,
    0x10, 0x01,                           /* bcdCDC = 1.10 */

    /* ----- CDC Call Management Functional Descriptor (5 bytes) ----- */
    0x05,
    CDC_CS_INTERFACE,
    CDC_FD_CALL_MGMT,
    0x00,                                 /* bmCapabilities = no call mgmt */
    0x01,                                 /* bDataInterface = 1 */

    /* ----- CDC ACM Functional Descriptor (4 bytes) ----- */
    0x04,
    CDC_CS_INTERFACE,
    CDC_FD_ACM,
    0x02,                                 /* bmCapabilities = supports
                                             SET/GET_LINE_CODING +
                                             SET_CONTROL_LINE_STATE */

    /* ----- CDC Union Functional Descriptor (5 bytes) ----- */
    0x05,
    CDC_CS_INTERFACE,
    CDC_FD_UNION,
    0x00,                                 /* bMasterInterface = 0 */
    0x01,                                 /* bSlaveInterface  = 1 */

    /* ----- Endpoint 1 IN - Interrupt notification (7 bytes) ----- */
    0x07,
    USB_ENDPOINT_DESCRIPTOR_TYPE,
    0x81,                                 /* bEndpointAddress = EP1 IN */
    0x03,                                 /* bmAttributes = Interrupt */
    CDC_NOTIFY_PACKET_SIZE, 0x00,         /* wMaxPacketSize = 8 */
    0xFF,                                 /* bInterval = 255 ms */

    /* ----- Interface 1 : CDC Data Class (9 bytes) ----- */
    0x09,
    USB_INTERFACE_DESCRIPTOR_TYPE,
    0x01,                                 /* bInterfaceNumber */
    0x00,                                 /* bAlternateSetting */
    0x02,                                 /* bNumEndpoints = 2 (bulk IN/OUT) */
    0x0A,                                 /* bInterfaceClass = CDC Data */
    0x00,                                 /* bInterfaceSubClass */
    0x00,                                 /* bInterfaceProtocol */
    0x00,                                 /* iInterface */

    /* ----- Endpoint 2 OUT - Bulk data RX (7 bytes) ----- */
    0x07,
    USB_ENDPOINT_DESCRIPTOR_TYPE,
    0x02,                                 /* bEndpointAddress = EP2 OUT */
    0x02,                                 /* bmAttributes = Bulk */
    CDC_DATA_PACKET_SIZE, 0x00,           /* wMaxPacketSize = 64 */
    0x00,                                 /* bInterval (ignored for bulk) */

    /* ----- Endpoint 2 IN - Bulk data TX (7 bytes) ----- */
    0x07,
    USB_ENDPOINT_DESCRIPTOR_TYPE,
    0x82,                                 /* bEndpointAddress = EP2 IN */
    0x02,                                 /* bmAttributes = Bulk */
    CDC_DATA_PACKET_SIZE, 0x00,           /* wMaxPacketSize = 64 */
    0x00
};

/* ------------------------------------------------------------------------- */
/* String descriptors                                                         */
/* ------------------------------------------------------------------------- */

/* LangID = 0x0409 (US English) */
const uint8_t CDC_StringLangID[CDC_SIZ_STRING_LANGID] = {
    CDC_SIZ_STRING_LANGID,
    USB_STRING_DESCRIPTOR_TYPE,
    0x09, 0x04
};

/* Manufacturer string. Length must match CDC_SIZ_STRING_VENDOR (38 bytes). */
const uint8_t CDC_StringVendor[CDC_SIZ_STRING_VENDOR] = {
    CDC_SIZ_STRING_VENDOR,
    USB_STRING_DESCRIPTOR_TYPE,
    'A',0, 'p',0, 'p',0, 'l',0, 'e',0, ' ',0, 'I',0, 'n',0, 'c',0, '.',0,
    0,0,  0,0,  0,0,  0,0,  0,0,  0,0,  0,0,  0,0
};

/* Product name shown by Windows / macOS in COM port description.            */
const uint8_t CDC_StringProduct[CDC_SIZ_STRING_PRODUCT] = {
    CDC_SIZ_STRING_PRODUCT,
    USB_STRING_DESCRIPTOR_TYPE,
    'A',0, 'i',0, 'r',0, 'P',0, 'o',0, 'd',0, ' ',0,
    'C',0, 'a',0, 's',0, 'e',0,
    0,0,  0,0,  0,0,  0,0,  0,0
};

/* Serial number string - app_comm.c overwrites bytes 2..41 from flash SN.   */
uint8_t CustomHID_StringSerial[CDC_SIZ_STRING_SERIAL] = {
    CDC_SIZ_STRING_SERIAL,
    USB_STRING_DESCRIPTOR_TYPE,
    STR_USB_SN
};
