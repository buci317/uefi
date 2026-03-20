/*! @file PmicScpqProtocol.c 

*  PMIC- SCPQ MODULE RELATED DECLARATION
*  This file contains functions and variable declarations to support 
*  the PMIC SCPQ (Switch Mode Battery Charger) module.
*
*  Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
*  Qualcomm Technologies Inc Proprietary and Confidential.
*/

/*===========================================================================

EDIT HISTORY FOR MODULE

This section contains comments describing changes made to the module.
Notice that changes are listed in reverse chronological order.


when       who     what, where, why
--------   ---     --------------------------------------------------------------------------
02/19/20   st      Initial draft
===========================================================================*/

/*===========================================================================

INCLUDE FILES FOR MODULE

===========================================================================*/

#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/QcomTargetLib.h>
#include <Library/FuseControlLib.h>

#include "pm_version.h"
#include "pm_scpq_usb.h"
#include "pm_scpq_typec.h"
#include "pm_scpq_misc.h"
#include "pm_scpq_batif.h"
#include "pm_scpq_chgr.h"
#include "pm_scpq_dcdc.h"
#include "pm_bmd.h"

#include <Protocol/EFIPmicSchg.h>
#include <Library/DebugLib.h>
#include <Library/UsbSharedLib.h>
#include <api/dal/DALSys.h>
#include "PmicFileLog.h"
/**
  PMIC Lib interfaces
 */
#include "pm_uefi.h"
#include "pm_core_utils.h"

#define MAX_CHARGING_PORT   4

STATIC EFI_PM_SCHG_CFGDATA_TYPE gScpqCfgData = {0}; 

STATIC UINT32  gScpqPmicIndex[MAX_CHARGING_PORT] = { 0 };
STATIC UINT32  gScpqSlaveIndex[MAX_CHARGING_PORT] = { 0 };
STATIC UINT32  gChargerCount = 0;

/*Charger dump */
#define PMIC_SCPQ_PERIPHERAL_START_ADDR      0x1000
#define PMIC_SCPQ_MISC_PERIPHERAL_START_ADDR 0x1600
#define PMIC_SCPQ_PERIPHERAL_NUM        5


#define PMIC_SCPQ_MAX_APSD_DONE_CHECK_ITERATION 10
#define PM_SCPQ_200_MS_WAIT                     200000 //200 milli Second wait


EFI_STATUS PmicScpqDumpPeripheral( VOID );
EFI_STATUS PmicScpqSetHwAfpThresholds(UINT32 PmicDeviceIndex, INT32 HotThreshold, INT32 ColdThreshold);
EFI_STATUS PmicScpqSetDieTempThresholds(UINT32 PmicDeviceIndex, INT32 HotThreshold, INT32 TooHotThreshold);
EFI_STATUS PmicScpqSetThermRegSrcCfg(UINT32 PmicDeviceIndex, BOOLEAN SkinEnable, BOOLEAN DieEnable, BOOLEAN ComparatorEnable);
/*===========================================================================
EXTERNAL FUNCTION DECLARATIONS
===========================================================================*/

/**
EFI_PmicScpqDumpPeripheral()

@brief
 Dump SCPQ Peripheral
 */
EFI_STATUS
EFIAPI
EFI_PmicSchgDumpPeripheral( VOID )
{
  EFI_STATUS              Status         = EFI_SUCCESS;

  if(!RETAIL)
  {
    Status = PmicScpqDumpPeripheral();
  }
  else
  {
    return EFI_UNSUPPORTED;
  }
  return Status;
}


/**
EFI_PmicSchgInit ()

@brief
Initializes SCPQ
*/
EFI_STATUS
EFIAPI
EFI_PmicSchgInit
(
  IN UINT32 PmicDeviceIndex,
  IN EFI_PM_SCHG_CFGDATA_TYPE ScpqCfgData,
  IN BOOLEAN bDbgBoard
)
{
  EFI_STATUS Status = EFI_SUCCESS;
  pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
  
  DALSYS_memscpy(&gScpqCfgData, sizeof(EFI_PM_SCHG_CFGDATA_TYPE), &ScpqCfgData, sizeof (EFI_PM_SCHG_CFGDATA_TYPE));
  
  /* enable interrupt for usb re-insertion  */
  errFlag |= pm_scpq_usb_irq_set_trigger(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN, PM_IRQ_TRIGGER_ACTIVE_LOW);
  errFlag |= pm_scpq_usb_irq_enable(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN, TRUE);

  /* enable interrupt for batt therm and batt id missing detection  */
  errFlag |= pm_scpq_batif_irq_set_trigger(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING, PM_IRQ_TRIGGER_ACTIVE_LOW);
  errFlag |= pm_scpq_batif_irq_enable(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING, TRUE);
  
  /* enable interrupt for charger watchdog bark/bite interrupt */
  errFlag |= pm_scpq_misc_irq_set_trigger(PmicDeviceIndex, PM_SCPQ_MISC_IRQ_WDOG_BARK, PM_IRQ_TRIGGER_RISING_EDGE);
  errFlag |= pm_scpq_misc_irq_enable(PmicDeviceIndex, PM_SCPQ_MISC_IRQ_WDOG_BARK, TRUE);

  /*Enable battery missing detection using BATT ID and BATT THERM PIN */
  errFlag |= pm_scpq_batif_cfg_batt_missing_src(PmicDeviceIndex , PM_SCPQ_BAT_MISS_SRC_CFG_PIN_SRC_EN, TRUE);

  /* Battery Missing Config */
  errFlag |= pm_bmd_src_ctl(PmicDeviceIndex, (pm_bmd_src_ctl_sel_type)ScpqCfgData.BattMissingCfg);

  errFlag |= pm_scpq_chgr_set_float_volt(PmicDeviceIndex, ScpqCfgData.ChgFvMax);
  errFlag |= pm_scpq_chgr_set_charge_current(PmicDeviceIndex, PM_SCPQ_CHGR_FAST_CHARGE_CURRENT, ScpqCfgData.ChgFccMax);

  /* Use APSD result to control Input Current Limit */
  /* Enable ICL override for Agatti */
  errFlag |= pm_scpq_usb_enable_icl_override_after_apsd(PmicDeviceIndex, TRUE);

  if(gScpqCfgData.SchgDbgCfg.EnableChargerFgDump)
  {
    EFI_PmicSchgDumpPeripheral();
  }

  //set HW AFP thresholds and pmic die temp thresholds, if using real battery (not debug board)
  if (!bDbgBoard)
  {
	  Status |= PmicScpqSetHwAfpThresholds(PmicDeviceIndex, ScpqCfgData.HwAfpHotThreshold, ScpqCfgData.HwAfpColdThreshold);
  }
  
  Status |= PmicScpqSetThermRegSrcCfg(PmicDeviceIndex, ScpqCfgData.EnableSkinTempINov, ScpqCfgData.EnableDieTempINov, ScpqCfgData.EnableDieTempCompINov);
  if (ScpqCfgData.SchgSkinDieTemp.ProgramSkinAndChargerHotThreshold)
  {
	  /* Set the die temp theshold */
	  Status |= PmicScpqSetDieTempThresholds(PmicDeviceIndex, ScpqCfgData.SchgSkinDieTemp.ChargerHotInC, ScpqCfgData.SchgSkinDieTemp.ChargerTooHotInC);
  }

  return Status;
}

