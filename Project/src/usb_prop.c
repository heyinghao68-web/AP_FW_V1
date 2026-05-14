/*****************************************************************************
 * USB CDC ACM class-request handlers for N32L40x
 ****************************************************************************/
#include "hw_config.h"
#include "usb_lib.h"
#include "usb_conf.h"
#include "usb_prop.h"
#include "usb_desc.h"
#include "usb_pwr.h"

extern bool USB_SET_CONFIGED_FLAG;

/* Line coding shadow - written by SET_LINE_CODING, read back by host via
 * GET_LINE_CODING. Default 115200 8N1 (value is informational only - USB
 * transfer rate is fixed by hardware).                                       */
CDC_LineCoding_t CDC_LineCoding = { 115200, 0, 0, 8 };

/* DTR (bit 0) / RTS (bit 1) state from SET_CONTROL_LINE_STATE.               */
uint16_t CDC_ControlLineState = 0;

/* Scratch buffer for class-request payload transfers (max 7 bytes used).     */
static uint8_t CDC_CmdBuffer[8];

/* Pending class request - parsed in Status_In once OUT data stage finishes.  */
static uint8_t CDC_PendingRequest = 0;

/* Forward decls for CopyRoutine callbacks (must match (uint16_t)->uint8_t*)  */
static uint8_t* CDC_GetLineCoding(uint16_t Length);
static uint8_t* CDC_SetLineCoding(uint16_t Length);

/* ------------------------------------------------------------------------- */
/*  Structure initializations                                                 */
/* ------------------------------------------------------------------------- */

USB_Device Device_Table = { EP_NUM, 1 };

DEVICE_PROP Device_Property = {
    CustomHID_init,
    CustomHID_Reset,
    CustomHID_Status_In,
    CustomHID_Status_Out,
    CustomHID_Data_Setup,
    CustomHID_NoData_Setup,
    CustomHID_Get_Interface_Setting,
    CustomHID_GetDeviceDescriptor,
    CustomHID_GetConfigDescriptor,
    CustomHID_GetStringDescriptor,
    0,
    0x40 /* MAX PACKET SIZE for EP0 */
};

USER_STANDARD_REQUESTS User_Standard_Requests = {
    CustomHID_GetConfiguration,
    CustomHID_SetConfiguration,
    CustomHID_GetInterface,
    CustomHID_SetInterface,
    CustomHID_GetStatus,
    CustomHID_ClearFeature,
    CustomHID_SetEndPointFeature,
    CustomHID_SetDeviceFeature,
    CustomHID_SetDeviceAddress
};

USB_OneDescriptor Device_Descriptor = {
    (uint8_t*)CDC_DeviceDescriptor, CDC_SIZ_DEVICE_DESC
};
USB_OneDescriptor Config_Descriptor = {
    (uint8_t*)CDC_ConfigDescriptor, CDC_SIZ_CONFIG_DESC
};
USB_OneDescriptor String_Descriptor[4] = {
    { (uint8_t*)CDC_StringLangID,      CDC_SIZ_STRING_LANGID  },
    { (uint8_t*)CDC_StringVendor,      CDC_SIZ_STRING_VENDOR  },
    { (uint8_t*)CDC_StringProduct,     CDC_SIZ_STRING_PRODUCT },
    { (uint8_t*)CustomHID_StringSerial,CDC_SIZ_STRING_SERIAL  }
};

/* ------------------------------------------------------------------------- */
/*  Device callbacks                                                          */
/* ------------------------------------------------------------------------- */

void CustomHID_init(void)
{
    pInformation->CurrentConfiguration = 0;

    PowerOn();
    USB_SilInit();

    bDeviceState = UNCONNECTED;
}

void CustomHID_Reset(void)
{
    pInformation->CurrentConfiguration = 0;
    pInformation->CurrentInterface     = 0;
    pInformation->CurrentFeature       = CDC_ConfigDescriptor[7];

    USB_SetBuftab(BTABLE_ADDRESS);

    /* EP0 - control */
    USB_SetEpType(ENDP0, EP_CONTROL);
    SetEPTxStatus(ENDP0, EP_TX_STALL);
    USB_SetEpRxAddr(ENDP0, ENDP0_RXADDR);
    USB_SetEpTxAddr(ENDP0, ENDP0_TXADDR);
    USB_ClrStsOut(ENDP0);
    USB_SetEpRxCnt(ENDP0, Device_Property.MaxPacketSize);
    USB_SetEpRxValid(ENDP0);

    /* EP1 - interrupt IN (CDC notification) */
    USB_SetEpType(ENDP1, EP_INTERRUPT);
    USB_SetEpTxAddr(ENDP1, ENDP1_TXADDR);
    USB_SetEpTxCnt(ENDP1, CDC_NOTIFY_PACKET_SIZE);
    SetEPRxStatus(ENDP1, EP_RX_DIS);
    SetEPTxStatus(ENDP1, EP_TX_NAK);

    /* EP2 - bulk IN + bulk OUT (CDC data) */
    USB_SetEpType(ENDP2, EP_BULK);
    USB_SetEpTxAddr(ENDP2, ENDP2_TXADDR);
    USB_SetEpRxAddr(ENDP2, ENDP2_RXADDR);
    USB_SetEpTxCnt(ENDP2, CDC_DATA_PACKET_SIZE);
    USB_SetEpRxCnt(ENDP2, CDC_DATA_PACKET_SIZE);
    SetEPRxStatus(ENDP2, EP_RX_VALID);
    SetEPTxStatus(ENDP2, EP_TX_NAK);

    USB_SetDeviceAddress(0);
    bDeviceState = ATTACHED;
}

