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
  /* Waimea */
  /* Nebula */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_TZ},   /* BUS  */
  {0, 0x08, SPMI_OWNER_APPS,   SPMI_OWNER_TZ},   /* PON  */
  {0, 0x60, SPMI_OWNER_TZ,     SPMI_OWNER_TZ},   /* RTC_RW  */
  {0, 0x70, SPMI_OWNER_TZ,     SPMI_OWNER_TZ},   /* PBS_CORE  */
  {2, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_TZ}, /* BUS */
  {2, 0x08, SPMI_OWNER_APPS,   SPMI_OWNER_TZ}, /* PON */
  {2, 0x70, SPMI_OWNER_TZ,     SPMI_OWNER_TZ}, /* PBS_CORE */ 
  {10, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_TZ},   /* BUS  */
  {0, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* REVID  */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BUS  */
  {0, 0x05, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* INT  */
  {0, 0x06, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SPMI  */
  {0, 0x07, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SPMI_MASTER  */
  {0, 0x08, SPMI_OWNER_APPS,   SPMI_OWNER_AOP},   /* PON  */
  {0, 0x09, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC  */
  {0, 0x0A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VREF_LPDDR3  */
  {0, 0x0B, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VREF_MSM  */
  {0, 0x28, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* COIN  */
  {0, 0x2C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MBG1  */
  {0, 0x36, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* ADC_CORE3_PBS  */
  {0, 0x37, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* ADC_CORE4_CAL  */
  {0, 0x39, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* ADC_CORE6_CMN  */
  {0, 0x3C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VDDGEN  */
  {0, 0x3D, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* VREG_SPMI  */
  {0, 0x50, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* XO  */
  {0, 0x51, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LN_BB_CLK1  */
  {0, 0x52, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LN_BB_CLK2  */
  {0, 0x53, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LN_BB_CLK3  */
  {0, 0x54, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* RF_CLK1  */
  {0, 0x55, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* RF_CLK2  */
  {0, 0x56, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* CLK_NOCONN  */
  {0, 0x59, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* CLK_DIST  */
  {0, 0x5A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SLEEP_CLK1  */
  {0, 0x71, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PBS_CLIENT0  */
  {0, 0x72, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PBS_CLIENT1  */
  {0, 0x73, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS1  */
  {0, 0x74, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS2  */
  {0, 0x75, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS3  */
  {0, 0x76, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PSTM1  */
  {0, 0xB0, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SDAM1  */
  {0, 0xB1, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SDAM2  */
  {0, 0xB2, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SDAM3  */
  {0, 0xB3, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SDAM4  */
  {0, 0xB4, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SDAM5  */
  {0, 0xC1, SPMI_OWNER_APPS,   SPMI_OWNER_APPS},   /* GPIO02 AOSS_SLEEP_INDICATOR */
  {0, 0xC5, SPMI_OWNER_AOP | SPMI_OWNER_APPS,    SPMI_OWNER_AOP | SPMI_OWNER_APPS},   /* GPIO06 SPARE */
  {0, 0xC2, SPMI_OWNER_AOP|SPMI_OWNER_APPS,    SPMI_OWNER_AOP|SPMI_OWNER_APPS},   /* GPIO03 ZB_BOARD_ID*/
  {0, 0xC8, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO09 USB_ID_DET */
  {1, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* REVID1  */
  {1, 0x0F, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BCAL_VIRTUAL_SLAVE  */
  {1, 0x10, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BUCK_CMN_MOD  */
  {1, 0x14, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_CTRL  */
  {1, 0x15, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_PS  */
  {1, 0x16, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_FREQ  */
  {1, 0x17, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S2_CTRL  */
  {1, 0x18, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S2_PS  */
  {1, 0x19, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S2_FREQ  */
  {1, 0x1A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S3_CTRL  */
  {1, 0x1B, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S3_PS  */
  {1, 0x1C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S3_FREQ  */
  {1, 0x1D, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S4_CTRL  */
  {1, 0x1E, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S4_PS  */
  {1, 0x1F, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S4_FREQ  */
  {1, 0x20, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S5_CTRL  */
  {1, 0x21, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S5_PS  */
  {1, 0x22, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S5_FREQ  */
  {1, 0x23, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S6_CTRL  */
  {1, 0x24, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S6_PS  */
  {1, 0x25, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S6_FREQ  */
  {1, 0x26, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S7_CTRL  */
  {1, 0x27, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S7_PS  */
  {1, 0x28, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S7_FREQ  */
  {1, 0x29, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S8_CTRL  */
  {1, 0x2A, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S8_PS  */
  {1, 0x2B, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S8_FREQ  */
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
  {1, 0x56, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO23  */
  {1, 0x57, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* LDO24  */
  {2, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* REVID */
  {2, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* BUS */
  {2, 0x05, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* INT */
  {2, 0x06, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* SPMI */
  {2, 0x08, SPMI_OWNER_APPS,   SPMI_OWNER_AOP}, /* PON */
  {2, 0x09, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* MISC */
  {2, 0x1E, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* BCLBIG_PLM */
  {2, 0x2C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* MBG1 */
  {2, 0x30, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* ADC_FG7_CMN2 */
  {2, 0x36, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* ADC_FG3_PBS */
  {2, 0x37, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* ADC_FG4_CAL */
  {2, 0x39, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* ADC_FG6_CMN */
  {2, 0x3C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* VDDGEN */
  {2, 0x59, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* CLK_DIST */
  {2, 0x66, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* SPMI_MONITOR */
  {2, 0x71, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* PBS_CLIENT0 */
  {2, 0x72, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* PBS_CLIENT1 */
  {2, 0x73, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* MISC_PBS1 */
  {2, 0x74, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* MISC_PBS2 */
  {2, 0x75, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* MISC_PBS3 */
  {3, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP}, /* REVID1 */ 
  {10, 0x01, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* REVID  */
  {10, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* BUS  */
  {10, 0x05, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* INT  */
  {10, 0x06, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* SPMI  */
  {10, 0x08, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* PON  */
  {10, 0x09, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC */
  {10, 0x1C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS1  */
  {10, 0x1D, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* MISC_PBS2  */ 
  {10, 0x51, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* CLK_DIST  */
  {10, 0x5E, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* DIV_CLK  */ 
  {10, 0x9B, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_CTRL  */
  {10, 0x9C, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_PS  */
  {10, 0x9D, SPMI_OWNER_AOP,    SPMI_OWNER_AOP},   /* S1_FREQ  */ 
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_MSS},   /* BUS  */
  {0, 0x32, SPMI_OWNER_MSS,    SPMI_OWNER_MSS},   /* ADC_CORE2_MDM  */
  {0, 0x38, SPMI_OWNER_MSS,    SPMI_OWNER_MSS},   /* ADC_CORE5_BTM2  */
  {0, 0x50, SPMI_OWNER_AOP,    SPMI_OWNER_MSS},   /* XO  */
  {0, 0x53, SPMI_OWNER_AOP,    SPMI_OWNER_MSS},   /* LN_BB_CLK3  */
  {0, 0xC6, SPMI_OWNER_MSS,    SPMI_OWNER_MSS},   /* GPIO07 PA_THERM1 */
  {2, 0x04 , SPMI_OWNER_AOP,   SPMI_OWNER_MSS},     /* BUS */
  {2, 0x32 , SPMI_OWNER_MSS,   SPMI_OWNER_MSS},     /* ADC_FG2_MDM */
  {0, 0x04, SPMI_OWNER_AOP,    SPMI_OWNER_APPS},    /* BUS  */
  {0, 0x08, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* PON  */
  {0, 0x24, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* TEMP_ALARM  */
  {0, 0x31, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* ADC_CORE1_USR  */
  {0, 0x35, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* ADC_CORE5_BTM4  */
  {0, 0x5B, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* DIV_CLK  */
  {0, 0x61, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* RTC_ALARM  */
  {0, 0x62, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* RTC_TIMER  */
  {0, 0xC0, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO01 USB eLDO EN */
  {0, 0xC2, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO03 CAM_THERM */
  {0, 0xC3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO04 EMMC UFS THERM */
  {0, 0xC4, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO05 VOL + KEY */
  {0, 0xC6, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO07 PA_THERM1 */
  {0, 0xC7, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO08 PWM_OUT FOR BACKLIGHT */
  {1, 0xB3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* PWM  */
  {2, 0x04, SPMI_OWNER_AOP,     SPMI_OWNER_APPS}, /* BUS */
  {2, 0x08, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* PON */
  {2, 0x10, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_CHGR */
  {2, 0x11, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_DCDC */
  {2, 0x12, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_BATIF */
  {2, 0x13, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_USB */
  {2, 0x14, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_DC */
  {2, 0x15, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_TYPEC */
  {2, 0x16, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_MISC */
  {2, 0x17, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* USB_PD_PHY */
  {2, 0x18, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_FREQ */
  {2, 0x19, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SCHG_P_OTP_HDR */
  {2, 0x1A, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* BMD */
  {2, 0x1D, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* BCLBIG_COMP */
  {2, 0x24, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* TEMP_ALARM */
  {2, 0x31, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* ADC_FG1_USR */
  {2, 0x35, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* ADC_FG5_BTM_4 */
  {2, 0x48, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* QGAUGE */
  {2, 0x5B, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* DIV_CLK1 */
  {2, 0xB0, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SDAM1 */
  {2, 0xB1, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SDAM2 */
  {2, 0xB2, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SDAM3 */
  {2, 0xB3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* SDAM4 */
  {2, 0xC0, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO01 Backlight circuit control*/
  {2, 0xC1, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO02 Flash strobe*/
  {2, 0xC2, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO03 Keypad home*/
  {2, 0xC3, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO04 Flash enable*/
  {2, 0xC4, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO05 LCD Bias*/
  {2, 0xC5, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO06 SMB stat*/
  {2, 0xC6, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO07 */
  {2, 0xC7, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO08 */
  {2, 0xC8, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO09 Factory mode boot option*/
  {2, 0xC9, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO10 Factory mode boot option*/
  {2, 0xCA, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO11 */
  {2, 0xCB, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* GPIO12 */
  {3, 0x53, SPMI_OWNER_APPS,    SPMI_OWNER_APPS}, /* VIB_LDO */
  {10, 0x04, SPMI_OWNER_AOP,     SPMI_OWNER_APPS},   /* BUS  */
  {10, 0x0A, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* TEMP_ALARM  */
  {10, 0x88, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO01  */
  {10, 0x89, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO02  */
  {10, 0x8A, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO03  */
  {10, 0x8B, SPMI_OWNER_APPS,    SPMI_OWNER_APPS},   /* GPIO04  */
  {14, 0x05,  SPMI_OWNER_AOP, SPMI_OWNER_AOP    }, /* INT */
  {14, 0x06,  SPMI_OWNER_AOP, SPMI_OWNER_AOP    }, /* SPMI */
  {14, 0x08,  SPMI_OWNER_APPS, SPMI_OWNER_APPS    }, /* PON */
};


/* Number of spmi channels config entries. . */
uint32 pm_spmi_channel_cfg_size[] = {sizeof(pm_spmi_channel_cfg) / sizeof(SpmiCfg_ChannelCfg)};

