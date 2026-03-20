/*! \file
*  \n
*  \brief  pm_spmi_config.c
*  \n
*  \n This file contains pmic configuration data specific for SPMI Controller's
*  \n
*/
/* =======================================================================
Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
========================================================================== */

/*-------------------------------------------------------------------------
* Include Files
* ----------------------------------------------------------------------*/

#include "pm_device.h"
#include "SpmiCfg.h"
#include "SpmiBusCfg.h" 

/*-------------------------------------------------------------------------
* Preprocessor Definitions and Constants
* ----------------------------------------------------------------------*/

/*-------------------------------------------------------------------------
* Static Variable Definitions
* ----------------------------------------------------------------------*/

/* PMIC MMU/SMMU configuration table. */

SpmiCfg_ChannelCfg pm_spmi_channel_cfg [] =
{
  /*SID, Periph ID, IRQ Owner, Periph Owner */ 
  /* PM2XX */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_TZ},   /* BUS  */
  {0, 0x08, SPMI_OWNER_APPS,    SPMI_OWNER_TZ},   /* PON  */
  {0, 0x60, SPMI_OWNER_TZ,    SPMI_OWNER_TZ},   /* RTC_RW  */
  {0, 0x70, SPMI_OWNER_TZ,    SPMI_OWNER_TZ},   /* PBS_CORE  */
  {0, 0xB0, SPMI_OWNER_TZ,    SPMI_OWNER_TZ},   /* SDAM1 Shared info TZ */
  {0, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* REVID  */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BUS  */
  {0, 0x05, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* INT  */
  {0, 0x06, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SPMI  */
  {0, 0x08, SPMI_OWNER_APPS,    SPMI_OWNER_AOP},   /* PON  */
  {0, 0x09, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC  */
  {0, 0x0A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VREF_LPDDR3  */
  {0, 0x0B, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VREF_MSM  */
  {0, 0x0C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VREF_TXDAC  */
  {0, 0x28, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* COIN  */
  {0, 0x2C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MBG1  */
  {0, 0x30, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* ADC_QG7_CMN2  */
  {0, 0x36, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* ADC_QG3_PBS  */
  {0, 0x39, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* ADC_QG6_CMN  */
  {0, 0x3C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VDDGEN  */
  {0, 0x50, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* XO  */
  {0, 0x51, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LN_BB_CLK1  */
  {0, 0x52, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LN_BB_CLK2  */
  {0, 0x54, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* RF_CLK1  */
  {0, 0x55, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* RF_CLK2  */
  {0, 0x56, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* RF_CLK3  */
  {0, 0x59, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* CLK_DIST  */
  {0, 0x5A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SLEEP_CLK1  */
  {0, 0x71, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PBS_CLIENT0  */
  {0, 0x72, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PBS_CLIENT1  */
  {0, 0x73, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS1  */
  {0, 0x74, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS2  */
  {0, 0x75, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS3  */
  {0, 0x76, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS4  */
  {0, 0x77, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PBS_TIMERS  */
  {0, 0xB2, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SDAM3 Shared info AOP */
  {0, 0xC0, SPMI_OWNER_APPS,   SPMI_OWNER_APPS},   /* GPIO01 FORCED_USB_BOOT */
  {1, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* REVID1  */
  {1, 0x10, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BUCK_CMN_MOD  */
  {1, 0x14, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_CTRL  */
  {1, 0x16, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_FREQ  */
  {1, 0x17, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S2_CTRL  */
  {1, 0x19, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S2_FREQ  */
  {1, 0x1A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S3_CTRL  */
  {1, 0x1C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S3_FREQ  */
  {1, 0x1D, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S4_CTRL  */
  {1, 0x1F, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S4_FREQ  */
  {1, 0x40, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO01  */
  {1, 0x41, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO02  */
  {1, 0x42, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO03  */
  {1, 0x43, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO04  */
  {1, 0x44, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO05  */
  {1, 0x45, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO06  */
  {1, 0x46, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO07  */
  {1, 0x47, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO08  */
  {1, 0x48, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO09  */
  {1, 0x49, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO10  */
  {1, 0x4A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO11  */
  {1, 0x4B, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO12  */
  {1, 0x4C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO13  */
  {1, 0x4D, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO14  */
  {1, 0x4E, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO15  */
  {1, 0x4F, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO16  */
  {1, 0x50, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO17  */
  {1, 0x51, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO18  */
  {1, 0x52, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO19  */
  {1, 0x53, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO20  */
  {1, 0x54, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO21  */
  {1, 0x55, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO22  */
  {1, 0x99, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BCAL_VIRTUAL_SLAVE  */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_MSS},   /* BUS  */
  {0, 0x32, SPMI_OWNER_MSS,    SPMI_OWNER_MSS},   /* ADC_QG2_MDM  */
  {0, 0x50, SPMI_OWNER_AOP,    SPMI_OWNER_MSS},   /* XO  */
  {0, 0xB3, SPMI_OWNER_MSS,    SPMI_OWNER_MSS},   /* SDAM4 Shared info MSS */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_APPS},   /* BUS  */
  {0, 0x08, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* PON  */
  {0, 0x10, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_CHGR  */
  {0, 0x11, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_DCDC  */
  {0, 0x12, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_BATIF  */
  {0, 0x13, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_USB  */
  {0, 0x15, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_TYPEC  */
  {0, 0x16, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_MISC  */
  {0, 0x1A, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* BMD  */
  {0, 0x24, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* TEMP_ALARM  */
  {0, 0x31, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* ADC_QG1_USR  */
  {0, 0x37, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* ADC_QG4_CAL  */
  {0, 0x48, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* QGAUGE  */
  {0, 0x5B, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* DIV_CLK1  */
  {0, 0x61, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* RTC_ALARM  */
  {0, 0x62, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* RTC_TIMER  */
  {0, 0xA6, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SCHG_L_FLASH  */
  {0, 0xAF, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SDAM_CORE  */
  {0, 0xB1, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SDAM2 Shared info APPS */
  {0, 0xB4, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SDAM5 RG - LED */
  {0, 0xB5, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SDAM6 RPM */
  {0, 0xB6, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* SDAM7 QG */
  {0, 0xC1, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO02 PWM_OUT */
  {0, 0xC2, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO03 SMB_VCHG_SNS_P */
  {0, 0xC3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO04 SMB_VCHG_SNS_M */
  {0, 0xC4, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO05 CHGR_SKIN */
  {0, 0xC5, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO06 USB_CONN_THERM */
  {0, 0xC6, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO07 SMB_EN */
  {0, 0xC7, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO08  */
  {0, 0xC8, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO09 SMB_STATUS */
  {0, 0xC9, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO10 USB_PHY_PS */
  {0, 0xF1, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* CDC_ANA_P0  */
  {0, 0xF2, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* CDC_DIG_P4  */
  {0, 0xF3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* CDC_DIG_P8  */
  {1, 0x56, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* VIB_LDO  */
  {1, 0xBC, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* PWM1  */
  {1, 0xBD, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* PWM2  */
  {1, 0xBE, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* PWM3  */
  {1, 0xD3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* MVFLASH  */
  
  {14, 0x05,  SPMI_OWNER_AOP, SPMI_OWNER_AOP    }, /* INT */
  {14, 0x06,  SPMI_OWNER_AOP, SPMI_OWNER_AOP    }, /* SPMI */
  {14, 0x08,  SPMI_OWNER_APPS, SPMI_OWNER_APPS    }, /* PON */
};


/* Number of spmi channels config entries. . */
uint32 pm_spmi_channel_cfg_size[] = {sizeof(pm_spmi_channel_cfg) / sizeof(SpmiCfg_ChannelCfg)};

