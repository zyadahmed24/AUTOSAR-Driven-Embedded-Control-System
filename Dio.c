/*
 * Module: Dio
 * File Name: Dio.c
 * Description: Source file for TM4C123GH6PM Microcontroller - Dio Driver
 * Author: Zyad Ahmed
 */

#include "Dio.h"
#include "Dio_Regs.h"

#if (DIO_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
#if((DET_AR_MAJOR_VERSION != DIO_AR_RELEASE_MAJOR_VERSION)\
        ||  (DET_AR_MINOR_VERSION != DIO_AR_RELEASE_MINOR_VERSION)\
        ||  (DET_AR_PATCH_VERSION != DIO_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Std_Types.h does not match the expected version"
#endif

#endif

STATIC const Dio_ConfigChannel * Dio_PortChannels = NULL_PTR;
STATIC const Dio_ConfigPort    * Dio_Ports = NULL_PTR;
STATIC const Dio_ConfigGroup   * Dio_Groups = NULL_PTR;
STATIC uint8 Dio_Status = DIO_NOT_INITIALIZED;


/************************************************************************************
 * Service Name: Dio_Init
 * Service ID[hex]: 0x10
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): ConfigPtr - Pointer to post-build configuration data
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to Initialize the Dio module.
 ************************************************************************************/
void Dio_Init( const Dio_ConfigType* ConfigPtr )
{
#if(DIO_DEV_ERROR_DETECT == STD_ON)
    if(ConfigPtr == NULL_PTR)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_INIT_SID, DIO_E_PARAM_CONFIG);
    }
    else
    {
        /* Empty */
    }
#endif
    Dio_PortChannels = ConfigPtr->Channels;
    Dio_Ports = ConfigPtr->Ports;
    Dio_Groups = ConfigPtr->Groups;
    Dio_Status = DIO_INITIALIZED;
    return;
}

/************************************************************************************
 * Service Name: Dio_WriteChannel
 * Service ID[hex]: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): ChannelId - ID of DIO channel.
 *                  Level - Value to be written.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set a level of a channel.
 ************************************************************************************/
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    volatile uint32 * Port_Ptr = NULL_PTR;
    boolean error = FALSE;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized before using this function */
    if (DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_WRITE_CHANNEL_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
    /* Check if the used channel is within the valid range */
    if (DIO_CONFIGURED_CHANNLES <= ChannelId)
    {

        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_WRITE_CHANNEL_SID, DIO_E_PARAM_INVALID_CHANNEL_ID);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
#endif

    /* In-case there are no errors */
    if(FALSE == error)
    {
        /* Point to the correct PORT register according to the Port Id stored in the Port_Num member */
        switch(Dio_PortChannels[ChannelId].Port_Num)
        {
        case 0:    Port_Ptr = &GPIO_PORTA_DATA_REG;
        break;
        case 1:    Port_Ptr = &GPIO_PORTB_DATA_REG;
        break;
        case 2:    Port_Ptr = &GPIO_PORTC_DATA_REG;
        break;
        case 3:    Port_Ptr = &GPIO_PORTD_DATA_REG;
        break;
        case 4:    Port_Ptr = &GPIO_PORTE_DATA_REG;
        break;
        case 5:    Port_Ptr = &GPIO_PORTF_DATA_REG;
        break;
        }
        if(Level == STD_HIGH)
        {
            /* Write Logic High */
            SET_BIT(*Port_Ptr,Dio_PortChannels[ChannelId].Ch_Num);
        }
        else if(Level == STD_LOW)
        {
            /* Write Logic Low */
            CLEAR_BIT(*Port_Ptr,Dio_PortChannels[ChannelId].Ch_Num);
        }
    }
    else
    {
        /* No Action Required */
    }

}

/************************************************************************************
 * Service Name: Dio_ReadChannel
 * Service ID[hex]: 0x00
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): ChannelId - ID of DIO channel.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: Dio_LevelType
 * Description: Function to return the value of the specified DIO channel.
 ************************************************************************************/
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    volatile uint32 * portPtr = NULL_PTR;
    boolean error = FALSE;
    boolean val   = STD_LOW;

#if(DIO_DEV_ERROR_DETECT == STD_ON)
    /* Checking The Module Initialization */
    if(DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_CHANNEL_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }

    /* Checking The Channel ID */
    if(DIO_CONFIGURED_CHANNLES <= ChannelId)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_CHANNEL_SID, DIO_E_PARAM_INVALID_CHANNEL_ID);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
