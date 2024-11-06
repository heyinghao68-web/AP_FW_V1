/*****************************************************************************
 * Copyright (c) 2022, Nations Technologies Inc.
 *
 * All rights reserved.
 * ****************************************************************************
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * - Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the disclaimer below.
 *
 * Nations' name may not be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * DISCLAIMER: THIS SOFTWARE IS PROVIDED BY NATIONS "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT ARE
 * DISCLAIMED. IN NO EVENT SHALL NATIONS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * ****************************************************************************/

/**
 * @file usb_desc.c
 * @author Nations
 * @version v1.2.0
 *
 * @copyright Copyright (c) 2022, Nations Technologies Inc. All rights reserved.
 */
#include "usb_lib.h"
#include "usb_desc.h"
#include "app_config.h"

/* USB Standard Device Descriptor */
const uint8_t CustomHID_DeviceDescriptor[CUSTOMHID_SIZ_DEVICE_DESC] = {
    0x12,                       /*bLength */
    USB_DEVICE_DESCRIPTOR_TYPE, /*bDescriptorType*/
    0x00,                       /*bcdUSB */
    0x02,
    0x00, /*bDeviceClass*/
    0x00, /*bDeviceSubClass*/
    0x00, /*bDeviceProtocol*/
    0x40, /*bMaxPacketSize40*/
    0xAC, /*idVendor (0x05AC)*/
    0x05,
    0x93, /*idProduct = (0x1393)*/
    0x13,
    0x00, /*bcdDevice rel. 2.00*/
    0x02,
    1,   /*Index of string descriptor describing
                       manufacturer */
    2,   /*Index of string descriptor describing
                      product*/
    3,   /*Index of string descriptor describing the
                      device serial number */
    0x01 /*bNumConfigurations*/
};       /* CustomHID_DeviceDescriptor */

