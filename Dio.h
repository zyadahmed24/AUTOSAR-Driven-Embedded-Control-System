/*
 * Module: Dio
 * File Name: Dio.h
 * Description: Header file for TM4C123GH6PM Microcontroller - Dio Driver
 * Author: Zyad Ahmed
 */

#ifndef DIO_H_
#define DIO_H_

/*************************************************************************
 *                            Module Macros                              *
 *************************************************************************/
/* Id for the company in the AUTOSAR
 * for example Mohamed Tarek's ID = 1000 :) */
#define DIO_VENDOR_ID    (1000U)

/* Dio Module ID */
#define DIO_MODULE_ID (120U)

/* Dio Instance ID */
#define DIO_INSTANCE_ID (0U)

/* AUTOSAR RELEASE VERSION 4.0.3 */
#define DIO_AR_RELEASE_MAJOR_VERSION (4U)
#define DIO_AR_RELEASE_MINOR_VERSION (0U)
#define DIO_AR_RELEASE_PATCH_VERSION (3U)

/* MODULE VERSION 1.0.0 */
#define DIO_SW_MAJOR_VERSION (1U)
#define DIO_SW_MINOR_VERSION (0U)
#define DIO_SW_PATCH_VERSION (0U)


/* Macros for Dio Status */
#define DIO_INITIALIZED                (1U)
#define DIO_NOT_INITIALIZED            (0U)

/*************************************************************************
 *                            Inclusions                                 *
 *************************************************************************/

/* AUTOSAR Standard Types Module */
#include "Std_Types.h"

/* AUTOSAR version checking between DIO and Std Types modules */
#if((STD_TYPES_AR_RELEASE_MAJOR_VERSION != DIO_AR_RELEASE_MAJOR_VERSION)\
||  (STD_TYPES_AR_RELEASE_MINOR_VERSION != DIO_AR_RELEASE_MINOR_VERSION)\
||  (STD_TYPES_AR_RELEASE_PATCH_VERSION != DIO_AR_RELEASE_PATCH_VERSION))
    #error "The AR version of Std_Types.h does not match the expected version"
#endif

/* MODULE version checking between DIO and Std Types modules */
#if((STD_TYPES_SW_MAJOR_VERSION != DIO_SW_MAJOR_VERSION)\
||  (STD_TYPES_SW_MINOR_VERSION != DIO_SW_MINOR_VERSION)\
||  (STD_TYPES_SW_PATCH_VERSION != DIO_SW_PATCH_VERSION))
    #error "The SW version of Std_Types.h does not match the expected version"
#endif


/* Dio Pre-Compile configurations Header file */
#include "Dio_Cfg.h"

/* AUTOSAR Version checking between Dio_Cfg.h and Dio.h files */
#if ((DIO_CFG_AR_RELEASE_MAJOR_VERSION != DIO_AR_RELEASE_MAJOR_VERSION)\
 ||  (DIO_CFG_AR_RELEASE_MINOR_VERSION != DIO_AR_RELEASE_MINOR_VERSION)\
 ||  (DIO_CFG_AR_RELEASE_PATCH_VERSION != DIO_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Dio_Cfg.h does not match the expected version"
#endif

/* MODULE version checking */
#if((DIO_CFG_SW_MAJOR_VERSION != DIO_SW_MAJOR_VERSION)\
||  (DIO_CFG_SW_MINOR_VERSION != DIO_SW_MINOR_VERSION)\
||  (DIO_CFG_SW_PATCH_VERSION != DIO_SW_PATCH_VERSION))
    #error "The SW version of Std_Types.h does not match the expected version"
#endif

/* Non AUTOSAR files */
#include "Common_Macros.h"


/*************************************************************************
 *                            Service IDs                                *
 *************************************************************************/

/* Service ID for DIO read Channel */
#define DIO_READ_CHANNEL_SID           (uint8)0x00

/* Service ID for DIO write Channel */
#define DIO_WRITE_CHANNEL_SID          (uint8)0x01

/* Service ID for DIO read Port */
#define DIO_READ_PORT_SID              (uint8)0x02

/* Service ID for DIO write Port */
#define DIO_WRITE_PORT_SID             (uint8)0x03

/* Service ID for DIO read Channel Group */
#define DIO_READ_CHANNEL_GROUP_SID     (uint8)0x04

/* Service ID for DIO write Channel Group */
#define DIO_WRITE_CHANNEL_GROUP_SID    (uint8)0x05

/* Service ID for DIO GetVersionInfo */
#define DIO_GET_VERSION_INFO_SID       (uint8)0x12

/* Service ID for DIO Init Channel */
#define DIO_INIT_SID                   (uint8)0x10

/* Service ID for DIO flip Channel */
#define DIO_FLIP_CHANNEL_SID           (uint8)0x11

/*************************************************************************
 *                          DET Error Codes                              *
 *************************************************************************/

/* Invalid channel name requested */
#define DIO_E_PARAM_INVALID_CHANNEL_ID (uint8)0x0A

/* API service called with “NULL pointer” parameter */
#define DIO_E_PARAM_CONFIG  (uint8)0x10

/* Invalid port name requested */
#define DIO_E_PARAM_INVALID_PORT_ID  (uint8)0x14

/* Invalid ChannelGroup passed */
#define DIO_E_PARAM_INVALID_GROUP  (uint8)0x1F

/* API service called with a NULL pointer. In case of this error,
 * the API service shall return immediately without any further action, beside reporting this development error. */
