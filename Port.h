/*
 * Module: Port
 * File Name: Port.h
 * Description: Header file for TM4C123GH6PM Microcontroller - Port Driver
 * Author: Zyad Ahmed
 */

#ifndef PORT_H_
#define PORT_H_

/*************************************************************************
 *                            Module Macros                              *
 *************************************************************************/
/* Id for the company in the AUTOSAR
 * for example Mohamed Tarek's ID = 1000 :) */
#define PORT_VENDOR_ID    (1000U)

/* Dio Module ID */
#define PORT_MODULE_ID (120U)

/* Dio Instance ID */
#define PORT_INSTANCE_ID (0U)

/* AUTOSAR RELEASE VERSION 4.0.3 */
#define PORT_AR_RELEASE_MAJOR_VERSION (4U)
#define PORT_AR_RELEASE_MINOR_VERSION (0U)
#define PORT_AR_RELEASE_PATCH_VERSION (3U)

/* MODULE VERSION 1.0.0 */
#define PORT_SW_MAJOR_VERSION (1U)
#define PORT_SW_MINOR_VERSION (0U)
#define PORT_SW_PATCH_VERSION (0U)


/* Macros for Dio Status */
#define PORT_INITIALIZED                (1U)
#define PORT_NOT_INITIALIZED            (0U)

/*************************************************************************
 *                            Inclusions                                 *
 *************************************************************************/

/* AUTOSAR Standard Types Module */
#include "Std_Types.h"