#endif

    if( error == FALSE)
    {
        switch(Dio_PortChannels[ChannelId].Port_Num)  /* Port_Num holds a number of the Port */
        {
        case 0:
            portPtr = &GPIO_PORTA_DATA_REG;
            break;
        case 1:
            portPtr = &GPIO_PORTB_DATA_REG;
            break;
        case 2:
            portPtr = &GPIO_PORTC_DATA_REG;
            break;
        case 3:
            portPtr = &GPIO_PORTD_DATA_REG;
            break;
        case 4:
            portPtr = &GPIO_PORTE_DATA_REG;
            break;
        case 5:
            portPtr = &GPIO_PORTF_DATA_REG;
            break;
        }

        if(BIT_IS_SET(*portPtr, Dio_PortChannels[ChannelId].Ch_Num))
        {
            val = STD_HIGH;
        }
        else
        {
            val = STD_LOW;
        }

        return val;
    }
    else
    {
        /* Empty */
    }
}

/************************************************************************************
 * Service Name: Dio_WritePort
 * Service ID[hex]: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): PortlId - ID of DIO channel.
 *                  Level   - Value to be written.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Service to set a value of the port.
 ************************************************************************************/
void Dio_WritePort( Dio_PortType PortId, Dio_PortLevelType Level )
{
    boolean error = FALSE;
    uint8 mask = 0x00;
    volatile uint32 * portPtr = NULL_PTR;

#if(DIO_DEV_ERROR_DETECT == STD_ON)
    /* Check if the GPIO module is not initialized */
    if(DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITE_PORT_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
    /* Check if the used port is within the valid range */
    if(DIO_CONFIGURED_PORTS <= PortId)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITE_PORT_SID, DIO_E_PARAM_INVALID_PORT_ID);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
#endif

    if(error == FALSE)
    {
        switch(Dio_Ports[PortId].Port_Num)
        {
        case 0:
            portPtr = &GPIO_PORTA_DATA_REG;
            mask = 0xFF;
            break;
        case 1:
            portPtr = &GPIO_PORTB_DATA_REG;
            mask = 0xFF;
            break;
        case 2:
            portPtr = &GPIO_PORTC_DATA_REG;
            mask = 0xFF;
            break;
        case 3:
            portPtr = &GPIO_PORTD_DATA_REG;
            mask = 0xFF;
            break;
        case 4:
            portPtr = &GPIO_PORTE_DATA_REG;
            mask = 0x3F;
            break;
        case 5:
            portPtr = &GPIO_PORTF_DATA_REG;
            mask = 0x1F;
            break;
        }

        *portPtr = (Level & mask);
    }
    else
    {
        /* Empty */
    }
}

/************************************************************************************
 * Service Name: Dio_ReadPort
 * Service ID[hex]: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): PortlId - ID of DIO channel.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: Dio_PortLevelType - Level of all channels of that port.
 * Description: Returns the level of all channels of that port.
 ************************************************************************************/
Dio_PortLevelType Dio_ReadPort( Dio_PortType PortId )
{
    boolean error = FALSE;
    uint8 mask = 0x00;
    Dio_PortLevelType PortValue = 0x00;
    volatile uint32 * portPtr = NULL_PTR;

#if(DIO_DEV_ERROR_DETECT == STD_ON)
    /* Check if the GPIO module is not initialized */
    if(DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_PORT_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
    /* Check if the used port is within the valid range */
    if(DIO_CONFIGURED_PORTS <= PortId)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_PORT_SID, DIO_E_PARAM_INVALID_PORT_ID);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
#endif

    if(error == FALSE)
    {
        switch(Dio_Ports[PortId].Port_Num)
        {
        case 0:
            portPtr = &GPIO_PORTA_DATA_REG;
            mask = 0xFF;
            break;
        case 1:
            portPtr = &GPIO_PORTB_DATA_REG;
            mask = 0xFF;
            break;
        case 2:
            portPtr = &GPIO_PORTC_DATA_REG;
            mask = 0xFF;
            break;
        case 3:
            portPtr = &GPIO_PORTD_DATA_REG;
            mask = 0xFF;
            break;
        case 4:
            portPtr = &GPIO_PORTE_DATA_REG;
            mask = 0x3F;
            break;
        case 5:
            portPtr = &GPIO_PORTF_DATA_REG;
            mask = 0x1F;
            break;
        }

        PortValue = (*portPtr) & mask;
        return PortValue;
    }
    else
    {
        /* Empty */
    }
}