/* USB Configuration Descriptor */
/*   All Descriptors (Configuration, Interface, Endpoint, Class, Vendor */
const uint8_t CustomHID_ConfigDescriptor[CUSTOMHID_SIZ_CONFIG_DESC] = {
    0x09,                              /* bLength: Configuration Descriptor size */
    USB_CONFIGURATION_DESCRIPTOR_TYPE, /* bDescriptorType: Configuration */
    CUSTOMHID_SIZ_CONFIG_DESC,
    /* wTotalLength: Bytes returned */
    0x00,
    0x01, /* bNumInterfaces: 1 interface */
    0x01, /* bConfigurationValue: Configuration value */
    0x00, /* iConfiguration: Index of string descriptor describing
                         the configuration*/
    0x80, /* bmAttributes:  Self powered */
    0xFA, /* MaxPower 500 mA: this current is used for detecting Vbus */

    /************** Descriptor of Custom HID interface ****************/
    /* 09 */
    0x09,                          /* bLength: Interface Descriptor size */
    USB_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType: Interface descriptor type */
    0x00,                          /* bInterfaceNumber: Number of Interface */
    0x00,                          /* bAlternateSetting: Alternate setting */
    0x02,                          /* bNumEndpoints */
    0x03,                          /* bInterfaceClass: HID */
    0x00,                          /* bInterfaceSubClass : 1=BOOT, 0=no boot */
    0x00,                          /* nInterfaceProtocol : 0=none, 1=keyboard, 2=mouse */
    0,                             /* iInterface: Index of string descriptor */
    /******************** Descriptor of Custom HID HID ********************/
    /* 18 */
    0x09,                /* bLength: HID Descriptor size */
    HID_DESCRIPTOR_TYPE, /* bDescriptorType: HID */
    0x11,                /* bcdHID: HID Class Spec release number */
    0x01,
    0x00,                      /* bCountryCode: Hardware target country */
    0x01,                      /* bNumDescriptors: Number of HID class descriptors to follow */
    0x22,                      /* bDescriptorType */
    CUSTOMHID_SIZ_REPORT_DESC, /* wItemLength: Total length of Report descriptor */
    0x00,
    /******************** Descriptor of Custom HID endpoints ******************/
    /* 27 */
    0x07,                         /* bLength: Endpoint Descriptor size */
    USB_ENDPOINT_DESCRIPTOR_TYPE, /* bDescriptorType: */

    0x81, /* bEndpointAddress: Endpoint Address (IN) */
    0x03, /* bmAttributes: Interrupt endpoint */
    0x08, /* wMaxPacketSize: 8 Bytes max */
    0x00,
    0x20, /* bInterval: Polling Interval (0x0A=10 ms) */
    /* 34 */

    0x07,                         /* bLength: Endpoint Descriptor size */
    USB_ENDPOINT_DESCRIPTOR_TYPE, /* bDescriptorType: */
                                  /* Endpoint descriptor type */
    0x01,                         /* bEndpointAddress: */
                                  /* Endpoint Address (OUT) */
    0x03,                         /* bmAttributes: Interrupt endpoint */
    0x40,                         /* wMaxPacketSize: 8 Bytes max  */
    0x00,
    0x20, /* bInterval: Polling Interval (0x0A=20 ms) */
          /* 41 */
};        /* CustomHID_ConfigDescriptor */
const uint8_t CustomHID_ReportDescriptor[CUSTOMHID_SIZ_REPORT_DESC] = {
    0x06, 0x00,
    0xff, 0x09,
    0x01, 0xa1,
    0x01, 0x15,
    0x00, 0x26, 
    0xff, 0x00, 
    0x75, 0x08, 
    0x95, 0x08,
    0x09, 0x01,
    0x81, 0x82,
    0x95, 0x08, 
    0x09, 0x01,
    0x91, 0x82, 
    0x95, 0x08, 
    0x09, 0x01, 
    0xb1, 0x82, 
    0xC0
};
//const uint8_t CustomHID_ReportDescriptor[CUSTOMHID_SIZ_REPORT_DESC] = {
//    0x05, 0x01, /* USAGE_PAGE (Generic Desktop) */
//    0x09, 0x00, /* USAGE (Keyboard) */
//    0xa1, 0x01, /* COLLECTION (Application) */

//    0x05, 0x07, /* USAGE_PAGE (Keyboard/Keypad) */
//    0x19, 0xe0, /* USAGE_MINIMUM (Keyboard LeftControl) */
//    0x29, 0xe7, /* USAGE_MAXIMUM (Keyboard Right GUI) */
//    0x15, 0x00, /* LOGICAL_MINIMUM (0) */
//    0x25, 0x01, /* LOGICAL_MAXIMUM (1) */
//    0x95, 0x08, /* REPORT_COUNT (8) */
//    0x75, 0x01, /* REPORT_SIZE (1) */
//    0x81, 0x02, /* INPUT (Data,Var,Abs) */

//    0x95, 0x01, /* REPORT_COUNT (1) */
//    0x75, 0x08, /* REPORT_SIZE (8) */
//    0x81, 0x03, /* INPUT (Cnst,Var,Abs) */

//    0x95, 0x06, /* REPORT_COUNT (6) */
//    0x75, 0x08, /* REPORT_SIZE (8) */

//    0xC0 /* END_COLLECTION */
//};

//const uint8_t CustomHID_ReportDescriptor[CUSTOMHID_SIZ_REPORT_DESC] = {
//    0x05, 0x01, /* USAGE_PAGE (Generic Desktop) */
//    0x09, 0x00, /* USAGE (Keyboard) */
//    0xa1, 0x01, /* COLLECTION (Application) */

//    0x05, 0x07, /* USAGE_PAGE (Keyboard/Keypad) */
//    0x19, 0xe0, /* USAGE_MINIMUM (Keyboard LeftControl) */
//    0x29, 0xe7, /* USAGE_MAXIMUM (Keyboard Right GUI) */
//    0x15, 0x00, /* LOGICAL_MINIMUM (0) */
//    0x25, 0x01, /* LOGICAL_MAXIMUM (1) */
//    0x95, 0x08, /* REPORT_COUNT (8) */
//    0x75, 0x01, /* REPORT_SIZE (1) */
//    0x81, 0x02, /* INPUT (Data,Var,Abs) */