/*
@brief
De-Initializes SCPQ
*/
EFI_STATUS
EFIAPI
EFI_PmicSchgExit
(
  IN UINT32 PmicDeviceIndex
)
{
  EFI_STATUS Status = EFI_SUCCESS;
  pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;

  /* TBD: placeholder for de init interrupt, cancel timers etc..*/
  errFlag |= pm_scpq_usb_irq_enable(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN, FALSE);
  /*clear the interrupt*/
  errFlag |= pm_scpq_usb_irq_clear(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN);
  errFlag |= pm_scpq_batif_irq_enable(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING, FALSE);
  errFlag |= pm_scpq_misc_irq_enable(PmicDeviceIndex, PM_SCPQ_MISC_IRQ_WDOG_BARK, FALSE);

  /*clear the interrupt*/
  errFlag |= pm_scpq_usb_irq_clear(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN);
  errFlag |= pm_scpq_batif_irq_clear(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING);
  errFlag |= pm_scpq_misc_irq_clear(PmicDeviceIndex, PM_SCPQ_MISC_IRQ_WDOG_BARK);

  Status = (errFlag == PM_ERR_FLAG__SUCCESS) ? EFI_SUCCESS : EFI_DEVICE_ERROR;

  return Status;
}


/**
EFI_PmicSchgEnableCharger ()

@brief
Enable charging
*/
EFI_STATUS
EFIAPI
EFI_PmicSchgEnableCharger
(
  IN UINT32  PmicDeviceIndex,
  IN BOOLEAN ChargerEnable
)
{
  EFI_STATUS           Status  = EFI_SUCCESS;
  pm_err_flag_type     errFlag = PM_ERR_FLAG__SUCCESS;
  pm_scpq_chgr_status_type    charger_status;
  BOOLEAN              HWChargingEnabled = FALSE;

  PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a ChargerEnable: %d (0: Disable Charging, 1: Enable Charging)\r\n", __FUNCTION__, ChargerEnable ));

  errFlag |= pm_scpq_chgr_get_chgr_status(PmicDeviceIndex, &charger_status);
  HWChargingEnabled = charger_status.chg_en_status.charging_enable;
  if(HWChargingEnabled == ChargerEnable)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a No action required ChargerEnable = %d HWChargingEnable = %d charging_enable = %d \n\r", __FUNCTION__, 
                ChargerEnable, HWChargingEnabled, charger_status.chg_en_status.charging_enable));
  }
  else
  {
    /* If Charging is disabled, and API is called to enable charging
       or if Charging is enabled and API is called to disable charging
       Perform register write */
    errFlag |= pm_scpq_chgr_enable_charging(PmicDeviceIndex, ChargerEnable);
    
  }
  Status = (PM_ERR_FLAG__SUCCESS == errFlag) ? EFI_SUCCESS : EFI_DEVICE_ERROR;

  return (Status);
}

