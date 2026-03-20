/** 
  @file  EFIPmicQg.h
  @brief PMIC QGauge (QG) UEFI Protocol definitions.
           Estimates Battery State of Charge (SOC) and holds other required Battery parameters Information
           For E.g. Battery Charge Current, Voltage
*/
/*=============================================================================
  Copyright (c) 2018 Qualcomm Technologies, Incorporated.
  All rights reserved.
  Qualcomm Technologies, Confidential and Proprietary.
=============================================================================*/

/*=============================================================================
                              EDIT HISTORY


 when       who     what, where, why
 --------   ---     -----------------------------------------------------------
07/25/18    pbitra      Initial Version

=============================================================================*/

#ifndef __EFIPMICQG_H__
#define __EFIPMICQG_H__

/*===========================================================================
INCLUDE FILES
===========================================================================*/
#include "EFIPmicFg.h"

/*===========================================================================
MACRO DECLARATIONS
===========================================================================*/
/**
  Protocol version.
*/
#define PMIC_QG_REVISION 0x0000000000010001
/** @} */ /* end_addtogroup efi_pmicqg_constants */

/*  Protocol GUID definition */
/** @ingroup efi_pmicqg_protocol */
#define EFI_PMIC_QG_PROTOCOL_GUID \
  { 0xdfd415df, 0xb41d, 0x49d0, { 0xa8, 0xf4, 0x1e, 0xf8, 0x4e, 0x0c, 0x38, 0xce } }
/*===========================================================================
EXTERNAL VARIABLES
===========================================================================*/
/**
External reference to the PMIC Qg UEFI Protocol GUID.
*/

extern EFI_GUID gQcomPmicQgProtocolGuid;


/*===========================================================================
TYPE DEFINITIONS
===========================================================================*/
/**
Protocol declaration.
*/
typedef struct _EFI_QCOM_PMIC_QG_PROTOCOL  EFI_QCOM_PMIC_QG_PROTOCOL;


typedef struct {

  BOOLEAN  PrintChargerAppDbgMsgToFile;
  /**< Flag to Enable/Disable Charger debug messages to File.  */

  BOOLEAN  PrintChargerAppDbgMsg;
  /**< Flag to Enable/Disable Charger debug messages.  */

  BOOLEAN  EnableChargerFgDump;
  /**< Flag to Enable/Disable Charger FG periperal debugs*/

  UINT32 FileLoggingLevelMask;
  /**< Debug level mask for logging to file */
  /** refer to DebugLib.h */

  /* add other debug config here*/

}EFI_PM_QG_DEBUG_CFGDATA_TYPE;



typedef struct
{
  UINT32   ChargingTermCurrent;
  /**<  Charging termination current*/

  BOOLEAN  FgCondRestart;
  /**<  FG Conditional Restart on reset */

  UINT32   VBattEstDiffThreshold;
  /**<  FG Fuel Gauge Voltage Battery Threshold difference to decide FG Restart condition at FG Algo start */

  BOOLEAN  LoadBatteryProfile;
  /**<  Load Fuel Gauge Battery Profile profile for SOC estimation and accuracy */

  UINT32   VBatEmpty;
  /**<  VBat Empty threshold for empty interrupt */

  INT32    RconnComp;
  /**< Rconn compensation */

  EFI_PM_AUX_THERM_COEFFS           AuxThermCoeffs;
  /**<  Battery Aux Therm Coffes*/

  EFI_PM_HW_JEITA_THRESHOLD         HwJeitaThreshold;
  /**<  HW Jeita Thresholds used when HW Jeita is enabled */

  EFI_PM_SKIN_CHARGERHOT_THRESHOLD  SkinAndChargerHotThreshold;
  /**<  Battery Pmic Skin and Charger Hot Threshols */
  
  EFI_PM_QG_DEBUG_CFGDATA_TYPE      QgDbgCfg;

}EFI_PM_QG_CFGDATA_TYPE;


typedef struct _EFI_PM_QG_BATT_STATUS_INFO
{
  UINT32 StateOfCharge;
  INT32  ChargeCurrent;
  INT32  BatteryVoltage;
  INT32  BatteryTemperature;
}EFI_PM_QG_BATT_STATUS_INFO;

typedef struct
{
  UINT32 PmicIndex;
  UINT32 SlaveIndex;
} EFI_PM_QG_PMIC_INFO;

/*===========================================================================
  FUNCTION DEFINITIONS
===========================================================================*/
/* EFI_PMIC_QG_INIT */
/** @ingroup efi_pmicQgInit
  @par Summary
  Initializes QG Module

  @param[in] PmicDeviceIndex: Pmic Device Index (0 for primary)
  @param[in] QgCfgData: Qg Cfg data (EFI_PM_QG_CFGDATA_TYPE)
  @param[in] DbgCfgData: Debug config data (EFI_CHARGER_DEBUG_CFGDATA_TYPE )

 @return 
  EFI_SUCCESS           -- Function completed successfully. \n
  EFI_INVALID_PARAMETER -- Parameter is invalid. \n
  EFI_DEVICE_ERROR      -- Physical device reported an error. \n
  EFI_NOT_READY         -- Physical device is busy or not ready to
                           process this request.
*/
typedef
EFI_STATUS(EFIAPI *EFI_PMIC_QG_INIT)(
  IN UINT32                      PmicDeviceIndex,
  IN EFI_PM_QG_CFGDATA_TYPE     *pQgCfgData
);