void CustomHID_SetConfiguration(void)
{
    USB_SET_CONFIGED_FLAG = true;
    if (pInformation->CurrentConfiguration != 0)
    {
        bDeviceState = CONFIGURED;
    }
}

void CustomHID_SetDeviceAddress(void)
{
    bDeviceState = ADDRESSED;
}

void CustomHID_Status_In(void)
{
    /* Status stage of a host->device class request completes here. The OUT
     * data stage has already filled CDC_CmdBuffer via the SIL.              */
    if (CDC_PendingRequest == CDC_SET_LINE_CODING)
    {
        CDC_LineCoding.bitrate  = (uint32_t)CDC_CmdBuffer[0]
                                | ((uint32_t)CDC_CmdBuffer[1] << 8)
                                | ((uint32_t)CDC_CmdBuffer[2] << 16)
                                | ((uint32_t)CDC_CmdBuffer[3] << 24);
        CDC_LineCoding.format   = CDC_CmdBuffer[4];
        CDC_LineCoding.parity   = CDC_CmdBuffer[5];
        CDC_LineCoding.datatype = CDC_CmdBuffer[6];
    }
    CDC_PendingRequest = 0;
}

void CustomHID_Status_Out(void)
{
}

/* ------------------------------------------------------------------------- */
/*  Class request handling                                                    */
/* ------------------------------------------------------------------------- */

USB_Result CustomHID_Data_Setup(uint8_t RequestNo)
{
    uint8_t* (*CopyRoutine)(uint16_t) = NULL;

    if (Type_Recipient == (CLASS_REQUEST | INTERFACE_RECIPIENT))
    {
        switch (RequestNo)
        {
        case CDC_GET_LINE_CODING:
            CopyRoutine = CDC_GetLineCoding;
            break;
        case CDC_SET_LINE_CODING:
            CopyRoutine        = CDC_SetLineCoding;
            CDC_PendingRequest = CDC_SET_LINE_CODING;
            break;
        default:
            break;
        }
    }

    if (CopyRoutine == NULL)
    {
        return UnSupport;
    }

    pInformation->Ctrl_Info.CopyData    = CopyRoutine;
    pInformation->Ctrl_Info.Usb_wOffset = 0;
    (*CopyRoutine)(0);
    return Success;
}

USB_Result CustomHID_NoData_Setup(uint8_t RequestNo)
{
    if (Type_Recipient == (CLASS_REQUEST | INTERFACE_RECIPIENT))
    {
        switch (RequestNo)
        {
        case CDC_SET_CONTROL_LINE_STATE:
            /* wValue: bit0 = DTR, bit1 = RTS. Store but do not act on it.   */
            CDC_ControlLineState = pInformation->USBwValue;
            return Success;
        case CDC_SEND_BREAK:
            /* No physical UART line to signal a break on - ignore.          */
            return Success;
        default:
            break;
        }
    }
    return UnSupport;
}

/* Return current line coding (host->device GET_LINE_CODING).                 */
static uint8_t* CDC_GetLineCoding(uint16_t Length)
{
    if (Length == 0)
    {
        pInformation->Ctrl_Info.Usb_wLength = 7;
        return NULL;
    }
    CDC_CmdBuffer[0] = (uint8_t)(CDC_LineCoding.bitrate & 0xFF);
    CDC_CmdBuffer[1] = (uint8_t)(CDC_LineCoding.bitrate >> 8);
    CDC_CmdBuffer[2] = (uint8_t)(CDC_LineCoding.bitrate >> 16);
    CDC_CmdBuffer[3] = (uint8_t)(CDC_LineCoding.bitrate >> 24);
    CDC_CmdBuffer[4] = CDC_LineCoding.format;
    CDC_CmdBuffer[5] = CDC_LineCoding.parity;
    CDC_CmdBuffer[6] = CDC_LineCoding.datatype;
    return CDC_CmdBuffer;
}

/* Receive new line coding (host->device SET_LINE_CODING).
 * First call (Length==0): inform the SIL we expect 7 bytes.
 * Second call (Length>0):  return the buffer the SIL writes the OUT data
 *                          into. The actual commit to CDC_LineCoding happens
 *                          in CustomHID_Status_In once the data stage is done.*/
static uint8_t* CDC_SetLineCoding(uint16_t Length)
{
    if (Length == 0)
    {
        pInformation->Ctrl_Info.Usb_wLength = 7;
        return NULL;
    }
    return CDC_CmdBuffer;
}

uint8_t* CustomHID_GetDeviceDescriptor(uint16_t Length)
{
    return Standard_GetDescriptorData(Length, &Device_Descriptor);
}

uint8_t* CustomHID_GetConfigDescriptor(uint16_t Length)
{
    return Standard_GetDescriptorData(Length, &Config_Descriptor);
}

uint8_t* CustomHID_GetStringDescriptor(uint16_t Length)
{
    uint8_t wValue0 = pInformation->USBwValue0;
    if (wValue0 > 3)
    {
        return NULL;
    }
    return Standard_GetDescriptorData(Length, &String_Descriptor[wValue0]);
}

USB_Result CustomHID_Get_Interface_Setting(uint8_t Interface, uint8_t AlternateSetting)
{
    if (AlternateSetting > 0)
    {
        return UnSupport;
    }
    if (Interface > 1)   /* CDC has 2 interfaces: 0 (comm) and 1 (data) */
    {
        return UnSupport;
    }
    return Success;
}
