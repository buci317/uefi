/*! @file PmicQg.c
 *
 *  PMIC-QG MODULE RELATED DECLARATION
 *  This file contains functions and variable declarations to support
 *  the PMIC QG file.
 *
 *  Copyright (c) 2018 Qualcomm Technologies, Inc.  All Rights Reserved.
 *  Qualcomm Technologies Proprietary and Confidential.
 */

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.


when       who    what, where, why
--------   ---    ---------------------------------------------------------- 
07/24/18   pbitra New File.

===========================================================================*/

/*===========================================================================

                     INCLUDE FILES FOR MODULE

===========================================================================*/
/**
  EFI interfaces
 */
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Protocol/EFIPmicQg.h>
#include <Protocol/EFIPmicPwrOn.h>
#include <Protocol/EFIPlatformInfo.h>
#include <Protocol/EFIChipInfo.h>
#include <Library/QcomTargetLib.h>
#include <Library/FuseControlLib.h>

#include "DDIPlatformInfo.h"

/**
SPMI depedency
*/
#include "SpmiBus.h"

/**
  PMIC Lib interfaces
 */
#include "pm_uefi.h"
#include "PmicFileLog.h"
#include "PmicQg.h"

#include "pm_qgauge.h"
#include "pm_version.h"
#include "pm_schg_batif.h"
#include "pm_schg_chgr.h"
#include "pm_schg_misc.h"
#include "pm_fg_mem_if.h"
#include <../../Library/PmicLib/utils/inc/pm_utils.h>
#include "pm_err_flags.h"
#include "pm_core_utils.h"
#include "pm_fg_adc_rr.h"

#include <Protocol/EFIPmicPwrOn.h>

/**
QCom Lib dependency
*/
//#include <Library/QcomLib.h>
//#include <Library/MemoryAllocationLib.h>
#include "string.h"
#include <Library/BaseMemoryLib.h>

/**
  ADC Dependencies
 */
#include <Protocol/EFIAdc.h>


/*===========================================================================

                        MACRO DEFINITIONS

===========================================================================*/
/* QG Peripheral dump */
#define PMIC_QG_PERIPHERAL_START_ADDR   0x4800
#define PMIC_QG_PERIPHERAL_NUM          6

/*===========================================================================

                        GLOBAL DATA DEFINITIONS

===========================================================================*/
EFI_PM_QG_CFGDATA_TYPE      gQgConfigData = {0};
STATIC UINT32               gQgPmicIndex  = 0, gQgSlaveIndex = 0;
extern EFI_GUID gQcomPmicPwrOnProtocolGuid;

/*===========================================================================

                        LOCAL FUNCTION DECLARATIONS

===========================================================================*/
VOID PmicQgPostExit(VOID);
EFI_STATUS PmicQg_Init(UINT32 PmicDeviceIndex,  IN EFI_PM_QG_CFGDATA_TYPE QgCfgData);
EFI_STATUS PmicQg_DisableBATTIDConversion(UINT32 PmicDeviceIndex);

/*===========================================================================

                        EXTERNAL FUNCTION DEFINITIONS

===========================================================================*/

/**
EFI_PmicQgExit()

@brief
Exit QGauge Module
*/
EFI_STATUS
EFIAPI
EFI_PmicQgExit
(
  UINT32 PmicDeviceIndex
)
{
  /* De-init interrupt, cancel timers etc..*/
  PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a \r\n", __FUNCTION__));

  PmicQgPostExit();

  return EFI_SUCCESS;
}

VOID PmicQgPostExit(VOID)
{
  EFI_CHIPINFO_PROTOCOL     *ChipInfoProtocol = NULL;
  EFIChipInfoIdType         eId = (EFIChipInfoIdType)0;
  gBS->LocateProtocol (&gEfiChipInfoProtocolGuid, NULL, (VOID **) &ChipInfoProtocol);
  if (NULL != ChipInfoProtocol)
  {
    ChipInfoProtocol->GetChipId(ChipInfoProtocol, &eId);
  }

  if ((eId == EFICHIPINFO_ID_MSM8994) && (PMIC_IS_PM8004 == pm_get_pmic_model(PM_DEVICE_2)))
  {
    PMIC_FILE_UART_DEBUG(( EFI_D_WARN, "******** UEFI IS NOT SUPPORTED ON DEVICE WITH PM8004 ******* \r\n"));
  }
}

