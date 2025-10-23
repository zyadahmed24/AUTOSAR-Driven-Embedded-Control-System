/*
 * Module: Port
 * File Name: Port.c
 * Description: Source file for TM4C123GH6PM Microcontroller - Port Driver
 * Author: Zyad Ahmed
 */

#include "Port.h"

#if (PORT_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
#if((DET_AR_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
        ||  (DET_AR_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
        ||  (DET_AR_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Std_Types.h does not match the expected version"
#endif

#endif

STATIC const Port_PinConfigType * Port_PortArray = NULL_PTR;
STATIC uint8 Port_Status = PORT_NOT_INITIALIZED;

/************************************************************************************
 * Service Name: Port_Init
 * Service ID[hex]: 0x00
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): ConfigPtr - Pointer to post-build configuration data
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Initializes the Port Driver module.
 ************************************************************************************/
void Port_Init( const Port_ConfigType* ConfigPtr )
{
    volatile uint32 * portPtr = NULL_PTR;

#if(PORT_DEV_ERROR_DETECT == STD_ON)
    {
        /* check if the input configuration pointer is not a NULL_PTR */
        if(NULL_PTR == ConfigPtr)
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID, PORT_E_PARAM_CONFIG);
        }
        else
        {
            /* Empty */
        }
    }
#endif

    /* This global pointer is global to be used by other functions to read the PB configuration structures. */
    Port_PortArray = ConfigPtr->Configs;

    /* This loop set the pins to the values of the configurations structures. */
    uint8 counter = 0;
    for(counter=0; counter<(uint8)39; counter++)
    {
        switch(ConfigPtr->Configs[counter].Port_Num)
        {
        case A:
            portPtr = (volatile uint32 *) GPIO_PORTA_BASE_ADDRESS;
            break;
        case B:
            portPtr = (volatile uint32 *) GPIO_PORTB_BASE_ADDRESS;
            break;
        case C:
            portPtr = (volatile uint32 *) GPIO_PORTC_BASE_ADDRESS;
            break;
        case D:
            portPtr = (volatile uint32 *) GPIO_PORTD_BASE_ADDRESS;
            break;
        case E:
            portPtr = (volatile uint32 *) GPIO_PORTE_BASE_ADDRESS;
            break;
        case F:
            portPtr = (volatile uint32 *) GPIO_PORTF_BASE_ADDRESS;
            break;
        }


        /* The Lock and Commit operation in case of PD7 or PF0. */
        if( ((portPtr == (volatile uint32 *) GPIO_PORTD_BASE_ADDRESS) && ConfigPtr->Configs[counter].Pin_Num == 7) || \
                ((portPtr == (volatile uint32 *) GPIO_PORTF_BASE_ADDRESS) && ConfigPtr->Configs[counter].Pin_Num == 0))
        {
            *(volatile uint32*) ( (volatile uint8*) portPtr + PORT_LOCK_REG_OFFSET) = 0x4C4F434B;
            SET_BIT( *(volatile uint32*) ( (volatile uint8*) portPtr + PORT_COMMIT_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
        }
        else
        {
            /* Empty */
        }

        /* If the pin is analog pin set the corresponding bit in the PORT_ANALOG_MODE_SEL_REG. */
        if(ConfigPtr->Configs[counter].Signal_DigitalOrAnalog == Analog)
        {
            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_ANALOG_MODE_SEL_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
        }
        else
        {
            CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_ANALOG_MODE_SEL_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
        }

        /* Setting the corresponding pin in the Direction register in case of output pin.  */
        if(ConfigPtr->Configs[counter].Direction == PORT_PIN_OUT)
        {

            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIR_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);

            /* Initializing the pin in case of output pin. */
            if(ConfigPtr->Configs[counter].Init_Value == HIGH)
            {
                SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DATA_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
            }
            else if(ConfigPtr->Configs[counter].Init_Value == LOW)
            {
                CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DATA_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
            }
            else
            {
                /* Empty */
            }
        }
        /* Clearing the corresponding pin in the Direction register in case of input pin.  */
        else if(ConfigPtr->Configs[counter].Direction == PORT_PIN_IN)
        {
            CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIR_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);

            /* Configuring the internal resistor of the pin in case of input pin. */
            if(ConfigPtr->Configs[counter].Resistor == PULL_UP)
            {
                SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_PULL_UP_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
            }
            else if(ConfigPtr->Configs[counter].Resistor == PULL_DOWN)
            {
                SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_PULL_DOWN_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
            }
            else
            {
                /* Empty */
            }
        }
        else
        {
            /* Empty */
        }

        /* Clearing the corresponding bit in the PORT_ALT_FUNC_REG in case of GPIO pin and Setting it in case of
         * ATERNATIVE function. */
        if(ConfigPtr->Configs[counter].Mode == GPIO)
        {
            CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_ALT_FUNC_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);

            /* Clearing the corresponding 4 bits in the PORT_CTL_REG. */
            *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_CTL_REG_OFFSET) &=\
                    ~( ((ConfigPtr->Configs[counter].Mode)&0x0F) << (4*(ConfigPtr->Configs[counter].Pin_Num)) );
        }
        else if( (ConfigPtr->Configs[counter].Mode >= 1) && (ConfigPtr->Configs[counter].Mode <= 14) )
        {
            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_ALT_FUNC_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);

            /* Setting the corresponding 4 bits in the PORT_CTL_REG to the specified mode number. */
            *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_CTL_REG_OFFSET) |=\
                    ( ((ConfigPtr->Configs[counter].Mode)&0x0F) << (4*(ConfigPtr->Configs[counter].Pin_Num)) );
        }
        else
        {
            /* Empty */
        }


        /* Digital enable or disable. */
        if(ConfigPtr->Configs[counter].Signal_DigitalOrAnalog == Digital)
        {
            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIGITAL_ENABLE_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
        }
        else
        {
            CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIGITAL_ENABLE_REG_OFFSET), ConfigPtr->Configs[counter].Pin_Num);
        }


    }

    /* Set the module state to initialized and point to the PB configuration structure using a global pointer. */
    Port_Status = PORT_INITIALIZED;
}