/* AUTOSAR version checking between PORT and Std Types modules */
#if((STD_TYPES_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
        ||  (STD_TYPES_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
        ||  (STD_TYPES_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Std_Types.h does not match the expected version"
#endif

/* MODULE version checking between PORT and Std Types modules */
#if((STD_TYPES_SW_MAJOR_VERSION != PORT_SW_MAJOR_VERSION)\
        ||  (STD_TYPES_SW_MINOR_VERSION != PORT_SW_MINOR_VERSION)\
        ||  (STD_TYPES_SW_PATCH_VERSION != PORT_SW_PATCH_VERSION))
#error "The SW version of Std_Types.h does not match the expected version"
#endif


/* Port Pre-Compile configurations Header file */
#include "Port_Cfg.h"

/* AUTOSAR Version checking between Port_Cfg.h and Port.h files */
#if ((PORT_CFG_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
        ||  (PORT_CFG_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
        ||  (PORT_CFG_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Port_Cfg.h does not match the expected version"
#endif

/* MODULE version checking */
#if((PORT_CFG_SW_MAJOR_VERSION != PORT_SW_MAJOR_VERSION)\
        ||  (PORT_CFG_SW_MINOR_VERSION != PORT_SW_MINOR_VERSION)\
        ||  (PORT_CFG_SW_PATCH_VERSION != PORT_SW_PATCH_VERSION))
#error "The SW version of Std_Types.h does not match the expected version"
#endif

/* Non AUTOSAR files */
#include "Common_Macros.h"
#include "Port_BaseAdds.h"

/*************************************************************************
 *                            Service IDs                                *
 *************************************************************************/

/* Service ID for PORT initialization API Channel */
#define PORT_INIT_SID           (uint8)0x00

/* Service ID for PORT set pin direction Channel */
#define PORT_SET_PIN_DIRECTION_SID          (uint8)0x01

/* Service ID for PORT refresh port direction */
#define PORT_REFRESH_PORT_DIRECTION_SID              (uint8)0x02

/* Service ID for PORT get version info */
#define PORT_GET_VERSION_INFO_SID             (uint8)0x03

/* Service ID for PORT set pin mode */
#define PORT_SET_PIN_MODE_SID     (uint8)0x04

/*************************************************************************
 *                          DET Error Codes                              *
 *************************************************************************/

/* Incorrect Port Pin ID passed. */
#define PORT_E_PARAM_PIN  (uint8)0x0A

/* Port Pin not configured as changeable. */
#define PORT_E_DIRECTION_UNCHANGEABLE  (uint8)0x0B

/* Port_Init service called with wrong parameter. */
#define PORT_E_PARAM_CONFIG  (uint8)0x0C

/* Port Pin Mode passed not valid. */
#define PORT_E_PARAM_INVALID_MODE  (uint8)0x0D

/* Port_SetPinMode service called when the mode is unchangeable. */
#define PORT_E_MODE_UNCHANGEABLE  (uint8)0x0E

/* API service called prior to module initialization. */
#define PORT_E_UNINIT                   (uint8)0x0F

/* API called with a NULL Pointer Parameter. */
#define PORT_E_PARAM_POINTER                   (uint8)0x10

/*************************************************************************
 *                          Module Data Types                            *
 *************************************************************************/

/* Data type for the symbolic name of a port pin. */
typedef uint8 Port_PinType;

/* Possible directions of a port pin. */
typedef enum{
    PORT_PIN_IN,
    PORT_PIN_OUT
}Port_PinDirectionType;

/* Different port pin modes. */
typedef uint8 Port_PinModeType;

/* Data type for the symbolic name of a port. */
typedef enum{
    A, B, C, D, E, F
}Port_PortType;

/* Data type for the type of the resistor in case of input pin. */
typedef enum{
    PULL_UP,
    PULL_DOWN
}Port_ResistorType;

/* Data type for the initial value of the pin in case of output pin. */
typedef enum{
    LOW,
    HIGH
}Port_InitValue;

/* Data type for the ability to change the mode of a pin. */
typedef enum{
    Changeable_Mode,
    Unchangeable_Mode
}Port_PinModeChangeable;

/* Data type for ability to change the direction of a pin. */
typedef enum{
    Changeable_Direction,
    Unchangeable_Direction
}Port_PinDirectionChangeable;

/* Data type for the digital and analog pin type. */
typedef enum{
    Digital,
    Analog
}Port_PinSignalType;

/* Data type for the configuration parameters of a single pin. */
typedef struct{
    Port_PortType Port_Num;
    Port_PinType  Pin_Num;
    Port_PinDirectionType Direction;
    Port_PinSignalType Signal_DigitalOrAnalog;
    Port_PinModeType Mode;
    Port_ResistorType Resistor;
    Port_InitValue Init_Value;
    Port_PinModeChangeable Mode_Changeable;
    Port_PinDirectionChangeable Dir_Changeable;
}Port_PinConfigType;

/* Type of the external data structure containing the initialization data for this module. */
typedef struct{
    Port_PinConfigType Configs[PORT_NUMBER_OF_USED_PINS];
}Port_ConfigType;

/*************************************************************************
 *                              Pins ID                                  *
 *************************************************************************/

#define PA0 (Port_PinType) 0
#define PA1 (Port_PinType) 1
#define PA2 (Port_PinType) 2
#define PA3 (Port_PinType) 3
#define PA4 (Port_PinType) 4
#define PA5 (Port_PinType) 5
#define PA6 (Port_PinType) 6
#define PA7 (Port_PinType) 7

#define PB0 (Port_PinType) 8
#define PB1 (Port_PinType) 9
#define PB2 (Port_PinType) 10
#define PB3 (Port_PinType) 11
#define PB4 (Port_PinType) 12
#define PB5 (Port_PinType) 13
#define PB6 (Port_PinType) 14
#define PB7 (Port_PinType) 15

//#define PC0 (Port_PinType) 16
//#define PC1 (Port_PinType) 17
//#define PC2 (Port_PinType) 18
//#define PC3 (Port_PinType) 19

#define PC4 (Port_PinType) 16
#define PC5 (Port_PinType) 17
#define PC6 (Port_PinType) 18
#define PC7 (Port_PinType) 19

#define PD0 (Port_PinType) 20
#define PD1 (Port_PinType) 21
#define PD2 (Port_PinType) 22
#define PD3 (Port_PinType) 23
#define PD4 (Port_PinType) 24
#define PD5 (Port_PinType) 25
#define PD6 (Port_PinType) 26
#define PD7 (Port_PinType) 27

#define PE0 (Port_PinType) 28
#define PE1 (Port_PinType) 29
#define PE2 (Port_PinType) 30
#define PE3 (Port_PinType) 31
#define PE4 (Port_PinType) 32
#define PE5 (Port_PinType) 33

#define PF0 (Port_PinType) 34
#define PF1 (Port_PinType) 35
#define PF2 (Port_PinType) 36
#define PF3 (Port_PinType) 37
#define PF4 (Port_PinType) 38

/*************************************************************************
 *                            Macros for use                             *
 *************************************************************************/

#define GPIO (uint8) 0

#define PIN0 (uint8) 0
#define PIN1 (uint8) 1
#define PIN2 (uint8) 2
#define PIN3 (uint8) 3
#define PIN4 (uint8) 4
#define PIN5 (uint8) 5
#define PIN6 (uint8) 6
#define PIN7 (uint8) 7

/*************************************************************************
 *                            APIs Prototype                             *
 *************************************************************************/

/* The function Port_Init shall initialize ALL ports and port pins with
 * the configuration set pointed to by the parameter ConfigPtr. */
void Port_Init( const Port_ConfigType* ConfigPtr );

/* The function Port_SetPinDirection shall set the port pin direction during runtime. */
void Port_SetPinDirection( Port_PinType Pin, Port_PinDirectionType Direction );

/* The function Port_RefreshPortDirection shall refresh the direction of
 * all configured ports to the configured direction (PortPinDirection). */
#if(PORT_SET_PIN_DIRECTION_API == STD_ON)
void Port_RefreshPortDirection( void );
#endif

/* The function Port_GetVersionInfo shall return the version information of this module.
 * The function Port_GetVersionInfo shall be pre compile time configurable On/Off by the configuration parameter PortVersionInfoApi. */
#if(PORT_VERSION_INFO_API == STD_ON)
void Port_GetVersionInfo( Std_VersionInfoType* versioninfo );
#endif

/* The function Port_SetPinMode shall set the port pin mode of the referenced pin during runtime. */
void Port_SetPinMode( Port_PinType Pin, Port_PinModeType Mode );

/*************************************************************************
 *                          External Variable                            *
 *************************************************************************/

extern const Port_ConfigType Port_Configuration;

#endif /* PORT_H_ */