EFI_STATUS
EFIAPI
EFI_PmicSchgUsbinValid
(
  IN  UINT32 PmicDeviceIndex,
  OUT BOOLEAN *Valid
)
{
  EFI_STATUS            Status  = EFI_SUCCESS;
  pm_err_flag_type      errFlag = PM_ERR_FLAG__SUCCESS;
  BOOLEAN               UsbinPlugedIn;

  if(NULL == Valid)
  {
    Status = EFI_INVALID_PARAMETER;
  }
  else
  {
    /*Read IRQ real time status*/
    errFlag = pm_scpq_usb_irq_status(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN, PM_IRQ_STATUS_RT,(boolean*)&UsbinPlugedIn);

    Status = (PM_ERR_FLAG__SUCCESS == errFlag)? PM_ERR_FLAG__SUCCESS : EFI_DEVICE_ERROR;

    *Valid = (UsbinPlugedIn) ? TRUE : FALSE;
  }

  return Status;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgGetPowerPath
(
  IN  UINT32                  PmicDeviceIndex,
  OUT PM_SCHG_POWER_PATH_TYPE *PowerPath
)
{
  EFI_STATUS                  Status  = EFI_SUCCESS;
  return Status;
}


/**
EFI_PmicSchgIsBatteryPresent ()

@brief
Gets battery presence status
*/
EFI_STATUS
EFIAPI
EFI_PmicSchgIsBatteryPresent
(
  IN  UINT32 PmicDeviceIndex,
  OUT BOOLEAN *BatteryPresent
)
{
  EFI_STATUS        Status        = EFI_SUCCESS;
  pm_err_flag_type  errFlag       = PM_ERR_FLAG__SUCCESS;
  BOOLEAN           BattMissingLatched = FALSE;
  BOOLEAN           BattMissingRT = FALSE;
  STATIC BOOLEAN    FirstDetectionDone = FALSE;

  if(NULL == BatteryPresent)
  {
    return EFI_INVALID_PARAMETER;
  }
  else
  {
    /* Check BAT_THERM_OR_ID_MISSING Interrupt Latched status. */
    errFlag = pm_scpq_batif_irq_status(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING, PM_IRQ_STATUS_LATCHED, (boolean *)&BattMissingLatched);
    errFlag |= pm_scpq_batif_irq_status(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING, PM_IRQ_STATUS_RT, (boolean *)&BattMissingRT);
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Battery Missing: %d, Battery Missing Latched: %d (0: present, 1: missing)\r\n", __FUNCTION__, BattMissingRT, BattMissingLatched));
    if (BattMissingLatched == TRUE)
    {
      /*clear the interrupt*/
      errFlag |= pm_scpq_batif_irq_clear(PmicDeviceIndex, PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING);
    }

    if (!FirstDetectionDone)
    {
      //first time use RT battery missing due to the latched status may not be set if the battery is missing before device reboot
      //then the edge trigger is already missed, so the latched status will show not missing, but RT status will always refect the 
      //true battery missing status.
      *BatteryPresent = (BattMissingRT) ? FALSE : TRUE;
      FirstDetectionDone = TRUE;
    }
    else
    {
      //if latched is asserted or missing RT is asserted, either is true, battery is missing.
      *BatteryPresent = (BattMissingLatched | BattMissingRT) ? FALSE : TRUE;
    }

    Status = (PM_ERR_FLAG__SUCCESS == errFlag)? EFI_SUCCESS : EFI_DEVICE_ERROR;
  }

  return Status;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgGetChargerPortType
(
  IN  UINT32 PmicDeviceIndex,
  OUT EFI_PM_SCHG_CHGR_PORT_TYPE *PortType
)
{
  pm_err_flag_type  errFlag       = PM_ERR_FLAG__SUCCESS;
  BOOLEAN           ApsdDoneStatus = FALSE;
  UINT32            ApsdDoneCheckIteration = 0;
  if(NULL == PortType)
  {
    return EFI_INVALID_PARAMETER;
  }
  *PortType = EFI_PM_SCHG_CHG_PORT_INVALID;
  do
  {
    errFlag = pm_scpq_usb_get_apsd_status(PmicDeviceIndex, PM_SCPQ_USB_APSD_STATUS_APSD_DTC_STATUS_DONE , &ApsdDoneStatus);
    PMIC_UART_DEBUG(( EFI_D_WARN, "PmicDxe:: %a APSD done status: %d \n\r", __FUNCTION__, ApsdDoneStatus));
    if(PM_ERR_FLAG__SUCCESS != errFlag)
    {
      break;
    }
    if(TRUE == ApsdDoneStatus)
    {
      errFlag = (pm_err_flag_type)usb_shared_charger_detect((qusb_chg_detect_type*) PortType); 
      if(PM_ERR_FLAG__SUCCESS != errFlag)
      {
        break;
      }
	  if((*PortType == EFI_PM_SCHG_CHG_PORT_CDP_CHARGER) || (*PortType == EFI_PM_SCHG_CHG_PORT_SDP_CHARGER))
 	  {
  		usb_shared_dp_toggle(200);
		PMIC_DEBUG((EFI_D_ERROR, "Enabled Vbus"));
  	  }
    }
    else
    {
      PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a APSD not done, stalling for 200mS before re-checking \n\r", __FUNCTION__));
      gBS->Stall(PM_SCPQ_200_MS_WAIT);
    }
    ApsdDoneCheckIteration ++;
  }while ((FALSE == ApsdDoneStatus) && (ApsdDoneCheckIteration < PMIC_SCPQ_MAX_APSD_DONE_CHECK_ITERATION));
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    *PortType = EFI_PM_SCHG_CHG_PORT_INVALID;
    return EFI_DEVICE_ERROR;
  }
  return EFI_SUCCESS;
}



EFI_STATUS
EFIAPI
EFI_PmicSchgConfigOtg
(
IN  UINT32                    PmicDeviceIndex,
IN  EFI_PM_SCHG_DCDC_OTG_CFG_TYPE  OtgCfgType,
IN  BOOLEAN                   SetValue
)
{
//TODO
	EFI_STATUS             Status = EFI_SUCCESS;
	pm_err_flag_type       errFlag = PM_ERR_FLAG__SUCCESS;

	errFlag = pm_scpq_dcdc_config_otg((uint32)PmicDeviceIndex, (pm_scpq_dcdc_otg_cfg_type)OtgCfgType, SetValue);

	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		Status = EFI_DEVICE_ERROR;
	}

	return Status;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgSetOtgILimit
(
IN  UINT32   PmicDeviceIndex,
IN  UINT32   ImAmp
)
{
  return EFI_SUCCESS;
}


/**
  Sets Maximum USB current

  @param MaxCurrent  Current to be set

  @return
  EFI_SUCCESS:           Function returned successfully.
  EFI_INVALID_PARAMETER: A Parameter was incorrect.
  EFI_DEVICE_ERROR:      The physical device reported an error.
  EFI_NOT_READY:         The physical device is busy or not ready to
                         process this request.
*/

EFI_STATUS
EFIAPI
EFI_PmicSchgSetUsbMaxCurrent
(
  IN UINT32 PmicDeviceIndex,
  IN UINT32 MaxCurrent
)
{
    EFI_STATUS        Status  = EFI_SUCCESS;
    pm_err_flag_type  errFlag = PM_ERR_FLAG__SUCCESS;

    /* set desired MAX current */
    errFlag |= pm_scpq_usb_set_icl_cfg(PmicDeviceIndex, MaxCurrent);

    if(PM_ERR_FLAG__SUCCESS != errFlag)
    {
      Status = EFI_DEVICE_ERROR;
    }

    return Status;
}



EFI_STATUS
EFIAPI
EFI_PmicSchgEnableAfpMode
(
  IN  UINT32   PmicDeviceIndex
)
{
  EFI_STATUS        Status  = EFI_SUCCESS;
  pm_err_flag_type  errFlag = PM_ERR_FLAG__SUCCESS;
  
  /* AFP not supported on Cocos1.x */
  if(PMIC_IS_PM2250 == pm_get_pmic_model(PmicDeviceIndex) && 1 == pm_get_pmic_revision(PmicDeviceIndex))
  {
    return EFI_UNSUPPORTED;
  }
  
  errFlag = pm_scpq_batif_enable_afp((uint32)PmicDeviceIndex);
  
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
      Status = EFI_DEVICE_ERROR;
  }

  return Status;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgSetInputPriority
(
   IN  UINT32                          PmicDeviceIndex,
   IN  EFI_PM_SCHG_INPUT_PRIORITY_TYPE InputPriority
)
{
 return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgEnableChgWdog
(
  IN UINT32  PmicDeviceIndex,
  IN BOOLEAN Enable
)
{
EFI_STATUS                 Status  = EFI_SUCCESS;
  pm_err_flag_type           errFlag = PM_ERR_FLAG__SUCCESS;
  pm_scpq_misc_wdog_cfg_type wd_cfg = {0};
  pm_scpq_misc_wd_time_sel    sbb_cfg = {0};

  //Read HW Default watchdog configuration
  errFlag = pm_scpq_misc_get_config_wdog(PmicDeviceIndex, &wd_cfg);
  Status = (PM_ERR_FLAG__SUCCESS == errFlag)? PM_ERR_FLAG__SUCCESS : EFI_DEVICE_ERROR;
  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
      Status = EFI_DEVICE_ERROR;
      return Status;
  }

  //Enable watchdog and set timeout
  wd_cfg.bite_wdog_int_en = Enable;
  wd_cfg.bark_wdog_int_en = Enable;
  wd_cfg.wdog_timer_en = FALSE; /*Per PMIC system team recommendations, this bit should not be enabled. */
  wd_cfg.wdog_timer_en_on_plugin = Enable;
  wd_cfg.bite_wdog_disable_charging_cfg = Enable;

  errFlag |= pm_scpq_misc_get_wd_time_sel(PmicDeviceIndex, &sbb_cfg);

  
  if(TRUE == Enable)
  {
    sbb_cfg.bark_wdog_timeout = PM_SCPQ_MISC_BARK_WDOG_TMOUT_128S;
    sbb_cfg.bite_wdog_timeout = PM_SCPQ_MISC_BITE_WDOG_TMOUT_1S;
  }

  errFlag |= pm_scpq_misc_set_wd_time_sel(PmicDeviceIndex, sbb_cfg);

  errFlag |= pm_scpq_misc_config_wdog(PmicDeviceIndex, wd_cfg);
  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
      Status = EFI_DEVICE_ERROR;
      PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a Error configuring Watchdog, Status; %d\r\n", __FUNCTION__, errFlag));
      return Status;
  }
  else
  {
    if(Enable)
    {
      PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a Charger Watchdog Enabled\r\n", __FUNCTION__ ));
    }
    else
    {
      PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a Charger Watchdog Disabled\r\n", __FUNCTION__ ));
    }
  }

  return Status;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgSetFccMaxCurrent
(
  IN UINT32 PmicDeviceIndex,
  IN UINT32 MaxCurrentInmA
)
{
//TODO
  if(PM_ERR_FLAG__SUCCESS != pm_scpq_chgr_set_charge_current(PmicDeviceIndex, PM_SCPQ_CHGR_FAST_CHARGE_CURRENT, MaxCurrentInmA))
  {
    return EFI_DEVICE_ERROR;
  }
  // if((MaxCurrentInmA <=  PM_FCC_CONSERVE_CHG) && 
  // (gScpqCfgData.SchgJeitaData.JeitaSoftHotCcCompEnable && 
	// gScpqCfgData.SchgJeitaData.JeitaSoftColdCcCompEnable)) {
		
		// /*Adjust JEITA FCC Compensation Config in conservative charging mode */ 
		// if(PM_ERR_FLAG__SUCCESS != pm_scpq_chgr_set_jeita_ccomp(PmicDeviceIndex,
		// PM_SCHG_CHGR_CONSERV_MODE_JEITA_FCC_COMP_MA,
		// PM_SCHG_CHGR_CONSERV_MODE_JEITA_FCC_COMP_MA)) {
			// return EFI_DEVICE_ERROR;
		// }
	// }
	
	return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgSetFvMaxVoltage
(
  IN UINT32 PmicDeviceIndex,
  IN UINT32 MaxVoltageInMv
)
{

  if(PM_ERR_FLAG__SUCCESS != pm_scpq_chgr_set_float_volt(PmicDeviceIndex, MaxVoltageInMv))
  {
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgEnableOtg
(
  IN  UINT32   PmicDeviceIndex,
  IN  BOOLEAN  Enable
)
{
  EFI_STATUS                     Status = EFI_SUCCESS;
  pm_err_flag_type               errFlag = PM_ERR_FLAG__SUCCESS;

  errFlag = pm_scpq_dcdc_otg_enable(PmicDeviceIndex, Enable);

  Status = (PM_ERR_FLAG__SUCCESS == errFlag) ? EFI_SUCCESS : EFI_DEVICE_ERROR;

  return Status;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgGetOtgStatus
(
   IN  UINT32                       PmicDeviceIndex,
   OUT EFI_PM_SCHG_DCDC_OTG_STATUS_TYPE  *pOtgStatus
)
{

    EFI_STATUS         Status      = EFI_SUCCESS;
    pm_err_flag_type   err_flag    = PM_ERR_FLAG__SUCCESS;
    pm_scpq_dcdc_otg_status_type TempOtgStatus = PM_SCPQ_DCDC_OTG_STATUS_INVALID;

    err_flag = pm_scpq_dcdc_get_otg_status(PmicDeviceIndex, &TempOtgStatus);

    switch (TempOtgStatus)
    {
      case PM_SCPQ_DCDC_OTG_DISABLED: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_DISABLED;
        break;
      case PM_SCPQ_DCDC_OTG_EXECUTING_ENABLE_SEQ: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_EXECUTING_ENABLE_SEQ;
        break;
      case PM_SCPQ_DCDC_OTG_ENABLED: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_ENABLED;
        break;
      case PM_SCPQ_DCDC_OTG_EXECUTING_DISABLE_SEQ: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_EXECUTING_DISABLE_SEQ;
        break;
      case PM_SCPQ_DCDC_OTG_STATUS_INVALID: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_DISABLED;
        break;
      case PM_SCPQ_DCDC_OTG_ERROR: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_ERROR;
        break;
      default: 
        *pOtgStatus = EFI_PM_SCHG_DCDC_OTG_ERROR;
    }

    Status = (PM_ERR_FLAG__SUCCESS == err_flag) ? EFI_SUCCESS : EFI_DEVICE_ERROR;

    return Status;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgUsbSuspend
(
  IN UINT32  PmicDeviceIndex,
  IN BOOLEAN Enable
  )
{

  if(PM_ERR_FLAG__SUCCESS != pm_scpq_usb_set_usbin_suspend(PmicDeviceIndex, PM_SCPQ_USB_USBIN_SUSPEND, Enable))
  {
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgPetChgWdog
(
  IN UINT32 PmicDeviceIndex
)
{
  pm_err_flag_type          errFlag = PM_ERR_FLAG__SUCCESS;
  pm_scpq_chgr_status_type  charger_status;

  errFlag |= pm_scpq_chgr_get_chgr_status(PmicDeviceIndex, &charger_status);
  if((FALSE == charger_status.chg_en_status.disable_charging) && (PM_ERR_FLAG__SUCCESS == errFlag))
  {//Pet wdog only if charging is enabled
    if (PM_ERR_FLAG__SUCCESS != pm_scpq_misc_bark_bite_wdog_pet(PmicDeviceIndex))
    {
      PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a error while petting watchdog : (%d)\r\n", __FUNCTION__, errFlag ));
      return EFI_DEVICE_ERROR;
    }
  }
  else if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    PMIC_DEBUG(( EFI_D_WARN, "PmicDxe:: %a error while getting charger status: (%d)\r\n", __FUNCTION__, errFlag ));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgPrintAiclSts
(
IN  UINT32   PmicDeviceIndex,
OUT BOOLEAN  *IsAICLComplete
)
{
  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgChgrSourceReinserted
(
  IN  UINT32   PmicDeviceIndex,
  OUT BOOLEAN  *pReinserted
  )
{
  EFI_STATUS                           Status  = EFI_SUCCESS;
  pm_err_flag_type                     errFlag = PM_ERR_FLAG__SUCCESS;
  BOOLEAN                              LatchedStatus = FALSE;
  BOOLEAN                              RtStatus = FALSE;

  if(NULL == pReinserted)
  {
    Status = EFI_INVALID_PARAMETER;
  }
  else
  {
    *pReinserted = FALSE;
    /*if latched is low*/
    errFlag = pm_scpq_usb_irq_status(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN, PM_IRQ_STATUS_LATCHED, (boolean *)&LatchedStatus);
    if(LatchedStatus == TRUE)
    {
      /*Read IRQ real time status*/
      errFlag |= pm_scpq_usb_irq_status(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN, PM_IRQ_STATUS_RT, (boolean *)&RtStatus);
      *pReinserted = (RtStatus == TRUE) ? TRUE : FALSE;
      /*clear the interrupt*/
      pm_scpq_usb_irq_clear(PmicDeviceIndex, PM_SCPQ_USB_IRQ_USBIN_PLUGIN);
    }

    Status = (PM_ERR_FLAG__SUCCESS == errFlag) ? PM_ERR_FLAG__SUCCESS : EFI_DEVICE_ERROR;
  }

  return Status;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgRerunAicl
(
  IN  UINT32                          PmicDeviceIndex,
  IN  EFI_PM_SCHG_AICL_RERUN_TIME_CFG RerunTime
  )
{
  return EFI_SUCCESS;
}

EFI_STATUS PmicScpqDumpPeripheral( VOID )
{
  EFI_STATUS Status  = EFI_SUCCESS;
  pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
  UINT8 index = 0;

  errFlag = pm_scpq_chgr_get_scpq_pmic_info((UINT32 *)&gScpqPmicIndex, (UINT32 *)&gScpqSlaveIndex, (UINT32 *)&gChargerCount, MAX_CHARGING_PORT);
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe::%a SCPQ_PERIPHERAL get_scpq_pmic_info Error (%d) \n\r", __FUNCTION__, errFlag));
    return EFI_UNSUPPORTED;
  }
  for (index = 0; index < gChargerCount; index++)
  {
    errFlag = pm_core_utils_dump_peripheral(gScpqSlaveIndex[index], PMIC_SCPQ_PERIPHERAL_START_ADDR, PMIC_SCPQ_PERIPHERAL_NUM);
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
   PMIC_DEBUG((EFI_D_WARN, "PmicDxe::%a SCPQ_PERIPHERAL pm_core_utils_dump_peripheral Error (%d) \r\n",  __FUNCTION__, errFlag));
  }

  /* Dump separately for Misc peripheral */
    errFlag |= pm_core_utils_dump_peripheral(gScpqSlaveIndex[index], PMIC_SCPQ_MISC_PERIPHERAL_START_ADDR, 1);
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe::%a SCPQ_MISC_PERIPHERAL pm_core_utils_dump_peripheral Error (%d) \n\r", __FUNCTION__, errFlag));
  }

  Status = (PM_ERR_FLAG__SUCCESS == errFlag) ? EFI_SUCCESS : EFI_DEVICE_ERROR;
  }


  return Status;
}

EFI_STATUS EFI_PmicSchgEnableJeita(UINT32 PmicDeviceIndex, EFI_PM_SCHG_JEITA_TYPE JeitaType)
{
  return EFI_UNSUPPORTED;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgGetChargingStatus
(
  UINT32 PmicDeviceIndex,
  OUT EFI_PM_SCHG_CHARGING_STATUS *pChargingStatus
)
{
  pm_err_flag_type          errFlag = PM_ERR_FLAG__SUCCESS;
  pm_scpq_chgr_status_type  charger_status;

  if(NULL == pChargingStatus)
  {
    return EFI_INVALID_PARAMETER;
  }

  DALSYS_memset(&charger_status, 0x00, sizeof(charger_status));

  pChargingStatus->bChargingEnabled = FALSE;

  errFlag = pm_scpq_chgr_get_chgr_status(PmicDeviceIndex, &charger_status);
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Error getting charging status = %d \r\n", __FUNCTION__, errFlag));
    return EFI_DEVICE_ERROR;
  }

  pChargingStatus->bChargingEnabled = charger_status.chg_en_status.charging_enable;

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgDCInValid
(
IN  UINT32 PmicDeviceIndex,
OUT BOOLEAN *Valid
)
{
  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgDCInSuspend
(
IN  UINT32 PmicDeviceIndex,
IN  BOOLEAN Suspend
)
{
  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgSetDCInPower
(
IN  UINT32  PmicDeviceIndex,
IN  UINT32  PowerInMicroWalts
)
{
  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgSetUsbIclMode
(
  UINT32                            PmicDeviceIndex,
  IN EFI_PM_SCHG_USB_ICL_MODE_TYPE  IclModeType
)
{
  pm_err_flag_type              errFlag = PM_ERR_FLAG__SUCCESS;
//confirm with systems
  switch(IclModeType)
  {
    case EFI_PM_SCHG_USB_ICL_MODE_SDP_2_0: 
         /**< Select USB 2.0 CFG, Set USB51 Mode to 500 mA, set USBIN_MODE to USB 5/1 or USB 9/1.5 Current Level >*/
         errFlag |= pm_scpq_usb_configure_usb_icl_options(PmicDeviceIndex, PM_SCPQ_USB_ICL_OPTIONS_USBIN_MODE_CHG, FALSE);
         errFlag |= pm_scpq_usb_configure_usb_icl_options(PmicDeviceIndex, PM_SCPQ_USB_ICL_OPTIONS_USB51_MODE, TRUE);
         break;
    case EFI_PM_SCHG_USB_ICL_MODE_SDP_3_0:
         /**< Select USB 3.0 CFG, Set USB51 Mode to 500 mA, set USBIN_MODE to USB 5/1 or USB 9/1.5 Current Level >*/
         errFlag |= pm_scpq_usb_configure_usb_icl_options(PmicDeviceIndex, PM_SCPQ_USB_ICL_OPTIONS_USBIN_MODE_CHG, FALSE);
         errFlag |= pm_scpq_usb_configure_usb_icl_options(PmicDeviceIndex, PM_SCPQ_USB_ICL_OPTIONS_USB51_MODE, TRUE);
         break;
    case EFI_PM_SCHG_USB_ICL_MODE_WALL_CHARGERS: 
         /**< Select USB 2.0 CFG(Default), Set USB51 Mode to 500 mA, set USBIN_MODE to HC Mode Current Level     >*/
         errFlag |= pm_scpq_usb_configure_usb_icl_options(PmicDeviceIndex, PM_SCPQ_USB_ICL_OPTIONS_USBIN_MODE_CHG, TRUE);
         errFlag |= pm_scpq_usb_configure_usb_icl_options(PmicDeviceIndex, PM_SCPQ_USB_ICL_OPTIONS_USB51_MODE, TRUE);
         break;
    default:
         return EFI_INVALID_PARAMETER;
  }

  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Error configuring ICL options, status = %d \r\n", __FUNCTION__, errFlag));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
EFI_PmicSchgGetChgWdogStatus
(
  IN UINT32                     PmicDeviceIndex,
  OUT EFI_PM_SCHG_WDOG_STS_TYPE *pWdogSts
)
{
   pm_err_flag_type              errFlag = PM_ERR_FLAG__SUCCESS;
  pm_scpq_misc_wdog_status      WdogStatus;
  pm_scpq_misc_wdog_cfg_type       WdogCfg;
  BOOLEAN                       WdogBarkBiteSts = FALSE;
  
  if(NULL == pWdogSts)
  {
    return EFI_INVALID_PARAMETER;
  }

  *pWdogSts = EFI_PM_SCHG_WDOG_STS_INVALID;

  errFlag = pm_scpq_misc_irq_status(PmicDeviceIndex, PM_SCPQ_MISC_IRQ_WDOG_BARK, PM_IRQ_STATUS_LATCHED,  (boolean *)&WdogBarkBiteSts);
 
   if(WdogBarkBiteSts)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Charger watchdog bark/bite status: %d \r\n", __FUNCTION__, WdogBarkBiteSts));

    //clear the interrupt
    errFlag |= pm_scpq_misc_irq_clear(PmicDeviceIndex, PM_SCPQ_MISC_IRQ_WDOG_BARK);

    errFlag = pm_scpq_misc_get_misc_wdog_status(PmicDeviceIndex, &WdogStatus);
    if(PM_ERR_FLAG__SUCCESS != errFlag)
    {
      PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Error getting wdog status, status = %d \r\n", __FUNCTION__, errFlag));
      return EFI_DEVICE_ERROR;
    }
    
    errFlag = pm_scpq_misc_get_config_wdog( PmicDeviceIndex, &WdogCfg );
    if(PM_ERR_FLAG__SUCCESS != errFlag)
    {
      PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Error getting wdog snark/bark/bite status, status = %d \r\n", __FUNCTION__, errFlag));
      return EFI_DEVICE_ERROR;
    }
    
    switch(WdogStatus)
    {
      case PM_SCPQ_MISC_BARK:
           *pWdogSts = EFI_PM_SCHG_WDOG_STS_BARK;
           break;
      case PM_SCPQ_MISC_BITE:
           if(WdogCfg.bite_wdog_disable_charging_cfg)
           {
             *pWdogSts = EFI_PM_SCHG_WDOG_STS_BITE_CHARGING_DISABLED;
           }
           else
           {
             *pWdogSts = EFI_PM_SCHG_WDOG_STS_BITE_CHARGING_NOT_DISABLED; 
           }
           break;
      default: 
           *pWdogSts = EFI_PM_SCHG_WDOG_STS_INVALID;
           break;
    }
  } 
 
  return EFI_SUCCESS;
}

EFI_STATUS EFI_PmicSchgEnableHWJeita(UINT32 PmicDeviceIndex, BOOLEAN Enable)
{
  pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
  if(TRUE == Enable)
  {
      /* Set the temperature thresholds for JEITA */
	  errFlag |= pm_scpq_batif_set_jeita_threshold_value(PmicDeviceIndex, PM_SCPQ_BATIF_JEITA_THRESHOLD_HOT, gScpqCfgData.SchgJeitaData.JeitaSoftHotLimit);
	  errFlag |= pm_scpq_batif_set_jeita_threshold_value(PmicDeviceIndex, PM_SCPQ_BATIF_JEITA_THRESHOLD_COLD, gScpqCfgData.SchgJeitaData.JeitaSoftColdLimit);
	  errFlag |= pm_scpq_batif_set_jeita_threshold_value(PmicDeviceIndex, PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_HOT, gScpqCfgData.SchgJeitaData.JeitaHardHotLimit);
	  errFlag |= pm_scpq_batif_set_jeita_threshold_value(PmicDeviceIndex, PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_COLD, gScpqCfgData.SchgJeitaData.JeitaHardColdLimit);
  }
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    PMIC_DEBUG((EFI_D_WARN, "PmicDxe:: %a Error = %d \r\n", __FUNCTION__, errFlag));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

EFI_STATUS EFI_PmicSchgToggleWipowerSDLatch(UINT32 PmicDeviceIndex)
{ 
	return EFI_UNSUPPORTED;
}

EFI_STATUS EFI_PmicSchgSetDcInCurrent(UINT32 PmicDeviceIndex, UINT32 dcInCurrentLimit)
{
  return EFI_SUCCESS;
}

EFI_STATUS EFI_PmicSchgSetChargeCmdBit(UINT32 PmicDeviceIndex, BOOLEAN Enable)
{
  pm_err_flag_type     errFlag = PM_ERR_FLAG__SUCCESS;

  errFlag = pm_scpq_chgr_enable_charging(PmicDeviceIndex, Enable);
  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

/**
EFI_PmicSchgGetPmicInfo ()

@brief
Provides SCPQ charger PMIC Index.
*/
EFI_STATUS
EFIAPI
EFI_PmicSchgGetPmicInfo
(
  OUT EFI_PM_SCHG_PMIC_INFO *SchgPmicInfo
)
{
  pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
  if(!SchgPmicInfo)
  {
    return EFI_INVALID_PARAMETER;
  }

  errFlag = pm_scpq_chgr_get_scpq_pmic_info((UINT32 *)gScpqPmicIndex, (UINT32 *)gScpqSlaveIndex, (UINT32 *)&gChargerCount, MAX_CHARGING_PORT);

  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
    return EFI_DEVICE_ERROR;
  }

  //to support hana, this API will only return the first charging port.
  SchgPmicInfo->PmicIndex = gScpqPmicIndex[0];
  SchgPmicInfo->SlaveIndex = gScpqSlaveIndex[0];

  return (PM_ERR_FLAG__SUCCESS == errFlag) ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}

EFI_STATUS PmicScpqSetHwAfpThresholds(UINT32 PmicDeviceIndex, INT32 HotThreshold, INT32 ColdThreshold)
{
  pm_err_flag_type     errFlag = PM_ERR_FLAG__SUCCESS;

  /* Configure the AFP thresholds */
  errFlag = pm_scpq_batif_set_jeita_threshold_value(PmicDeviceIndex, PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_HOT_AFP, HotThreshold);
  errFlag |= pm_scpq_batif_set_jeita_threshold_value(PmicDeviceIndex, PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_COLD_AFP, ColdThreshold);

  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
	  return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

EFI_STATUS PmicScpqSetDieTempThresholds(UINT32 PmicDeviceIndex, INT32 HotThreshold, INT32 TooHotThreshold)
{
	pm_err_flag_type     errFlag = PM_ERR_FLAG__SUCCESS;

	/* Configure the Die temp thresholds */
	errFlag = pm_scpq_misc_set_die_temp_thresholds(PmicDeviceIndex, HotThreshold, TooHotThreshold);

	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}

	return EFI_SUCCESS;
}


EFI_STATUS PmicScpqSetThermRegSrcCfg(UINT32 PmicDeviceIndex, BOOLEAN SkinEnable, BOOLEAN DieEnable, BOOLEAN ComparatorEnable)
{
  pm_err_flag_type     errFlag = PM_ERR_FLAG__SUCCESS;

  errFlag = pm_scpq_misc_set_thermreg_src_cfg(PmicDeviceIndex, PM_SCPQ_MISC_SKIN_ADC_SRC_EN, SkinEnable);
  errFlag |= pm_scpq_misc_set_thermreg_src_cfg(PmicDeviceIndex, PM_SCPQ_MISC_DIE_ADC_SRC_EN, DieEnable);
  errFlag |= pm_scpq_misc_set_thermreg_src_cfg(PmicDeviceIndex, PM_SCPQ_MISC_DIE_CMP_SRC_EN, ComparatorEnable);

  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgConfigApsd
(
  IN  UINT32                      PmicDeviceIndex
)
{
 return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
EFI_PmicSchgConfigHvdcp
(
  IN UINT32                       PmicDeviceIndex,
  IN EFI_SCHG_HVDCP_CFGDATA_TYPE *pSchgHvdcpDataType
)
{
  return EFI_SUCCESS;
}

EFI_STATUS EFI_PmicSchgGetIclStatus
(
IN UINT32                       PmicDeviceIndex,
OUT EFI_PM_SCHG_ICL_STATUS *pIclStatus
)
{
	pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;

	if (!pIclStatus)
	{
		return EFI_INVALID_PARAMETER;
	}

	errFlag = pm_scpq_dcdc_get_icl_status(PmicDeviceIndex, (pm_scpq_dcdc_icl_status_type*)pIclStatus);
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}

	return EFI_SUCCESS;

}

EFI_STATUS EFI_PmicSchgSetVconn
(
IN UINT32                       PmicDeviceIndex,
IN BOOLEAN                     VconnEn
)
{
 return EFI_SUCCESS;
}

EFI_STATUS EFI_PmicSchgGetPortState
(
IN UINT32                       PmicDeviceIndex,
OUT  EFI_PM_SCHG_TYPEC_PORT_STATUS  *TypeCStatus
)
{
	pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
	pm_chg_typec_status_type typec_status = { 0 };

	if (!TypeCStatus)
	{
		return EFI_INVALID_PARAMETER;
	}

	errFlag = pm_scpq_usb_get_typec_status(PmicDeviceIndex, &typec_status);
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}
	else
	{
		TypeCStatus->cc_out_sts = (EFI_PM_SCHG_TYPEC_CC_OUT_STATUS)typec_status.cc_out_sts;
		TypeCStatus->dfp_curr_adv = (EFI_PM_SCHG_TYPEC_DFP_CURR_ADV)typec_status.dfp_curr_adv;
		TypeCStatus->ufp_conn_type = (EFI_PM_SCHG_TYPEC_UFP_CONNECTOR_TYPE)typec_status.ufp_conn_type;
		TypeCStatus->vbus_sts = typec_status.vbus_sts;
		TypeCStatus->vbus_err_sts = typec_status.vbus_err_sts;
		TypeCStatus->debounce_done_sts = typec_status.debounce_done_sts;
		TypeCStatus->vconn_oc_sts = typec_status.vconn_oc_sts;
		TypeCStatus->ccout_out_hiz_sts = typec_status.ccout_out_hiz_sts;
	}

	return EFI_SUCCESS;
}

EFI_STATUS EFI_PmicSchgGetConnectState
(
IN UINT32                       PmicDeviceIndex,
OUT  EFI_PM_SCHG_TYPEC_CONNECT_MODE_STATUS  *TypeCConnStatus
)
{
	pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
	pm_chg_typec_port_role_type port_role = PM_CHG_TYPEC_ROLE_NONE;

	if (!TypeCConnStatus)
	{
		return EFI_INVALID_PARAMETER;
	}

	errFlag = pm_scpq_usb_typec_get_port_role(PmicDeviceIndex, &port_role);
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}
	else
	{
		*TypeCConnStatus = (EFI_PM_SCHG_TYPEC_CONNECT_MODE_STATUS)port_role;
	}

	return EFI_SUCCESS;

}

EFI_STATUS EFI_PmicSchgGetHwJeitaStatus
(
IN UINT32                       PmicDeviceIndex,
OUT EFI_PM_SCHG_BATT_TEMP_STATUS  *pHwJeitaStatus
)
{
    pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
	pm_scpq_batif_bat_temp_status status = {0};

	if (!pHwJeitaStatus)
	{
		return EFI_INVALID_PARAMETER;
	}

	errFlag = pm_scpq_batif_get_bat_temp_status( PmicDeviceIndex, &status);
	
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}
	else
	{
		pHwJeitaStatus->jeitaHardHot = status.bat_temp_status_too_hot;
		pHwJeitaStatus->jeitaSoftHot = status.bat_temp_status_warm;
		pHwJeitaStatus->jeitaHardCold = status.bat_temp_status_too_cold;
		pHwJeitaStatus->jeitaSoftCold = status.bat_temp_status_cool;
	}

	return EFI_SUCCESS;

}

EFI_STATUS EFI_PmicSchgGetDCIrqStatus
(
IN  UINT32 						PmicDeviceIndex,
IN	EFI_PM_SCHG_DC_IRQ_TYPE		irq,
OUT BOOLEAN*					irq_status
)
{
  return EFI_SUCCESS;
}

EFI_STATUS EFI_EnDebugAccessoryMode
(
IN UINT32                  PmicDeviceIndex,
IN  BOOLEAN                EnDbgAccessSnk,
IN  BOOLEAN                EnFmb
)
{
	pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;

	/* Enable/Disable debug accessory mode and FMB */
	errFlag = pm_scpq_typec_en_dbg_access_snk(PmicDeviceIndex, EnDbgAccessSnk);
	errFlag |= pm_scpq_typec_en_fmb(PmicDeviceIndex, EnFmb);
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}


	return EFI_SUCCESS;

}

EFI_STATUS EFI_GetDAMConnectSts
(
IN  UINT32                       PmicDeviceIndex,
OUT  BOOLEAN                *ConnectSts
)
{
	pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;

	/* Get DAM connect status */
	errFlag = pm_scpq_typec_get_dam_connect_sts(PmicDeviceIndex, ConnectSts);
	
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}

	return EFI_SUCCESS;

}

EFI_STATUS EFI_SetDAMIcl
(
IN  UINT32                     PmicDeviceIndex,
IN  DAM_SEL_ICL                icl_sel
)
{

	pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;

	/* Set the ICL for DAM */
	errFlag = pm_scpq_typec_set_dam_icl(PmicDeviceIndex, (pm_scpq_usb_typec_dam_icl_sel)icl_sel);
	if (PM_ERR_FLAG__SUCCESS != errFlag)
	{
		return EFI_DEVICE_ERROR;
	}

	return EFI_SUCCESS;

}

EFI_STATUS EFI_PmicSchgGetBattMissingStatus
(
IN  UINT32 						PmicDeviceIndex,
IN	EFI_PM_SCHG_BATT_MISSING_STATUS_TYPE		status_type,
OUT BOOLEAN*					status_val
)
{
  EFI_STATUS            Status = EFI_SUCCESS;
//TODO
  return Status;
}

EFI_STATUS EFI_PmicSchgGetActivePort
(
OUT UINT8*					  active_pmic_index
)
{
  EFI_STATUS            Status = EFI_SUCCESS;
  pm_err_flag_type      errFlag = PM_ERR_FLAG__SUCCESS;

  if (NULL == active_pmic_index)
  {
    Status = EFI_INVALID_PARAMETER;
  }
  else
  {
    *active_pmic_index = 0;
    if (gChargerCount == 0)
    {
      //no charger or have not called pm_scpq_chgr_get_scpq_pmic_info
      errFlag = pm_scpq_chgr_get_scpq_pmic_info((UINT32 *)gScpqPmicIndex, (UINT32 *)gScpqSlaveIndex, (UINT32 *)&gChargerCount, MAX_CHARGING_PORT);

      if (PM_ERR_FLAG__SUCCESS != errFlag)
      {
        return EFI_DEVICE_ERROR;
      }
    }
    //starting from pmic_index 1 for the 1st port.
    if(gChargerCount == 1)
    {
        *active_pmic_index = gScpqPmicIndex[0];
    }
    
  }

  return Status;
}
/**
EFI_PmicSchgGetChargerConnectorType ()

@brief
Gets charger connector type
*/
EFI_STATUS
EFIAPI
EFI_PmicSchgGetChargerConnectorType
(
  IN  UINT32 PmicDeviceIndex,
  OUT EFI_PM_SCHG_USB_CONNECTOR_TYPE *ConnectorType
)
{
//TODO
   pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
   pm_scpq_typec_connector_type UsbConnectorType;
  
  if(NULL == ConnectorType)
  {
    return EFI_INVALID_PARAMETER;
  }

  errFlag = pm_scpq_typec_get_usb_connector_type(PmicDeviceIndex, &UsbConnectorType );

  *ConnectorType =(EFI_PM_SCHG_USB_CONNECTOR_TYPE)UsbConnectorType;
  
  if(PM_ERR_FLAG__SUCCESS != errFlag)
  {
    *ConnectorType = EFI_PM_SCHG_USB_CONNECTOR_TYPE_INVALID;
    return EFI_DEVICE_ERROR;
  } 

  return EFI_SUCCESS;
}

EFI_STATUS EFI_SetVphTrackingVoltage
(
  IN UINT32 PmicDeviceIndex
)
{
  pm_err_flag_type errFlag = PM_ERR_FLAG__SUCCESS;
  pm_scpq_chgr_status_type status;

  errFlag = pm_scpq_chgr_get_chgr_status(PmicDeviceIndex, &status);
  if(PM_ERR_FLAG_SUCCESS == errFlag)
  {
    // Check if vbatt is greater than full on threshold vsysmin
    if(TRUE == status.vbat_status.vbatt_gt_full_on)
	{
	  //if 0x1: VBATT >= VSYS_MIN(fast charge threshold) set vph tracking to 50mv/300mV 
	  errFlag |= pm_scpq_chgr_configure_pre_charge_vph_tracking( PmicDeviceIndex, PM_SCPQ_CHGR_VPH_TRACK_SEL_50mv);

	}
  }
  if (PM_ERR_FLAG__SUCCESS != errFlag)
  {
	return EFI_DEVICE_ERROR;
  }
  
  return EFI_SUCCESS;
}


/** If get charger pmic index from target specific config to 
    remove dependency on SCHG Driver init 
    example. NoPMI **/
EFI_STATUS
EFI_PmicSchgGetChargerPmicIndex
(
  OUT UINT8* ChargerPmicIndex
)
{
  if (NULL == ChargerPmicIndex)
  {
    return EFI_INVALID_PARAMETER;
  }
  else
  {
     *ChargerPmicIndex = pm_chg_get_pmic_index();
  }

  return EFI_SUCCESS;
}

/**
PMIC SCPQ UEFI Protocol implementation
*/
EFI_QCOM_PMIC_SCHG_PROTOCOL PmicScpqProtocolImplementation = 
{
    PMIC_SCHG_REVISION,
    EFI_PmicSchgInit,
    EFI_PmicSchgEnableCharger,
    EFI_PmicSchgGetPowerPath, 
    EFI_PmicSchgIsBatteryPresent,
    EFI_PmicSchgGetChargerPortType,
    EFI_PmicSchgConfigOtg,
	EFI_PmicSchgSetOtgILimit,
    EFI_PmicSchgEnableAfpMode,
    EFI_PmicSchgSetInputPriority,
    EFI_PmicSchgSetFccMaxCurrent,
    EFI_PmicSchgSetFvMaxVoltage,
    EFI_PmicSchgEnableOtg,
    EFI_PmicSchgUsbSuspend,
    EFI_PmicSchgEnableJeita,
    EFI_PmicSchgGetOtgStatus,
    EFI_PmicSchgUsbinValid,    
    EFI_PmicSchgSetUsbMaxCurrent,
    EFI_PmicSchgChgrSourceReinserted,
    EFI_PmicSchgRerunAicl,
    //EFI_PmicSchgPrintAiclSts,
    EFI_PmicSchgDumpPeripheral,
    EFI_PmicSchgEnableChgWdog,
    EFI_PmicSchgPetChgWdog,
    EFI_PmicSchgGetChargingStatus,
    EFI_PmicSchgDCInValid,
    EFI_PmicSchgDCInSuspend,
    EFI_PmicSchgSetDCInPower,
    EFI_PmicSchgExit,
    EFI_PmicSchgSetUsbIclMode,
    EFI_PmicSchgGetChgWdogStatus,
    EFI_PmicSchgEnableHWJeita,
    EFI_PmicSchgToggleWipowerSDLatch,
    EFI_PmicSchgSetDcInCurrent,
    EFI_PmicSchgSetChargeCmdBit,
    EFI_PmicSchgGetPmicInfo,
    EFI_PmicSchgConfigApsd,
    EFI_PmicSchgConfigHvdcp,
	EFI_PmicSchgGetIclStatus,
	EFI_PmicSchgSetVconn,
	EFI_PmicSchgGetPortState,
	EFI_PmicSchgGetConnectState,
	EFI_PmicSchgGetHwJeitaStatus,
	EFI_PmicSchgGetDCIrqStatus,
	EFI_EnDebugAccessoryMode,
	EFI_GetDAMConnectSts,
	EFI_SetDAMIcl,

  EFI_PmicSchgGetBattMissingStatus,
  EFI_PmicSchgGetActivePort,
  EFI_PmicSchgGetChargerConnectorType,
  EFI_SetVphTrackingVoltage,
  EFI_PmicSchgGetChargerPmicIndex,
};