/************************************************************************************
 * Service Name: Port_SetPinDirection
 * Service ID[hex]: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): Pin - Port Pin ID number.
 *                  Direction - Port Pin Direction.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Sets the port pin direction.
 ************************************************************************************/

#if(PORT_SET_PIN_DIRECTION_API == STD_ON)
void Port_SetPinDirection( Port_PinType Pin, Port_PinDirectionType Direction )
{
#if(PORT_DEV_ERROR_DETECT == STD_ON)
    {
        /* Check if the Driver is initialized before using this function */
        if(PORT_NOT_INITIALIZED == Port_Status)
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_UNINIT);
        }
        else
        {
            /* Empty */
        }

        /* Checking the ability of changing the direction of a pin. */
        if(Port_PortArray[Pin].Dir_Changeable == Unchangeable_Direction )
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_DIRECTION_UNCHANGEABLE);
        }
        else
        {
            /* Empty */
        }

        /* Check if the used Pin is within the valid range */
        if(PORT_NUMBER_OF_USED_PINS <= Pin)
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_PARAM_PIN);
        }
        else
        {
            /* Empty */
        }
    }
#endif

    volatile uint32 * portPtr = NULL_PTR;

    switch(Port_PortArray[Pin].Port_Num)
    {
    case A:
        portPtr = (volatile uint32 *) GPIO_PORTA_BASE_ADDRESS;
        break;
    case B:
        portPtr = (volatile uint32 *) GPIO_PORTB_BASE_ADDRESS;
        break;
    case C:
        portPtr = (volatile uint32 *) GPIO_PORTC_BASE_ADDRESS;
        break;
    case D:
        portPtr = (volatile uint32 *) GPIO_PORTD_BASE_ADDRESS;
        break;
    case E:
        portPtr = (volatile uint32 *) GPIO_PORTE_BASE_ADDRESS;
        break;
    case F:
        portPtr = (volatile uint32 *) GPIO_PORTF_BASE_ADDRESS;
        break;
    }

    /* Setting the corresponding pin in the Direction register in case of output pin. */
    if(Direction == PORT_PIN_OUT)
    {
        SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIR_REG_OFFSET), Port_PortArray[Pin].Pin_Num);

        /* Initializing the pin in case of output pin. */
        if(Port_PortArray[Pin].Init_Value == HIGH)
        {
            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DATA_REG_OFFSET), Port_PortArray[Pin].Pin_Num);
        }
        else if(Port_PortArray[Pin].Init_Value == LOW)
        {
            CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DATA_REG_OFFSET), Port_PortArray[Pin].Pin_Num);
        }
        else
        {
            /* Empty */
        }
    }
    /* Clearing the corresponding pin in the Direction register in case of input pin.  */
    else if(Direction == PORT_PIN_IN)
    {
        CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIR_REG_OFFSET), Port_PortArray[Pin].Pin_Num);

        /* Configuring the internal resistor of the pin in case of input pin. */
        if(Port_PortArray[Pin].Resistor == PULL_UP)
        {
            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_PULL_UP_REG_OFFSET), Port_PortArray[Pin].Pin_Num);
        }
        else if(Port_PortArray[Pin].Resistor == PULL_DOWN)
        {
            SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_PULL_DOWN_REG_OFFSET), Port_PortArray[Pin].Pin_Num);
        }
        else
        {
            /* Empty */
        }
    }

}
#endif

/************************************************************************************
 * Service Name: Port_RefreshPortDirection
 * Service ID[hex]: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Refreshes port direction.
 ************************************************************************************/
void Port_RefreshPortDirection( void )
{
    uint8 count = 0;
    volatile uint32 * portPtr = NULL_PTR;

#if(PORT_DEV_ERROR_DETECT == STD_ON)
    {
        /* Check if the Driver is initialized before using this function. */
        if(PORT_NOT_INITIALIZED == Port_Status)
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_REFRESH_PORT_DIRECTION_SID, PORT_E_UNINIT);
        }
        else
        {
            /* Empty */
        }
    }
#endif

    for(count=0; count<PORT_NUMBER_OF_USED_PINS; count++)
    {
        if(Port_PortArray[count].Dir_Changeable == Changeable_Direction)
        {
            switch(Port_PortArray[count].Port_Num)
            {
            case A:
                portPtr = (volatile uint32 *) GPIO_PORTA_BASE_ADDRESS;
                break;
            case B:
                portPtr = (volatile uint32 *) GPIO_PORTB_BASE_ADDRESS;
                break;
            case C:
                portPtr = (volatile uint32 *) GPIO_PORTC_BASE_ADDRESS;
                break;
            case D:
                portPtr = (volatile uint32 *) GPIO_PORTD_BASE_ADDRESS;
                break;
            case E:
                portPtr = (volatile uint32 *) GPIO_PORTE_BASE_ADDRESS;
                break;
            case F:
                portPtr = (volatile uint32 *) GPIO_PORTF_BASE_ADDRESS;
                break;
            }

            /* Setting the corresponding pin in the Direction register in case of output pin. */
            if(Port_PortArray[count].Direction == PORT_PIN_OUT)
            {
                SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIR_REG_OFFSET), Port_PortArray[count].Pin_Num);

                /* Initializing the pin in case of output pin. */
                if(Port_PortArray[count].Init_Value == HIGH)
                {
                    SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DATA_REG_OFFSET), Port_PortArray[count].Pin_Num);
                }
                else if(Port_PortArray[count].Init_Value == LOW)
                {
                    CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DATA_REG_OFFSET), Port_PortArray[count].Pin_Num);
                }
                else
                {
                    /* Empty */
                }
            }
            /* Clearing the corresponding pin in the Direction register in case of input pin.  */
            else if(Port_PortArray[count].Direction == PORT_PIN_IN)
            {
                CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_DIR_REG_OFFSET), Port_PortArray[count].Pin_Num);

                /* Configuring the internal resistor of the pin in case of input pin. */
                if(Port_PortArray[count].Resistor == PULL_UP)
                {
                    SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_PULL_UP_REG_OFFSET), Port_PortArray[count].Pin_Num);
                }
                else if(Port_PortArray[count].Resistor == PULL_DOWN)
                {
                    SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_PULL_DOWN_REG_OFFSET), Port_PortArray[count].Pin_Num);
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
}

/************************************************************************************
 * Service Name: Port_GetVersionInfo
 * Service ID[hex]: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): versioninfo - Pointer to where to store the version information of this module.
 * Return value: None
 * Description: Returns the version information of this module.
 ************************************************************************************/