/* EFI_PMIC_QG_EXIT */
/** @ingroup efi_pmicQgExit
  @par Summary
  Exit QG Module

  @param[in] PmicDeviceIndex: Pmic Device Index (0 for primary)

 @return
  EFI_SUCCESS           -- Function completed successfully. \n
  EFI_INVALID_PARAMETER -- Parameter is invalid. \n
  EFI_DEVICE_ERROR      -- Physical device reported an error. \n
  EFI_NOT_READY         -- Physical device is busy or not ready to
                           process this request.
*/
typedef
EFI_STATUS(EFIAPI *EFI_PMIC_QG_EXIT)( 
  IN UINT32 PmicDeviceIndex
);

/* EFI_PMIC_QG_DUMP_PERIPHERAL */
/** @ingroup efi_pmicQgDumpPeripheral
  @par Summary
    Dumps QG Pheripherals

  @param: Void

 @return
  EFI_SUCCESS           -- Function completed successfully. \n
  EFI_INVALID_PARAMETER -- Parameter is invalid. \n
  EFI_DEVICE_ERROR      -- Physical device reported an error. \n
  EFI_NOT_READY         -- Physical device is busy or not ready to
                           process this request.
*/
typedef
EFI_STATUS(EFIAPI *EFI_PMIC_QG_DUMP_PERIPHERAL )(
  VOID
);


/* EFI_PMIC_QG_GET_BATTERY_STS_INFO */
/** @ingroup efi_pmicQgGetBatteryStsInfo
  @par Summary
  Get Battery Status Information

  @param[in]  PmicDeviceIndex    : Pmic Device Index (0 for primary)
  @param[out] pBattStsInfo      :  Battery status info

 @return
  EFI_SUCCESS           -- Function completed successfully. \n
  EFI_INVALID_PARAMETER -- Parameter is invalid. \n
  EFI_DEVICE_ERROR      -- Physical device reported an error. \n
  EFI_NOT_READY         -- Physical device is busy or not ready to
                           process this request.
*/
typedef
EFI_STATUS(EFIAPI *EFI_PMIC_QG_GET_BATTERY_STS_INFO)(
  IN  UINT32          PmicDeviceIndex,
  OUT EFI_PM_QG_BATT_STATUS_INFO *pBattStsInfo
);

/* EFI_PMIC_QG_GET_BATT_ID */
/** @ingroup efi_pmicQgGetBatteryId
  @par Summary
  Get battery id

  @param[out] BattId           : Battery id

 @return
  EFI_SUCCESS           -- Function completed successfully. \n
  EFI_INVALID_PARAMETER -- Parameter is invalid. \n
  EFI_DEVICE_ERROR      -- Physical device reported an error. \n
  EFI_NOT_READY         -- Physical device is busy or not ready to
                           process this request.
*/
typedef
EFI_STATUS(EFIAPI *EFI_PMIC_QG_GET_BATTERY_ID)(
  OUT EFI_PM_BATTERY_ID *BatteryId
);

/* EFI_PMIC_QG_GET_PMIC_INFO */
/** @ingroup efi_pmicQgInit
  @par Summary
  Provides PMIC Index for QG Module

  @param[out] QgPmicInfo   Pmic Device Index (0 for primary)

 @return
  EFI_SUCCESS           -- Function completed successfully. \n
  EFI_INVALID_PARAMETER -- Parameter is invalid. \n
  EFI_DEVICE_ERROR      -- Physical device reported an error.
*/
typedef
EFI_STATUS(EFIAPI *EFI_PMIC_QG_GET_PMIC_INFO)(
  OUT EFI_PM_QG_PMIC_INFO *QgPmicInfo
);

/*===========================================================================
  PROTOCOL INTERFACE
===========================================================================*/
/** @ingroup efi_pmicQg_protocol
  @par Summary
  Qualcomm PMIC Battery Monitoring System (QG) Protocol interface.

  @par Parameters
  @inputprotoparams{pmic_Qg_proto_params.tex} 
*/
struct _EFI_QCOM_PMIC_QG_PROTOCOL
{
  UINT64                                 Revision;
  EFI_PMIC_QG_INIT                 		 QgInit;
  EFI_PMIC_QG_GET_BATTERY_STS_INFO       GetBatteryStatus;
  EFI_PMIC_QG_EXIT                 		 QgExit;
  EFI_PMIC_QG_DUMP_PERIPHERAL      		 DumpPeripheral;
  EFI_PMIC_QG_GET_PMIC_INFO        		 QgGetPmicInfo;
};

#endif  /* __EFIPMICQG_H__*/