/**
EFI_PmicQgInit()

@brief
Initializes QGauge Module
*/
EFI_STATUS
EFIAPI
EFI_PmicQgInit
(
  UINT32                      PmicDeviceIndex,
  EFI_PM_QG_CFGDATA_TYPE     *pQgCfgData
)
{
  EFI_STATUS Status = EFI_SUCCESS;

  if(NULL == pQgCfgData )
  {
    return EFI_INVALID_PARAMETER;
  }

  /* Zero out global data */
  SetMem (&gQgConfigData, sizeof(EFI_PM_QG_CFGDATA_TYPE), 0x00);

  /* Assign global Config Data */
  CopyMemS(&gQgConfigData, sizeof(EFI_PM_QG_CFGDATA_TYPE), pQgCfgData, sizeof(EFI_PM_QG_CFGDATA_TYPE));

  Status |= PmicQg_Init(PmicDeviceIndex, gQgConfigData);

  /* Enable after verification */
 // EFI_PmicQgDumpPeripheral();

  return Status;
}


/**
EFI_PmicQgBatteryStatus()

@brief
Returns Battery Status parameters such as State of Charge (SOC)
*/
EFI_STATUS
EFIAPI
EFI_PmicQgGetBatteryStatus

(
   IN  UINT32         PmicDeviceIndex,
   OUT EFI_PM_QG_BATT_STATUS_INFO *BattStsInfo
)
{
  EFI_STATUS Status   = EFI_SUCCESS;
  EFI_PM_QG_BATT_STATUS_INFO stsInfo = {0};

  if(NULL == BattStsInfo )
  {
    return EFI_INVALID_PARAMETER;
  }
  Status = PmicQg_GetBatteryStatus(PmicDeviceIndex, &stsInfo);

  *BattStsInfo = stsInfo;

  return Status;
}


/**
PmicQg_Init()

@brief
Initializes QGauge Module
*/
EFI_STATUS
PmicQg_Init
(
  IN UINT32                     PmicDeviceIndex,
  IN EFI_PM_QG_CFGDATA_TYPE     QgCfgData
)
{

  /* Init File log and UART log TBD enable after File log implementation */
  PmicFileLog_InitFileLog(QgCfgData.QgDbgCfg.PrintChargerAppDbgMsg, 
                          QgCfgData.QgDbgCfg.PrintChargerAppDbgMsgToFile,
                          QgCfgData.QgDbgCfg.FileLoggingLevelMask);

  return EFI_SUCCESS;
}

EFI_STATUS PmicQg_ReadBattTemp(INT32 *Batt_Temp)
{
	EFI_STATUS              Status = EFI_SUCCESS;
	EfiAdcDeviceChannelType channel;
	EfiAdcResultType        AdcResult = { 0 };
	static EFI_ADC_PROTOCOL       *pAdcProtocol = NULL;

	if (NULL == Batt_Temp)
	{
		return EFI_INVALID_PARAMETER;
	}
	if (!pAdcProtocol)
	{
		Status = gBS->LocateProtocol(&gEfiAdcProtocolGuid, NULL, (VOID**)&pAdcProtocol);
	}

	if ((EFI_ERROR(Status)) || (NULL == pAdcProtocol))
	{
		PMIC_DEBUG((EFI_D_ERROR, "PmicDxe:: %a: Failed to load ADC Protocol! Status = %r \r\n", __FUNCTION__, Status));
		return EFI_DEVICE_ERROR;
	}

	Status = pAdcProtocol->GetChannel(EFI_ADC_INPUT_BATT_THERM, sizeof(EFI_ADC_INPUT_BATT_THERM), &channel);
	if (EFI_ERROR(Status))
	{
		PMIC_DEBUG((EFI_D_ERROR, "PmicDxe:: %a: Failed to get ADC Channel for BATT_ID! Status = %r \r\n", __FUNCTION__, Status));
		return EFI_DEVICE_ERROR;
	}

	Status = pAdcProtocol->AdcRead(&channel, &AdcResult);
	if ((EFI_ERROR(Status)) || (EFI_ADC_RESULT_INVALID == AdcResult.eStatus))
	{
		PMIC_DEBUG((EFI_D_ERROR, "PmicDxe:: %a: Failed to read ADC Channel - BATT_ID! Status = %r \r\n", __FUNCTION__, Status));
		return EFI_DEVICE_ERROR;
	}
	*Batt_Temp = AdcResult.nPhysical;
	PMIC_DEBUG((EFI_D_ERROR, "PmicDxe:: %a: BATT_Temp = %d \r\n", __FUNCTION__, *Batt_Temp));
	return Status;

}