//    0x95, 0x01, /* REPORT_COUNT (1) */
//    0x75, 0x08, /* REPORT_SIZE (8) */
//    0x81, 0x03, /* INPUT (Cnst,Var,Abs) */

//    0x95, 0x06, /* REPORT_COUNT (6) */
//    0x75, 0x08, /* REPORT_SIZE (8) */
//    0x25, 0xFF, /* LOGICAL_MAXIMUM (255) */
//    0x19, 0x00, /* USAGE_MINIMUM (Reserved (no event indicated)) */
//    0x29, 0x65, /* USAGE_MAXIMUM (Keyboard Application) */
//    0x81, 0x00, /* INPUT (Data,Ary,Abs) */

//    0xc0 /* END_COLLECTION */
//};
/* USB String Descriptors (optional) */
const uint8_t CustomHID_StringLangID[CUSTOMHID_SIZ_STRING_LANGID] = {
    CUSTOMHID_SIZ_STRING_LANGID,
    USB_STRING_DESCRIPTOR_TYPE,
    0x09,
    0x04}; /* LangID = 0x0409: SB_EP7R_STAT_RX_1.S. English */

const uint8_t CustomHID_StringVendor[CUSTOMHID_SIZ_STRING_VENDOR] = {
    CUSTOMHID_SIZ_STRING_VENDOR, /* Size of Vendor string */
    USB_STRING_DESCRIPTOR_TYPE,  /* bDescriptorType*/
    /* Manufacturer: "NATIONS" */
    'A',
    0,
    'p',
    0,
    'p',
    0,
    'l',
    0,
    'e',
    0,
    ' ',
    0,
    'I',
    0,
    'n',
    0,
    'c',
    0,
    '.',
    0};

const uint8_t CustomHID_StringProduct[CUSTOMHID_SIZ_STRING_PRODUCT] = {CUSTOMHID_SIZ_STRING_PRODUCT, /* bLength */
                                                                       USB_STRING_DESCRIPTOR_TYPE, /* bDescriptorType */
                                                                       'A',
                                                                       0,
                                                                       'i',
                                                                       0,
                                                                       'r',
                                                                       0,
                                                                       'P',
                                                                       0,
                                                                       'o',
                                                                       0,
                                                                       'd',
                                                                       0,
                                                                       ' ',
                                                                       0,
                                                                       'C',
                                                                       0,
                                                                       'a',
                                                                       0,
                                                                       's',
                                                                       0,
                                                                       'e',
                                                                       0       };
// uint8_t CustomHID_StringSerial[CUSTOMHID_SIZ_STRING_SERIAL]         = {CUSTOMHID_SIZ_STRING_SERIAL, /* bLength *///
//                                                                USB_STRING_DESCRIPTOR_TYPE, /* bDescriptorType */
//                                                                'G',
//                                                                0,
//                                                                'W',
//                                                                0,
//                                                                'V',
//                                                                0,
//                                                                'X',
//                                                                0,
//                                                                'L',
//                                                                0,
//                                                                '2',
//                                                                0,
//                                                                'P',
//                                                                0,
//                                                                '8',
//                                                                0,
//                                                                'H',
//                                                                0,
//                                                                '8',
//                                                                0,
//                                                                'T',
//                                                                0,
//                                                                'T',
//                                                                0};
uint8_t CustomHID_StringSerial[CUSTOMHID_SIZ_STRING_SERIAL]         = {CUSTOMHID_SIZ_STRING_SERIAL, /* bLength *///
                                                               USB_STRING_DESCRIPTOR_TYPE, /* bDescriptorType */
                                                               STR_USB_SN};

//usb 序列号
/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */
