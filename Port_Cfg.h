/*
 * Module: Dio
 * File Name: Dio_Cfg.h
 * Description: Header file for TM4C123GH6PM Microcontroller - Dio Driver
 * Author: Zyad Ahmed
 */

#ifndef PORT_CFG_H_
#define PORT_CFG_H_

/*************************************************************************
 *                             File Macros                               *
 *************************************************************************/

/* AUTOSAR RELEASE VERSION 4.0.3 */
#define PORT_CFG_AR_RELEASE_MAJOR_VERSION (4U)
#define PORT_CFG_AR_RELEASE_MINOR_VERSION (0U)
#define PORT_CFG_AR_RELEASE_PATCH_VERSION (3U)

/* MODULE VERSION 1.0.0 */
#define PORT_CFG_SW_MAJOR_VERSION (1U)
#define PORT_CFG_SW_MINOR_VERSION (0U)
#define PORT_CFG_SW_PATCH_VERSION (0U)

/*************************************************************************
 *                        Configurations Macros                          *
 *************************************************************************/

/* Pre-compile option for Development Error Detect */
#define PORT_DEV_ERROR_DETECT (STD_ON)

/* Pre-compile option for presence of Dio_FlipChannel API */
#define PORT_VERSION_INFO_API (STD_ON)

/* Pre-compile option for presence of Port_SetPinDirection API */
#define PORT_SET_PIN_DIRECTION_API (STD_ON)

/* The Number of the used pins of the target 43 - 4(JTAG). */
#define PORT_NUMBER_OF_USED_PINS (Port_PinType) 39





#endif /* PORT_CFG_H_ */