/**
PmicQg_GetBatteryStatus

@brief
Returns Battery Status parameters such as Voltage
*/
EFI_STATUS
PmicQg_GetBatteryStatus
(
   IN  UINT32         PmicDeviceIndex,
   OUT EFI_PM_QG_BATT_STATUS_INFO *BattStsInfo
)
{
  EFI_STATUS       Status   = EFI_SUCCESS;
  pm_err_flag_type errFlag  = PM_ERR_FLAG_SUCCESS;
  UINT32           VBat = 0;
  INT32            ibat = 0;
  INT32            BattTemp = 0;

  if(NULL == BattStsInfo )
  {
    return EFI_INVALID_PARAMETER;
  }

  /* Get Battery voltage */
  errFlag = pm_qgauge_get_vbat(PmicDeviceIndex, &VBat);
  Status = (PM_ERR_FLAG_SUCCESS == errFlag)? EFI_SUCCESS : EFI_DEVICE_ERROR;

  BattStsInfo->BatteryVoltage = VBat;

  /* Get Battery charge current */
  errFlag |= pm_qgauge_get_ibat(PmicDeviceIndex, &ibat);

  BattStsInfo->ChargeCurrent = ibat;

  errFlag |= PmicQg_ReadBattTemp(&BattTemp);

  BattStsInfo->BatteryTemperature = BattTemp;


  return (Status | errFlag);
}

EFI_STATUS PmicQg_DumpPeripheral( VOID )
{
  EFI_STATUS       Status  = EFI_SUCCESS;
  pm_err_flag_type errFlag = PM_ERR_FLAG_SUCCESS;

  errFlag = pm_qgauge_get_qgauge_pmic_info((UINT8 *)&gQgPmicIndex, (UINT8 *)&gQgSlaveIndex);
  if(PM_ERR_FLAG_SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a get_qgauge_pmic_info  Error (%d) \n\r", __FUNCTION__, errFlag));
    return EFI_UNSUPPORTED;
  }

  errFlag =  pm_core_utils_dump_peripheral(gQgSlaveIndex, PMIC_QG_PERIPHERAL_START_ADDR, PMIC_QG_PERIPHERAL_NUM);
  if(PM_ERR_FLAG_SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a QG pm_core_utils_dump_peripheral Error (%d) \r\n", __FUNCTION__, errFlag));
  }

  return (Status | errFlag);
}


/**
EFI_PmicFgDumpPeripheral()

@brief
 Dump FG Pheripheral
 */
EFI_STATUS
EFIAPI
EFI_PmicQgDumpPeripheral( VOID )
{
  EFI_STATUS              Status         = EFI_SUCCESS;

  if(!RETAIL)
  {
    if((EFI_SUCCESS == Status )&& (TRUE == gQgConfigData.QgDbgCfg.EnableChargerFgDump))
    {
     Status = PmicQg_DumpPeripheral();
    }
    else
    {
       PMIC_DEBUG(( EFI_D_WARN, "PmicDxe: EFI_PmicQgDumpPeripheral Disabled \r\n")); 
    }
  }
  else
  {
    return EFI_UNSUPPORTED;
  }

  return Status;
}

/**
EFI_PmicQgGetPmicInfo()

@brief
Provides PMIC Index on which QG resides
*/
EFI_STATUS
EFIAPI
EFI_PmicQgGetPmicInfo
(
    OUT EFI_PM_QG_PMIC_INFO *QgPmicInfo
)
{
  pm_err_flag_type errFlag = PM_ERR_FLAG_SUCCESS;

  if(!QgPmicInfo)
  {
    return EFI_INVALID_PARAMETER;
  }
  PMIC_DEBUG(( EFI_D_WARN, "PmicDxe: EFI_PmicQgGetPmicInfo: calling pm_qgauge_get_qgauge_pmic_info \r\n")); 

  errFlag = pm_qgauge_get_qgauge_pmic_info((UINT8 *)&gQgPmicIndex, (UINT8 *)&gQgSlaveIndex);

  
  PMIC_DEBUG(( EFI_D_WARN, "PmicDxe: EFI_PmicQgGetPmicInfo: pm_qgauge_get_qgauge_pmic_info, errFlag = %x \r\n", errFlag)); 
  QgPmicInfo->PmicIndex = gQgPmicIndex;
  QgPmicInfo->SlaveIndex = gQgSlaveIndex;

  return (PM_ERR_FLAG_SUCCESS == errFlag) ? EFI_SUCCESS : EFI_DEVICE_ERROR;

}