/************************************************************************************
 * Service Name: Dio_WriteChannelGroup
 * Service ID[hex]: 0x05
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): ChannelGroupIdPtr - Pointer to ChannelGroup.
 *                  Level - Value to be written.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Service to set a subset of the adjoining bits of a port to a specified level.
 ************************************************************************************/
void Dio_WriteChannelGroup( const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level )
{
    boolean error = FALSE;
    volatile uint32 * portPtr = NULL_PTR;
    uint8 maskShiftOffest = 0;

#if(DIO_DEV_ERROR_DETECT == STD_ON)
    /* Check if the GPIO module is not initialized */
    if(DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITE_CHANNEL_GROUP_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
    /* Check if the used group id is within the valid range */
    uint8 counter = 0;
    uint8 flag = FALSE;
    for(counter = 0; counter<DIO_CONFIGURED_CHANNELGROUPS; counter++)
    {
        if(Dio_Groups[counter].Group_Num == ChannelGroupIdPtr)
        {
            flag = TRUE;
            break;
        }
        else
        {
            flag = FALSE;
        }
    }

    if(FALSE == flag)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITE_CHANNEL_GROUP_SID, DIO_E_PARAM_INVALID_GROUP);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
#endif

    if(error == FALSE)
    {
        uint8 counter = 0;
        for(counter = 0; counter<DIO_CONFIGURED_CHANNELGROUPS; counter++)
        {
            if(Dio_Groups[counter].Group_Num == ChannelGroupIdPtr)
            {
                switch((Dio_Groups[counter].Group_Num)->port)
                {
                case 0:
                    portPtr = &GPIO_PORTA_DATA_REG;
                    break;
                case 1:
                    portPtr = &GPIO_PORTB_DATA_REG;
                    break;
                case 2:
                    portPtr = &GPIO_PORTC_DATA_REG;
                    break;
                case 3:
                    portPtr = &GPIO_PORTD_DATA_REG;
                    break;
                case 4:
                    portPtr = &GPIO_PORTE_DATA_REG;
                    break;
                case 5:
                    portPtr = &GPIO_PORTF_DATA_REG;
                    break;
                }
                maskShiftOffest = ( ((Dio_Groups[counter].Group_Num)->mask) << ((Dio_Groups[counter].Group_Num)->offest) );
                *portPtr = (*portPtr & maskShiftOffest) | Level;
                break;
            }
            else
            {
                /* Empty */
            }
        }
    }
    else
    {
        /* Empty */
    }
}

/************************************************************************************
 * Service Name: Dio_ReadChannelGroup
 * Service ID[hex]: 0x04
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): ChannelGroupIdPtr - Pointer to ChannelGroup.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: Dio_PortLevelType - Level of a subset of the adjoining bits of a port.
 * Description: This Service reads a subset of the adjoining bits of a port.
 ************************************************************************************/
Dio_PortLevelType Dio_ReadChannelGroup( const Dio_ChannelGroupType* ChannelGroupIdPtr )
{
    boolean error = FALSE;
    volatile uint32 * portPtr = NULL_PTR;
    uint8 maskShiftOffest = 0;
    Dio_PortLevelType groupValue = 0;

#if(DIO_DEV_ERROR_DETECT == STD_ON)
    /* Check if the GPIO module is not initialized */
    if(DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_CHANNEL_GROUP_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
    /* Check if the used group id is within the valid range */
    uint8 counter = 0;
    uint8 flag = FALSE;
    for(counter = 0; counter<DIO_CONFIGURED_CHANNELGROUPS; counter++)
    {
        if(Dio_Groups[counter].Group_Num == ChannelGroupIdPtr)
        {
            flag = TRUE;
            break;
        }
        else
        {
            flag = FALSE;
        }
    }

    if(FALSE == flag)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_CHANNEL_GROUP_SID, DIO_E_PARAM_INVALID_GROUP);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
#endif

    if(error == FALSE)
    {
        uint8 counter = 0;
        for(counter = 0; counter<DIO_CONFIGURED_CHANNELGROUPS; counter++)
        {
            if(Dio_Groups[counter].Group_Num == ChannelGroupIdPtr)
            {
                switch((Dio_Groups[counter].Group_Num)->port)
                {
                case 0:
                    portPtr = &GPIO_PORTA_DATA_REG;
                    break;
                case 1:
                    portPtr = &GPIO_PORTB_DATA_REG;
                    break;
                case 2:
                    portPtr = &GPIO_PORTC_DATA_REG;
                    break;
                case 3:
                    portPtr = &GPIO_PORTD_DATA_REG;
                    break;
                case 4:
                    portPtr = &GPIO_PORTE_DATA_REG;
                    break;
                case 5:
                    portPtr = &GPIO_PORTF_DATA_REG;
                    break;
                }
                maskShiftOffest = ( ((Dio_Groups[counter].Group_Num)->mask) << ((Dio_Groups[counter].Group_Num)->offest) );
                groupValue = (*portPtr & maskShiftOffest) >> ((Dio_Groups[counter].Group_Num)->offest);
                return groupValue;
            }
            else
            {
                /* Empty */
            }
        }
    }
    else
    {
        /* Empty */
    }
}