#if(PORT_VERSION_INFO_API == STD_ON)
void Port_GetVersionInfo( Std_VersionInfoType* versioninfo )
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if input pointer is not Null pointer */
    if(NULL_PTR == versioninfo)
    {
        /* Report to DET  */
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_GET_VERSION_INFO_SID, PORT_GET_VERSION_INFO_SID);
    }
    else
    {
        /* Empty */
    }
#endif /* (DIO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* Copy the vendor Id */
        versioninfo->vendorID = (uint16)PORT_VENDOR_ID;
        /* Copy the module Id */
        versioninfo->moduleID = (uint16)PORT_MODULE_ID;
        /* Copy Software Major Version */
        versioninfo->sw_major_version = (uint8)PORT_SW_MAJOR_VERSION;
        /* Copy Software Minor Version */
        versioninfo->sw_minor_version = (uint8)PORT_SW_MINOR_VERSION;
        /* Copy Software Patch Version */
        versioninfo->sw_patch_version = (uint8)PORT_SW_PATCH_VERSION;
    }
}
#endif

/************************************************************************************
 * Service Name: Port_SetPinMode
 * Service ID[hex]: 0x04
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): Pin - Port Pin ID number.
 *                  Mode - New Port Pin mode to be set on port pin.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Sets the port pin mode.
 ************************************************************************************/
void Port_SetPinMode( Port_PinType Pin, Port_PinModeType Mode )
{
#if(PORT_DEV_ERROR_DETECT == STD_ON)
    {
        /* Check if the Driver is initialized before using this function */
        if(PORT_NOT_INITIALIZED == Port_Status)
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_UNINIT);
        }
        else
        {
            /* Empty */
        }

        /* Check if the used pin is within the valid range */
        if(PORT_NUMBER_OF_USED_PINS <= Pin)
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_PARAM_PIN);
        }
        else
        {
            /* Empty */
        }

        /* Checking the ability of changing the direction of a pin. */
        if(Port_PortArray[Pin].Mode_Changeable == Unchangeable_Mode )
        {
            Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_MODE_UNCHANGEABLE);
        }
        else
        {
            /* Empty */
        }
    }
#endif

    volatile uint32 * portPtr = NULL_PTR;

    switch(Port_PortArray[Pin].Port_Num)
    {
    case A:
        portPtr = (volatile uint32 *) GPIO_PORTA_BASE_ADDRESS;
        break;
    case B:
        portPtr = (volatile uint32 *) GPIO_PORTB_BASE_ADDRESS;
        break;
    case C:
        portPtr = (volatile uint32 *) GPIO_PORTC_BASE_ADDRESS;
        break;
    case D:
        portPtr = (volatile uint32 *) GPIO_PORTD_BASE_ADDRESS;
        break;
    case E:
        portPtr = (volatile uint32 *) GPIO_PORTE_BASE_ADDRESS;
        break;
    case F:
        portPtr = (volatile uint32 *) GPIO_PORTF_BASE_ADDRESS;
        break;
    }

    /* Clearing the corresponding bit in the PORT_ALT_FUNC_REG in case of GPIO pin and Setting it in case of
     * ATERNATIVE function. */
    if(Mode == 0)
    {
        CLEAR_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_ALT_FUNC_REG_OFFSET), Port_PortArray[Pin].Pin_Num);

        /* Clearing the corresponding 4 bits in the PORT_CTL_REG. */
        *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_CTL_REG_OFFSET) &=\
                ~( (uint32)(Mode&0x0F) << (4*(Port_PortArray[Pin].Pin_Num)) );
    }
    else if( (Mode >= 1) && (Mode <= 14) )
    {
        SET_BIT( *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_ALT_FUNC_REG_OFFSET), Port_PortArray[Pin].Pin_Num);

        /* Setting the corresponding 4 bits in the PORT_CTL_REG to the specified mode number. */
        *(volatile uint32 *) ((volatile uint8 *) portPtr + PORT_CTL_REG_OFFSET) |=\
                ( (uint32)(Mode&0x0F)<<(4*(Port_PortArray[Pin].Pin_Num)) );
    }
    else
    {
        /* Empty */
    }

}