#define DIO_E_PARAM_POINTER  (uint8)0x20

/* API service used without module initialization is reported using following
 * error code (Not exist in AUTOSAR 4.0.3 DIO SWS Document). */
#define DIO_E_UNINIT                   (uint8)0xF0

/* Invalid Level Type used in write APIs is reported using following
 * error code (Not exist in AUTOSAR 4.0.3 DIO SWS Document). */
//#define DIO_E_PARAM_INVALID_LEVEL                   (uint8)0xF1

/*************************************************************************
 *                          Module Data Types                            *
 *************************************************************************/

/* Parameters of type Dio_ChannelType contain the numeric ID of a DIO channel. */
typedef uint8 Dio_ChannelType;

/* Parameters of type Dio_PortType contain the numeric ID of a DIO port. */
typedef uint8 Dio_PortType;

/* Dio_ChannelGroupType is the type for the definition of a channel group,
 * which consists of several adjoining channels within a port. */
typedef struct{
    /* This element mask which defines the positions of the channel group. */
    uint8 mask;
    /* This element shall be the position of the Channel Group on the port, counted from the LSB. */
    uint8 offest;
    /* This shall be the port on which the Channel group is defined. */
    Dio_PortType port;
}Dio_ChannelGroupType;

/* Dio_LevelType is the type for the possible levels that a DIO channel can have (input or output). */
typedef uint8 Dio_LevelType;

/* Dio_PortLevelType is the type for the value of a DIO port. */
typedef uint8 Dio_PortLevelType;


/* Dio_ConfigChannel holds the port and the pin number of the configured Channel */
typedef struct{
    /* Member contains the ID of the Port that this channel belongs to */
    Dio_PortType Port_Num;
    /* Member contains the ID of the Channel*/
    Dio_ChannelType Ch_Num;
}Dio_ConfigChannel;

/* Dio_ConfigPort holds the port numbers of the configured ports */
typedef struct{
    /* Member contains the ID of the Port that this channel belongs to */
    Dio_PortType Port_Num;
}Dio_ConfigPort;

/* Dio_ConfigGroup holds the group number of the configured groups */
typedef struct{
    /* Member contains a pointer that points to the structure of the channel group type */
    Dio_ChannelGroupType * Group_Num;
}Dio_ConfigGroup;


/* Dio_ConfigType is the type for all post-build configurable parameters of the DIO driver. */
typedef struct{
    /* Array of Dio_ConfigChannel structure with size of configured pins */
    Dio_ConfigChannel Channels[DIO_CONFIGURED_CHANNLES];
    Dio_ConfigPort    Ports[DIO_CONFIGURED_PORTS];
    Dio_ConfigGroup   Groups[DIO_CONFIGURED_CHANNELGROUPS];
}Dio_ConfigType;

/*************************************************************************
 *                            APIs Prototype                             *
 *************************************************************************/

/* The Dio_ReadChannel function shall return the value of the specified DIO channel. */
Dio_LevelType Dio_ReadChannel( Dio_ChannelType ChannelId );

/* If the specified channel is configured as an output channel,
 * the Dio_WriteChannel function shall set the specified Level for the specified channel. */
void Dio_WriteChannel( Dio_ChannelType ChannelId, Dio_LevelType Level );


/* The Dio_ReadPort function shall return the level of all channels of that port.
 * When reading a port which is smaller than the Dio_PortType using the Dio_ReadPort function,
 * the function shall set the bits corresponding to undefined port pins to 0. */
Dio_PortLevelType Dio_ReadPort( Dio_PortType PortId );

/* The Dio_WritePort function shall set the specified value for the specified port.
 * When the Dio_WritePort function is called, DIO Channels that are configured as input shall remain unchanged.
 * When writing a port which is smaller than the Dio_PortType using the Dio_WritePort function, the function shall ignore the MSB. */
void Dio_WritePort( Dio_PortType PortId, Dio_PortLevelType Level );


/* The Dio_ReadChannelGroup function shall read a subset of the adjoining bits of a port (channel group).
 * The Dio_ReadChannelGroup function shall do the masking of the channel group.
 * The Dio_ReadChannelGroup function shall do the shifting so that the values read by the function are aligned to the LSB. */
Dio_PortLevelType Dio_ReadChannelGroup( const Dio_ChannelGroupType* ChannelGroupIdPtr );

/* The Dio_WriteChannelGroup function shall set a subset of the adjoining bits of a port (channel group) to a specified level.
 * The Dio_WriteChannelGroup shall not change the remaining channels of the port and channels which are configured as input.
 * The Dio_WriteChannelGroup function shall do the masking of the channel group. */
void Dio_WriteChannelGroup( const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level );


/* The Dio_GetVersionInfo function shall return the version information of this module.
 * The Dio_GetVersionInfo function shall be pre-compile time configurable (On/Off) by the configuration parameter DioVersionInfoApi. */
#if(DIO_VERSION_INFO_API == 1)
    void Dio_GetVersionInfo( Std_VersionInfoType* VersionInfo );
#endif


/* The Dio_Init function shall initialize all global variables of the DIO module. */
void Dio_Init( const Dio_ConfigType* ConfigPtr );

/*  */
#if(DIO_FLIP_CHANNEL_API == 1)
 Dio_LevelType Dio_FlipChannel( Dio_ChannelType ChannelId );
#endif

/*************************************************************************
 *                          External Variable                            *
 *************************************************************************/

extern const Dio_ConfigType Dio_Configuration;

#endif /* DIO_H_ */