/************************************************************************************
 * Service Name: Dio_GetVersionInfo
 * Service ID[hex]: 0x12
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): VersionInfo - Pointer to where to store the version information of this module.
 * Return value: None
 * Description: Function to get the version information of this module.
 ************************************************************************************/
#if (DIO_VERSION_INFO_API == STD_ON)
void Dio_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    /* Check if input pointer is not Null pointer */
    if(NULL_PTR == versioninfo)
    {
        /* Report to DET  */
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_GET_VERSION_INFO_SID, DIO_E_PARAM_POINTER);
    }
    else
#endif /* (DIO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* Copy the vendor Id */
        versioninfo->vendorID = (uint16)DIO_VENDOR_ID;
        /* Copy the module Id */
        versioninfo->moduleID = (uint16)DIO_MODULE_ID;
        /* Copy Software Major Version */
        versioninfo->sw_major_version = (uint8)DIO_SW_MAJOR_VERSION;
        /* Copy Software Minor Version */
        versioninfo->sw_minor_version = (uint8)DIO_SW_MINOR_VERSION;
        /* Copy Software Patch Version */
        versioninfo->sw_patch_version = (uint8)DIO_SW_PATCH_VERSION;
    }
}
#endif

/************************************************************************************
 * Service Name: Dio_FlipChannel
 * Service ID[hex]: 0x11
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): ChannelId - ID of DIO channel.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: Dio_LevelType
 * Description: Function to flip the level of a channel and return the level of the channel after flip.
 ************************************************************************************/
#if (DIO_FLIP_CHANNEL_API == STD_ON)
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    volatile uint32 * portPtr = NULL_PTR;
    boolean error = FALSE;
    boolean val   = STD_LOW;

#if(DIO_DEV_ERROR_DETECT == STD_ON)
    /* Checking The Module Initialization */
    if(DIO_NOT_INITIALIZED == Dio_Status)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_FLIP_CHANNEL_SID, DIO_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }

    /* Checking The Channel ID */
    if(DIO_CONFIGURED_CHANNLES <= ChannelId)
    {
        Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_FLIP_CHANNEL_SID, DIO_E_PARAM_INVALID_CHANNEL_ID);
        error = TRUE;
    }
    else
    {
        /* Empty */
    }
#endif

    if( error == FALSE)
    {
        switch(Dio_PortChannels[ChannelId].Port_Num)  /* Port_Num holds a number of the Port */
        {
        case 0:
            portPtr = &GPIO_PORTA_DATA_REG;
            break;
        case 1:
            portPtr = &GPIO_PORTB_DATA_REG;
            break;
        case 2:
            portPtr = &GPIO_PORTC_DATA_REG;
            break;
        case 3:
            portPtr = &GPIO_PORTD_DATA_REG;
            break;
        case 4:
            portPtr = &GPIO_PORTE_DATA_REG;
            break;
        case 5:
            portPtr = &GPIO_PORTF_DATA_REG;
            break;
        }

        TOGGLE_BIT(*portPtr, Dio_PortChannels[ChannelId].Ch_Num);

        if(BIT_IS_SET(*portPtr, Dio_PortChannels[ChannelId].Ch_Num))
        {
            val = STD_HIGH;
        }
        else
        {
            val = STD_LOW;
        }

        return val;


    }
    else
    {
        /* Empty */
    }

}
#endif
