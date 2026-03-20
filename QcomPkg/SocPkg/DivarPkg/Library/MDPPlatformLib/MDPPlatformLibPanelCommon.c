/*=============================================================================

  File: MDPPlatformLibPanelCommon.c

  MDP default platform panel functions

  Copyright (c) 2018-2021 Qualcomm Technologies, Inc.
  All Rights Reserved.
  Confidential and Proprietary - Qualcomm Technologies, Inc.
=============================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/EFIPmicGpio.h>
#include <Protocol/EFIPmicClkBuff.h>
#include <Protocol/EFITlmm.h>
#include <Protocol/EFIPmicLpg.h>
#include <Protocol/EFIPmicGpio.h>
#include <Protocol/EFIPmicVreg.h>
#include <Protocol/EFIPmicIbb.h>
#include <Protocol/EFIPmicLab.h>
#include <Protocol/EFIPmicAb.h>
#include <Protocol/EFIPmicLcdb.h>
#include <Protocol/EFIPmicPwm.h>
#include <Protocol/EFIPmicVersion.h>
#include <api/pmic/pm/pm_version.h>
#include "DDIChipInfo.h"
#include "MDPSystem.h"
#include "MDPPeripherals.h"
#include "MDPPlatformLibPanelCommon.h"
#include "DisplayUtils.h"
#include "pmapp_npa.h"
#include "DDITlmm.h"
#include "HALDSILib.h"
#include "odm_features.h"

#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
#define LCM_BL_EN_GPIO 106
#define TFT_LDO_EN_GPIO 68
#define LCM_AVDD_EN_GPIO 71
//#define LCM_LDO_RESET_GPIO 82
#define LCM_AVDD_EN_NEW_GPIO 31
#endif
#if defined(ODM_PROJECT_SLM927P)
#define LCM_1P8_EN_GPIO 28
#define SNS_2P8_EN_GPIO 65
#endif
#if defined(ODM_PROJECT_HXB_SLM927_LianDi)
#define LCD_PW_EN_GPIO 102
#define LCD_BL_EN_GPIO 41
#define LCD_RES_GPIO 100
#define AP_PW_EN_GPIO 31
#endif
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
#include "../../../../Library/MDPLib/MDPLib_i.h"
#include <Library/xml_attribute.h>
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Guid/EventGroup.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DiskIo.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/EFIUsbDevice.h>
#include <Library/QcomLib.h>
#include "string.h"
extern project_feature_entry *g_project_feature_entry_t ;
extern uint32_t odm_data_is_valid;
uint32_t panel_gpDSIInitSequenceBuffer_rows;
lcm_cmd_data panel_on_instance[MIPI_CMDS_MAX_ROWS];
uint32_t panel_gpDSITermSequenceBuffer_rows;
lcm_cmd_data panel_off_instance[MIPI_CMDS_MAX_ROWS];
#endif

/* General helper functions */
static void       Panel_LCDB_WaitForReady(EFI_QCOM_PMIC_LCDB_PROTOCOL   *PmicLCDBProtocol);
static MDP_Status GetPanelVariantType(MDPPlatformPanelVariantType *pPlatformVariantType);

#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
#else
#include "i2c_api.h"
#include <Protocol/EFII2C.h>
#include "boot_logger.h"
#define PM8008_ENABLE_GPIO 26

void pm_i2c_sid_config(void)
{
        uint32 read_write_count =0;
        i2c_slave_config cfg;
        i2c_status istatus = I2C_SUCCESS;
        EFI_STATUS Status = EFI_SUCCESS;
        VOID *pm8008_i2c_handle = NULL;

        uint8 L1I_enable[] =    {0x40, 0x46, 0x80};
        uint8 L2I_enable[] =    {0x41, 0x46, 0x80};
        uint8 L3I_enable[] =    {0x42, 0x46, 0x80};
        uint8 L4I_enable[] =    {0x43, 0x46, 0x80};

        uint8 L5I_set_2P8_1[] = {0x44, 0x41, 0x0B};
        uint8 L5I_set_2P8_2[] = {0x44, 0x40, 0x28};
        uint8 L5I_set_2P8_3[] = {0x44, 0x45, 0x07};
        uint8 L5I_enable[] =    {0x44, 0x46, 0x80};

        uint8 L6I_set_3P0_1[] = {0x45, 0x41, 0x0A};
        uint8 L6I_set_3P0_2[] = {0x45, 0x40, 0x90};
        uint8 L6I_set_3P0_3[] = {0x45, 0x45, 0x07};
        uint8 L6I_enable[] =    {0x45, 0x46, 0x80};

        uint8 L7I_set_1P8_1[] = {0x46, 0x41, 0x07};
        uint8 L7I_set_1P8_2[] = {0x46, 0x40, 0x08};
        uint8 L7I_set_1P8_3[] = {0x46, 0x45, 0x07};
        uint8 L7I_enable[] =    {0x46, 0x46, 0x80};

        DEBUG ((EFI_D_ERROR, "pm_i2c_sid_config start\n"));
        DEBUG ((EFI_D_WARN, "pm_i2c_sid_config init pm8008, pull up PM8008_ENABLE_GPIO%d\n", PM8008_ENABLE_GPIO));
        EFI_TLMM_PROTOCOL *TLMMProtocol;
        Status =gBS->LocateProtocol( &gEfiTLMMProtocolGuid,NULL,(void**)&TLMMProtocol);
        ASSERT_EFI_ERROR(Status);
        if(TLMMProtocol){
        Status = TLMMProtocol ->ConfigGpio( (UINT32) EFI_GPIO_CFG(PM8008_ENABLE_GPIO, 0, GPIO_OUTPUT,GPIO_NO_PULL,GPIO_16MA), TLMM_GPIO_ENABLE);
        ASSERT_EFI_ERROR(Status);
        if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(PM8008_ENABLE_GPIO, 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_16MA), GPIO_HIGH_VALUE))
                DEBUG((EFI_D_ERROR, "pm_i2c_sid_config pull up gpio PM8008_ENABLE_GPIO Failed!\n"));
        else
                DEBUG((EFI_D_ERROR, "pm_i2c_sid_config pull up gpio PM8008_ENABLE_GPIO successfully!\n"));
        }
        DEBUG ((EFI_D_ERROR, "pm_i2c_sid_config init pm8008, init /dev/i2c%d\n", I2C_INSTANCE_002));
        istatus = i2c_open(I2C_INSTANCE_002, &pm8008_i2c_handle);
        if (I2C_SUCCESS != istatus){
                DEBUG ((EFI_D_ERROR, "Meig:pm_i2c_sid_config i2c_open failed\n"));
        }
        cfg.bus_frequency_khz = I2C_STANDARD_MODE_FREQ_KHZ;
        cfg.slave_address = 0x9;
        cfg.mode = I2C;
        cfg.slave_max_clock_stretch_us = 500;
        cfg.core_configuration1 = 0;
        cfg.core_configuration2 = 0;

        if ((istatus == I2C_SUCCESS) && (pm8008_i2c_handle != NULL))
        {
                DEBUG ((EFI_D_ERROR, "Meig:pm_i2c_sid_config callback i2c_write start\n"));
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L1I_enable,     3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L2I_enable,     3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L3I_enable,     3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L4I_enable,     3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L5I_set_2P8_1,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L5I_set_2P8_2,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L5I_set_2P8_3,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L5I_enable,     3, &read_write_count, 2500);

                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L6I_set_3P0_1,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L6I_set_3P0_2,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L6I_set_3P0_3,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L6I_enable,     3, &read_write_count, 2500);

                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L7I_set_1P8_1,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L7I_set_1P8_2,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L7I_set_1P8_3,  3, &read_write_count, 2500);
                istatus |= i2c_write(pm8008_i2c_handle, &cfg, 0, 0, L7I_enable,     3, &read_write_count, 2500);
                DEBUG ((EFI_D_ERROR, "Meig:pm_i2c_sid_config callback i2c_write stop\n"));
        }

        /* Any error experienced should cause the boot to stop */
        if (istatus != I2C_SUCCESS)
        {
                DEBUG ((EFI_D_ERROR, "Meig:pm_i2c_sid_config i2c_write failed\n"));
        }else{
                DEBUG ((EFI_D_ERROR, "Meig:pm_i2c_sid_config i2c_write succeed\n"));
        }
        DEBUG ((EFI_D_ERROR, "Meig:pm_i2c_sid_config stop\n"));
}
#endif

#if defined(ODM_PROJECT_SLM927)||defined(ODM_PROJECT_SLM927F)
#if defined(ODM_PROJECT_HXB_SLM927_LianDi)
#include "lt8911.h"
#include "i2c_api.h"

static i2c_slave_config cfg;
static void *pI2cHandle = NULL;

/* i2c config */
i2c_status i2c_init(UINT32 SlaveAddr, UINT32 I2cFreq)
{
	i2c_status i2cstatus = I2C_SUCCESS;
	//cfg.bus_frequency_khz = I2cFreq;
	cfg.bus_frequency_khz = I2C_STANDARD_MODE_FREQ_KHZ;
	cfg.slave_address = SlaveAddr;
	cfg.mode = I2C;
	cfg.slave_max_clock_stretch_us = 500;
	cfg.core_configuration1 = 0;
	cfg.core_configuration2 = 0;

	i2cstatus = i2c_open((i2c_instance) (I2C_INSTANCE_003), &pI2cHandle);
	if (I2C_SUCCESS != i2cstatus)
	{
	   DEBUG((EFI_D_ERROR, "Failed to initialize I2C %d\n", i2cstatus));
	}

	return i2cstatus;
}

unsigned int i2c_read_reg(unsigned int addr)
{
	uint32 bRead = 0;
	//unsigned int getdata = 0;
	i2c_status i2cstatus = I2C_SUCCESS;
	unsigned char rdbuf;

	if (NULL == pI2cHandle)
	{
		return I2C_ERROR_INVALID_PARAMETER;
	}
	//gBS->Stall(600000);
	i2cstatus = i2c_read(pI2cHandle, &cfg, addr, 1, &rdbuf, 1, &bRead, 2500);
	if(I2C_SUCCESS != i2cstatus)
	{
		DEBUG((EFI_D_ERROR, "Read addr:0x%X error", addr));
	}

	//gBS->Stall(600);
	//getdata=rdbuf[0] & 0x00ff;
	//getdata<<= 8;
	//getdata |=rdbuf[1];
	//DEBUG((EFI_D_ERROR, "rdbuf: 0x%x = %x\n", addr, rdbuf));

	return (unsigned int)rdbuf;
}

unsigned int i2c_write_reg(unsigned char addr, unsigned int reg_data)
{
	uint32 bWrote = 0;
	i2c_status i2cstatus = I2C_SUCCESS;
	unsigned char wdbuf = (unsigned char)reg_data;
	//wdbuf[1] = (unsigned char)(reg_data & 0x00ff);
	//wdbuf[0] = (unsigned char)((reg_data & 0xff00)>>8);

	i2cstatus = i2c_write(pI2cHandle, &cfg, addr, 1, &wdbuf, 1, &bWrote, 2500);
	if(I2C_SUCCESS != i2cstatus)
	{
	  DEBUG((EFI_D_ERROR, "Write addr:0x%X data:0x%X error", addr, reg_data));
	}
	/* else
	pm_log_message("Write addr:0x%X data:0x%X success", addr, reg_data); */

  return bWrote;
}

unsigned int LT8911EXB_IIC_Write_byte(unsigned char addr, unsigned char reg_data)
{
	return i2c_write_reg(addr, reg_data);
}

unsigned int LT8911EXB_IIC_Read_byte(unsigned char addr)
{
	return i2c_read_reg(addr);
}

i2c_status i2c_deinit(void)
{
	return i2c_close(pI2cHandle);
}
#define PANEL_RESOLUTION_1920x1080p60_4LANE_24B
#define DP_I2C_ADDR 	0x5c
#define MIPI_I2C_ADDR 	0x6c
///////////////////////////////////////////////////////////////
#define MIPI_4_LANE 	(3)
#define MIPI_3_LANE 	(2)
#define MIPI_2_LANE 	(1)
#define MIPI_1_LANE		(0)
// MIPI Packed Pixel Stream
#define RGB_24b         (0x3E)
#define RGB_30b         (0x0D)
#define RGB_36b         (0x1D)
#define RGB_18b_P       (0x1E)
#define RGB_18b_L       (0x2E)
#define YCbCr_16b       (0x2C)
#define YCbCr_20b       (0x0C)
#define YCbCr_24b       (0x1C)
// DPTX reg62[3:0]
#define B_DPTXIN_6Bpp   (0)
#define B_DPTXIN_8Bpp   (1)
#define B_DPTXIN_10Bpp  (2)
#define B_DPTXIN_12Bpp  (3)
#define B_AutoBR		(0x00)
#define B_LBR    		(0x01)
#define B_HBR    		(0x80)
#define DP_4_LANE 		(3)
#define DP_2_LANE 		(1)
#define DP_1_LANE 		(0)
#define B_SSC_ENABLE   	(1)
#define B_SSC_DISABLE   (0)
#define H_Neg			(0)
#define H_Pos			(1)
#define V_Neg			(0)
#define V_Pos			(1)
#define En_UFO			(1)
#define H_ReSync		(0x01)
#define V_ReSync		(0x02)
#define F_ReSync		(0x10)
#define DPTX_SSC_SETTING	(B_SSC_ENABLE)//(B_SSC_DISABLE)
#define MP_MCLK_INV			(1)
#define MP_CONTINUOUS_CLK	(1)
#define MP_LANE_DESKEW		(1)
#define MP_LANE_SWAP		(0)
#define MP_PN_SWAP			(0)

#define DP_PN_SWAP			(0)
#define DP_AUX_PN_SWAP		(0)
#define DP_LANE_SWAP		(0)
#define DP_BPP				(B_DPTXIN_8Bpp)

#define LVDS_LANE_SWAP		(0)
#define LVDS_PN_SWAP		(0)
#define LVDS_DC_BALANCE		(0)

#define LVDS_6BIT			(0) // '0' for 8 bit, '1' for 6 bit
#define VESA_MAP		    (1) // '0' for JEIDA , '1' for VESA MAP

#define INT_MASK			(3)
#define MIPI_RECOVER		(1)

#define MIPI_EVENT_MODE		(1)
#define	MIPI_HSYNC_W		(8)
#define MIPI_VSYNC_W		(2)

#define MIPI_FFRdStg		(0x10)
#define REG_C2				(0x47)
#define AUTO_OUTPUT			(0)
#define TIMER_CNT			(0x0A)
#define IT6151_DEBUG		(0)
#define MIPI_LANE_COUNT   MIPI_4_LANE
#define EN_UFO            0
#define MIPI_PACKED_FMT   RGB_24b
///////////////////////////////////////////////////////////////////////
// Global Setting
///////////////////////////////////////////////////////////////////////
struct PanelInfoStr{
	unsigned char	ucVic;
	unsigned short	usPWidth;
	unsigned char	ucDpLanes;
	unsigned char	ucDpBR;
	unsigned char	ucMpLanes;
	unsigned char	ucMpHPol;
	unsigned char	ucMpVPol;
	unsigned char	ucUFO;
	unsigned char	ucMpFmt;
	unsigned char	ucDpReSync;
	unsigned char	ucMpReSync;
	unsigned char	ucMpClkDiv;
	unsigned char	ucHighPclk;
	unsigned char	ucIntMask;
	unsigned char	ucHSSetNum;
};


#if defined PANEL_RESOLUTION_1920x1080p60_4LANE_24B
	struct PanelInfoStr sPInfo = { 16, 1920, DP_2_LANE, B_HBR, MIPI_4_LANE, H_Pos, V_Pos, 0, RGB_24b, H_ReSync, F_ReSync, 2, 1, 0, 2};
#endif

void IT6151_DPTX_init(void)
{
	DEBUG ((EFI_D_ERROR, "MJX:IT6151_DPTX_init start\n"));
	i2c_write_reg(0x05,0x29);
	i2c_write_reg(0x05,0x00);
	i2c_write_reg(0x09,INT_MASK);// Enable HPD_IRQ,HPD_CHG,VIDSTABLE
	i2c_write_reg(0x0A,0x00);
	i2c_write_reg(0x0B,0x00);
	i2c_write_reg(0xC5,0xC1);
	i2c_write_reg(0xB5,0x00);
	i2c_write_reg(0xB7,0x80);
	i2c_write_reg(0xC4,0xF0);
	i2c_write_reg(0x06,0xFF);// Clear all interrupt
	i2c_write_reg(0x07,0xFF);// Clear all interrupt
	i2c_write_reg(0x08,0xFF);// Clear all interrupt
	i2c_write_reg(0x05,0x00);
	i2c_write_reg(0x0c,0x08);
	i2c_write_reg(0x21,0x05);
	i2c_write_reg(0x3a,0x04);
	i2c_write_reg(0x5f,0x06);
	i2c_write_reg(0xc9,0xf5);
	i2c_write_reg(0xca,0x4c);
	i2c_write_reg(0xcb,0x37);
	i2c_write_reg(0xce,(sPInfo.ucDpBR & 0x80));
	i2c_write_reg(0xd3,0x03);
	i2c_write_reg(0xd4,0x60);
	i2c_write_reg(0xe8,0x11);
	i2c_write_reg(0xec,sPInfo.ucVic);
	i2c_write_reg(0x62,DP_BPP);

	i2c_write_reg(0x23,0x42);
	i2c_write_reg(0x24,0x07);
	i2c_write_reg(0x25,0x01);
	i2c_write_reg(0x26,0x00);
	i2c_write_reg(0x27,0x10);
	i2c_write_reg(0x2B,0x05);
	i2c_write_reg(0x23,0x40);
	i2c_write_reg(0x22,(DP_AUX_PN_SWAP<<3)|(DP_PN_SWAP<<2)|0x03);
	i2c_write_reg(0x16,(DPTX_SSC_SETTING<<4)|(DP_LANE_SWAP<<3)|(sPInfo.ucDpLanes<<1)|(sPInfo.ucDpBR & 0x01));
	i2c_write_reg(0x0f,0x01);
	i2c_write_reg(0x76,0xa7);
	i2c_write_reg(0x77,0xaf);
	i2c_write_reg(0x7e,0x8f);
	i2c_write_reg(0x7f,0x07);
	i2c_write_reg(0x80,0xef);
	i2c_write_reg(0x81,0x5f);
	i2c_write_reg(0x82,0xef);
	i2c_write_reg(0x83,0x07);
	i2c_write_reg(0x88,0x38);
	i2c_write_reg(0x89,0x1f);
	i2c_write_reg(0x8a,0x48);
	i2c_write_reg(0x0f,0x00);
	i2c_write_reg(0x5c,0xf3);
	i2c_write_reg(0x17,0x04);
	i2c_write_reg(0x17,0x01);
	//Delay_ms( 5 );

	i2c_write_reg(0xD3,0x03);
	i2c_write_reg(0x22,0xC3);
}

void IT6151_MIPI_Init(void)
{
	DEBUG ((EFI_D_ERROR, "MJX:IT6151_MIPI_Init start\n"));
//	i2c_write_reg(0x05,0x33);
	i2c_write_reg(0x05,0x40);
	i2c_write_reg(0x0c,(MP_LANE_SWAP<<7)|(MP_PN_SWAP<<6)|(sPInfo.ucMpLanes<<4));
	i2c_write_reg(0x11,MP_MCLK_INV | 0x10);
	i2c_write_reg(0x19,(MP_CONTINUOUS_CLK<<1) | MP_LANE_DESKEW);
	i2c_write_reg(0x4B,(sPInfo.ucMpReSync & 0x18));
	i2c_write_reg(0x4C, MIPI_FFRdStg & 0xFF);
	i2c_write_reg(0x4D, (MIPI_FFRdStg >> 8) & 0x01);
	i2c_write_reg(0x4E,((sPInfo.ucMpReSync & 0x03)<<2)|(sPInfo.ucMpVPol<<1)|(sPInfo.ucMpHPol));
	i2c_write_reg(0x4F,0x01);
	i2c_write_reg(0x72,0x01);
	i2c_write_reg(0x73,0x03);
	i2c_write_reg(0x80,sPInfo.ucMpClkDiv);
	i2c_write_reg(0xC0,(sPInfo.ucHighPclk<< 4) | 0x07);//0x1F);//0x13);
#if (AUTO_OUTPUT == 1)
	i2c_write_reg(0xC1,0x01);
#else
	i2c_write_reg(0xC1,0x71);
#endif
	i2c_write_reg(0xC2,REG_C2);//0x25); //0x47
	i2c_write_reg(0xC3,0x67);//0x37);//0x67);
	i2c_write_reg(0xC4,0x03);//0x03);//0x04);
	i2c_write_reg(0xCB,(LVDS_PN_SWAP<<5)|(LVDS_LANE_SWAP<<4)|(LVDS_6BIT<<2)|(LVDS_DC_BALANCE<<1)| VESA_MAP);
#if (MIPI_EVENT_MODE == 1)
	i2c_write_reg(0x33,0x80 | MIPI_HSYNC_W >> 8);
	i2c_write_reg(0x32,MIPI_HSYNC_W);
	i2c_write_reg(0x3D,0x80 | MIPI_VSYNC_W >> 8);
	i2c_write_reg(0x3C,MIPI_VSYNC_W);
#endif
	i2c_write_reg(0x06,0xFF);
 	i2c_write_reg(0x07,0xFF);
	i2c_write_reg(0x09,sPInfo.ucIntMask);
 	i2c_write_reg(0x0A,0xC0);
	i2c_write_reg( 0x92, 0x14);
	i2c_write_reg( 0x90, 0x01);
	i2c_write_reg( 0x07, 0xFF);
	i2c_write_reg( 0x08, 0xFF);
	i2c_write_reg( 0x0A, 0x3F);
	i2c_write_reg( 0x0B, 0x7F);
	i2c_write_reg(0x05,0x32);
	i2c_write_reg(0x05,0x30);
	//Delay_ms( 5 );
	i2c_write_reg(0x05,0x00);
}

void it6151_init(void)
{
	//unsigned char Reg[4];

	DEBUG ((EFI_D_ERROR, "it6151_init start\n"));
	i2c_init(0x5c, 100);
	//i2c_write_reg(0x00,0xa0);
	//i2c_write_reg(0x01,0xa0);
	//i2c_write_reg(0x02,0xa0);
	//i2c_write_reg(0x03,0xa0);
	//i2c_write_reg(0x04,0xa0);

	//DEBUG((EFI_D_ERROR,"MJX: DevID = %02X %02X %02X %02X %02X\n", &Reg[0], &Reg[1], &Reg[2], &Reg[3], &Reg[4]));
	i2c_write_reg(0x05,0x04);// DP SW Reset
	i2c_write_reg(0xfd,(MIPI_I2C_ADDR<<1)|1);

	i2c_init(0x6c, 100);    // switch mipi addr
	i2c_write_reg(0x05,0x00);
	i2c_write_reg(0x0c,(MP_LANE_SWAP<<7)|(MP_PN_SWAP<<6)|(MIPI_LANE_COUNT<<4)|EN_UFO);
	i2c_write_reg(0x11,MP_MCLK_INV);
	i2c_write_reg(0x19,(MP_CONTINUOUS_CLK<<1) | MP_LANE_DESKEW);
	i2c_write_reg(0x27, MIPI_PACKED_FMT);
	i2c_write_reg(0x28,((sPInfo.usPWidth/4-1)>>2)&0xC0);
	i2c_write_reg(0x29,(sPInfo.usPWidth/4-1)&0xFF);
	i2c_write_reg(0x2e,0x34);
	i2c_write_reg(0x2f,0x01);
	i2c_write_reg(0x4e,((sPInfo.ucDpReSync & 0x03)<<2)|(sPInfo.ucMpVPol<<1)|(sPInfo.ucMpHPol));
	i2c_write_reg(0x80,(sPInfo.ucUFO<<5)|sPInfo.ucMpClkDiv);
//	i2c_write_reg(0x84, 0xCF);//0x8f);
	i2c_write_reg(0x09,MIPI_RECOVER);
	i2c_write_reg(0x92,TIMER_CNT);
#if (MIPI_EVENT_MODE == 1)
	i2c_write_reg(0x33,0x80 | MIPI_HSYNC_W >> 8);
	i2c_write_reg(0x32,MIPI_HSYNC_W & 0xFF);
	i2c_write_reg(0x3D,0x80 | MIPI_VSYNC_W >> 8);
	i2c_write_reg(0x3C,MIPI_VSYNC_W & 0xFF);
#endif
	i2c_write_reg(0x18, 0x30 | sPInfo.ucHSSetNum);

	i2c_init(0x5c, 100);
	IT6151_DPTX_init();
	i2c_init(0x6c, 100);
	IT6151_MIPI_Init();
	DEBUG ((EFI_D_ERROR, "it6151_init end\n"));

}
#endif
#endif


/**********************************************************************************************
*
* FUNCTION: Panel_Default_PowerUp()
*
* DESCRIPTION:
*   Panel power up sequence for default platform, such as CDP/MTP/QRD.
*
***********************************************************************************************/
MDP_Status Panel_Default_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                   Status           = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL           *TLMMProtocol     = NULL;
  EFI_QCOM_PMIC_GPIO_PROTOCOL *PmicGpioProtocol = NULL;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_PowerUp enter\n"));
  #endif
  if (MDP_STATUS_OK != (Status =  PlatformClientInit(eDisplayId, pPowerParams)))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Failed to initialize handle for Primary display NPA node.\n"));
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
#if defined(ODM_PROJECT_SLM927)||defined(ODM_PROJECT_SLM927F)
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
#elif defined(ODM_PROJECT_HXB_SLM927_LianDi)
    unsigned char reg;
    DEBUG((EFI_D_ERROR, "display>>> pull down gpio41 for liandi backlight start\n"));
  if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCD_BL_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
	{
	  DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure 41 GPIO as output \n"));
	  Status = MDP_STATUS_FAILED;
	}
	if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCD_BL_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_DOWN, GPIO_16MA), GPIO_LOW_VALUE))
	{
	  DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive 41 GPIO \n"));
	  Status = MDP_STATUS_FAILED;
	}

	DEBUG((EFI_D_ERROR, "display>>> pull up gpio102 gpio31 for power en start\n"));
  if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCD_PW_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
  {
    DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure 102 GPIO as output \n"));
    Status = MDP_STATUS_FAILED;
  }
  if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCD_PW_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
  {
    DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive 102 GPIO \n"));
    Status = MDP_STATUS_FAILED;
  }

  if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(AP_PW_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
	{
	  DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure 31 GPIO as output \n"));
	  Status = MDP_STATUS_FAILED;
	}
	if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(AP_PW_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
	{
	  DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive 31 GPIO \n"));
	  Status = MDP_STATUS_FAILED;
	}
  DEBUG((EFI_D_ERROR, " lt8911 reset control start\n"));
	if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCD_RES_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_2MA), TLMM_GPIO_ENABLE))
	{
		DEBUG((EFI_D_ERROR, "DisplayDxe: Configure GPIO %d for gpio100 Failed!\n", 100));
	}
	MDP_OSAL_DELAYMS(100);
	if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCD_RES_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_DOWN, GPIO_2MA), GPIO_LOW_VALUE))
	{
		DEBUG((EFI_D_ERROR, "DisplayDxe: gpio100 line HIGH failed!\n"));
	}
	DEBUG((EFI_D_ERROR, " lt8911 reset gpio down \n"));
	MDP_OSAL_DELAYMS(100);
  
  if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCD_RES_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_2MA), GPIO_HIGH_VALUE))
	{
	      DEBUG((EFI_D_ERROR, "DisplayDxe: gpio100 line HIGH failed!\n"));
	}
	DEBUG((EFI_D_ERROR, " lt8911 reset gpio up \n"));

  i2c_init(0x5c,100);
	MDP_OSAL_DELAYMS(100);
	reg = i2c_read_reg(0x22);
	DEBUG((EFI_D_ERROR, " reg= 0x%x \n",reg));
	if(reg == 0xc3)
	{
		it6151_init();
	}else{
		MDP_OSAL_DELAYMS(100);
		i2c_init(0x29, 100);
		MDP_OSAL_DELAYMS(100);
		lt8911_init();
		MDP_OSAL_DELAYMS(50);
	}
#endif
#endif
#if defined(ODM_PROJECT_SLM927P)
  EFI_STATUS                   eLocalStatus         = EFI_SUCCESS;

  if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCM_1P8_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output\n", LCM_1P8_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCM_1P8_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO%d\n", LCM_1P8_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }

  if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(SNS_2P8_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output\n", SNS_2P8_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(SNS_2P8_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO%d\n", SNS_2P8_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }

    eLocalStatus = PmicGpioProtocol->ConfigDigitalOutput(PMIC_A,
                                                    EFI_PM_GPIO_2,
                                                    EFI_PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
                                                    EFI_PM_GPIO_VIN0,
                                                    EFI_PM_GPIO_SOURCE_SPECIAL_FUNCTION1,
                                                    EFI_PM_GPIO_OUT_BUFFER_HIGH, 1
                                                    );
    if (EFI_SUCCESS != eLocalStatus)
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: LCM 2P8 enable pm6225_gpio2 config fialed - %d!\n", eLocalStatus));
      Status = MDP_STATUS_FAILED;
    }
#endif
    /*
    * Voting for Display NPA node to be ON
    */
    
	/*
     * Voting for Display NPA node to be ON
     */
//    npa_issue_required_request(pPowerParams->sNPAClient[eDisplayId], PMIC_NPA_MODE_ID_GENERIC_ACTIVE);
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
    #if defined(LCM_LDO_RESET_GPIO)
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCM_LDO_RESET_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output\n", LCM_LDO_RESET_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCM_LDO_RESET_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO%d\n", LCM_LDO_RESET_GPIO));
      Status = MDP_STATUS_FAILED;
    }else{
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: succeed to drive GPIO%d\n", LCM_LDO_RESET_GPIO));
    }
    #endif
        MDP_OSAL_DELAYMS(10);
#if defined(LCM_AVDD_EN_NEW_GPIO)
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCM_AVDD_EN_NEW_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output \n", LCM_AVDD_EN_NEW_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCM_AVDD_EN_NEW_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO\n", LCM_AVDD_EN_NEW_GPIO));
      Status = MDP_STATUS_FAILED;
    }else{
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: succeed to drive GPIO%d\n", LCM_AVDD_EN_NEW_GPIO));
    }
    #endif
    #if defined(TFT_LDO_EN_GPIO)
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(TFT_LDO_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output\n", TFT_LDO_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(TFT_LDO_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO%d\n", TFT_LDO_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }else{
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: succeed to drive GPIO%d\n", TFT_LDO_EN_GPIO));
    }
    #endif
    #if defined(LCM_BL_EN_GPIO)
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCM_BL_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output\n", LCM_BL_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCM_BL_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO%d\n", LCM_BL_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }else{
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: succeed to drive GPIO%d\n", LCM_BL_EN_GPIO));
    }
    #endif
    #if defined(LCM_AVDD_EN_GPIO)
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(LCM_AVDD_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to configure GPIO%d as output \n", LCM_AVDD_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }
    if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(LCM_AVDD_EN_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: failed to drive GPIO\n", LCM_AVDD_EN_GPIO));
      Status = MDP_STATUS_FAILED;
    }else{
      DEBUG((EFI_D_ERROR, "display>>>Panel_Default_PowerUp pull: succeed to drive GPIO%d\n", LCM_AVDD_EN_GPIO));
    }
    #endif
    
#endif
    MDP_OSAL_DELAYMS(10);   /* delay 10ms to allow power grid to settle */

    /* Display TE pin 
	 * For MDSS 6.3.0 the special function's 1 and 2 are reserved for output, function 3 is used for TE input to the controller.
	 */
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio(EFI_GPIO_CFG(DEFAULT_DISP_TE_GPIO, 3, GPIO_INPUT, GPIO_NO_PULL, GPIO_2MA), TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Configure GPIO %d for TE line failed %d\n", DEFAULT_DISP_TE_GPIO));
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_PowerUp exit\n"));
  #endif
  return Status;
}

/**********************************************************************************************
*
* FUNCTION: Panel_TD4330_FHD_PowerUp()
*
* DESCRIPTION:
*   Panel power up sequence for default platform, such as CDP/MTP/QRD.
*
***********************************************************************************************/
MDP_Status Panel_TD4330_FHD_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                   Status           = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL           *TLMMProtocol     = NULL;
  EFI_QCOM_PMIC_GPIO_PROTOCOL *PmicGpioProtocol = NULL;

  if (MDP_STATUS_OK != (Status =  PlatformClientInit(eDisplayId, pPowerParams)))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Failed to initialize handle for Primary display NPA node.\n"));
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
   /*
    * Voting for Display NPA node to be ON
    */
    
	/*
     * Voting for Display NPA node to be ON
     */
    npa_issue_required_request(pPowerParams->sNPAClient[eDisplayId], PMIC_NPA_MODE_ID_GENERIC_ACTIVE);

    MDP_OSAL_DELAYMS(10);   /* delay 10ms to allow power grid to settle */

    /* Display TE pin 
	 * For MDSS 6.3.0 the special function's 1 and 2 are reserved for output, function 3 is used for TE input to the controller.
	 */
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio(EFI_GPIO_CFG(DEFAULT_DISP_TE_GPIO, 3, GPIO_INPUT, GPIO_NO_PULL, GPIO_2MA), TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Configure GPIO %d for TE line failed %d\n", DEFAULT_DISP_TE_GPIO));
    }
	
	//Integrated controller for Touch & display needs gpio to be pulled up in TD4330 panel for reset
	/* if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(DEFAULT_TOUCH_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_8MA), TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Configure DEFAULT_TOUCH_GPIO failed!\n"));
    } 
	
	if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(DEFAULT_TOUCH_GPIO, 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_16MA), GPIO_HIGH_VALUE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: DEFAULT_TOUCH_GPIO gpioout failed!\n"));
    } */
  }

  return Status;
}

/**********************************************************************************************
*
* FUNCTION: Panel_Default_PowerDown()
*
* DESCRIPTION:
*   Panel power down sequence for default platform, such as CDP/MTP/QRD.
*
***********************************************************************************************/
MDP_Status Panel_Default_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                   Status           = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL           *TLMMProtocol     = NULL;
  EFI_QCOM_PMIC_GPIO_PROTOCOL *PmicGpioProtocol = NULL;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_PowerDown enter\n"));
  #endif
  if (NULL == pPowerParams->sNPAClient[eDisplayId])
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: NULL Handle for Primary display NPA node.\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
    /* 
     * GPIOs & VRegs
     */
    /* Display RESET_N pin */
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(pPowerParams->uResetGpio, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), TLMM_GPIO_DISABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Failed to disable GPIO %d for Reset_N line\n", pPowerParams->uResetGpio));
    }

    /* Display TE pin */
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio(EFI_GPIO_CFG(DEFAULT_DISP_TE_GPIO, 3, GPIO_INPUT, GPIO_PULL_DOWN, GPIO_2MA), TLMM_GPIO_DISABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Failed to disable GPIO %d for TE pin\n", DEFAULT_DISP_TE_GPIO));
    }

    /*
    * Voltage Regulators
    */
    npa_complete_request(pPowerParams->sNPAClient[eDisplayId]);           // Complete the request to power rails
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_PowerDown exit\n"));
  #endif
  return Status;
}

/**********************************************************************************************
*
* FUNCTION: Panel_TD4330_FHD_PowerDown()
*
* DESCRIPTION:
*   Panel power down sequence for default platform, such as CDP/MTP/QRD.
*
***********************************************************************************************/
MDP_Status Panel_TD4330_FHD_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                   Status           = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL           *TLMMProtocol     = NULL;
  EFI_QCOM_PMIC_GPIO_PROTOCOL *PmicGpioProtocol = NULL;

  if (NULL == pPowerParams->sNPAClient[eDisplayId])
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: NULL Handle for Primary display NPA node.\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
    /* 
     * GPIOs & VRegs
     */
    /* Display RESET_N pin */
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(pPowerParams->uResetGpio, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), TLMM_GPIO_DISABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Failed to disable GPIO %d for Reset_N line\n", pPowerParams->uResetGpio));
    }

    /* if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(DEFAULT_TOUCH_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_8MA), TLMM_GPIO_DISABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Configure DEFAULT_TOUCH_GPIO failed!\n"));
    }  */
	
    /* Display TE pin */
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio(EFI_GPIO_CFG(DEFAULT_DISP_TE_GPIO, 3, GPIO_INPUT, GPIO_PULL_DOWN, GPIO_2MA), TLMM_GPIO_DISABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Failed to disable GPIO %d for TE pin\n", DEFAULT_DISP_TE_GPIO));
    }

    /*
    * Voltage Regulators
    */
    npa_complete_request(pPowerParams->sNPAClient[eDisplayId]);           // Complete the request to power rails
  }

  return Status;
}

/**********************************************************************************************
*
* FUNCTION: Panel_ResetStateExec()
*
* DESCRIPTION:
*   Toggle reset gpio base on states transition.
*
***********************************************************************************************/
static void Panel_ResetStateExec(EFI_TLMM_PROTOCOL *tlmm, MDPPlatformPanelResetInfo *pResetInfo, uint32 state0, uint32 state1, uint32 state2)
{
    if (EFI_SUCCESS != tlmm->GpioOut((UINT32)EFI_GPIO_CFG(pResetInfo->uResetGpio, 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_8MA), state0))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Reset_N line FAILED at state-0!\n"));
    }

    MDP_OSAL_DELAYUS(pResetInfo->uPreResetTimeUs);

    if (EFI_SUCCESS != tlmm->GpioOut((UINT32)EFI_GPIO_CFG(pResetInfo->uResetGpio, 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_8MA), state1))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Reset_N line FAILED at state-1!\n"));
    }

    MDP_OSAL_DELAYUS(pResetInfo->uResetAssertTimeUs);

    if (EFI_SUCCESS != tlmm->GpioOut((UINT32)EFI_GPIO_CFG(pResetInfo->uResetGpio, 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_16MA), state2))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Reset_N line FAILED at state-2!\n"));
    }
}


/**********************************************************************************************
*
* FUNCTION: Panel_Default_Reset()
*
* DESCRIPTION:
*   Panel reset sequence for default platform, such as CDP/MTP/QRD.
*
***********************************************************************************************/
MDP_Status Panel_Default_Reset(MDPPlatformPanelResetInfo *pResetInfo)
{
  MDP_Status                    Status           = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL            *TLMMProtocol     = NULL;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Reset enter\n"));
  #endif
  #if defined(ODM_PROJECT_SLM927)||defined(ODM_PROJECT_SLM927F)
  #if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
  #elif defined(ODM_PROJECT_HXB_SLM927_LianDi)
  #else
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_PowerUp callback pm_i2c_sid_config start\n"));
  pm_i2c_sid_config();
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_PowerUp callback pm_i2c_sid_config end\n"));
  #endif
  #endif
  if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
    /* Enable Display Reset pin*/
    if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(pResetInfo->uResetGpio, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_8MA), TLMM_GPIO_ENABLE))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Configure GPIO %d for Reset_N line failed!\n", pResetInfo->uResetGpio));
    }

    switch (pResetInfo->uAssertState)
    {
      case MDP_RESET_STATE_EDGE_LOW2HIGH:
         Panel_ResetStateExec(TLMMProtocol, pResetInfo, GPIO_LOW_VALUE, GPIO_HIGH_VALUE, GPIO_HIGH_VALUE);
       break;
      case MDP_RESET_STATE_EDGE_HIGH2LOW:
         Panel_ResetStateExec(TLMMProtocol, pResetInfo, GPIO_HIGH_VALUE, GPIO_LOW_VALUE, GPIO_LOW_VALUE);
       break;
      case MDP_RESET_STATE_LEVEL_HIGH:
         Panel_ResetStateExec(TLMMProtocol, pResetInfo, GPIO_LOW_VALUE, GPIO_HIGH_VALUE, GPIO_LOW_VALUE);
       break;
      case MDP_RESET_STATE_LEVEL_LOW:
      default:
         Panel_ResetStateExec(TLMMProtocol, pResetInfo, GPIO_HIGH_VALUE, GPIO_LOW_VALUE, GPIO_HIGH_VALUE);
       break;
    }

    MDP_OSAL_DELAYUS(pResetInfo->uPostResetTimeUs);

    /*
     * post reset time: Timing space between end of reset to start sending init dcs cmds
     * NOTE:
     *   use DSIInitMasterTime to extend post reset time control if required
     */
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Reset exit\n"));
  #endif
  return Status;
}


/**********************************************************************************************
*
* FUNCTION: GetPanelVariantType()
*
* DESCRIPTION:
*   This function can get the PMIC AMOLED/LCD mode configuration.
*
***********************************************************************************************/
static MDP_Status GetPanelVariantType(MDPPlatformPanelVariantType *pPlatformVariantType)
{
  EFI_QCOM_PMIC_VERSION_PROTOCOL *PmicVersionProtocol = NULL;
  EFI_PM_DEVICE_INFO_TYPE         PmicDeviceInfo;
  MDP_Status                      eStatus             = MDP_STATUS_OK;

  if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicVersionProtocolGuid, NULL, (VOID **)&PmicVersionProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: GetPanelVariantType Locate PMIC Version Protocol failed!\n"));
    eStatus = MDP_STATUS_NO_RESOURCES;
  }
  else 
  {
     if (EFI_SUCCESS != PmicVersionProtocol->GetPmicInfo(PMIC_B, &PmicDeviceInfo))
     {
        DEBUG((EFI_D_ERROR, "DisplayDxe: GetPmicInfo failed!\n"));
        eStatus = MDP_STATUS_NO_RESOURCES;
     }
     else
     {
        if (EFI_PMIC_IS_PM7250B == PmicDeviceInfo.PmicModel)
        {
          *pPlatformVariantType = MDPPLATFORM_PANEL_VARIANT_LCD;  
        }
		else
		{
		  *pPlatformVariantType  = MDPPLATFORM_PANEL_VARIANT_NONE; 
          eStatus = MDP_STATUS_NO_RESOURCES;
		}
     }
   }

  return eStatus;
}


/**********************************************************************************************
*
* FUNCTION: Panel_Default_Brightness_Enable()
*
* DESCRIPTION:
*   Configure PWM registers and enable it.
*
***********************************************************************************************/
MDP_Status Panel_Default_Brightness_Enable(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                   Status               = MDP_STATUS_OK;
  EFI_QCOM_PMIC_GPIO_PROTOCOL *PmicGpioProtocol     = NULL;
  EFI_QCOM_PMIC_PWM_PROTOCOL  *PMICPWMProtocol      = NULL;
  EFI_STATUS                   eLocalStatus         = EFI_SUCCESS;
  MDPPlatformPanelVariantType  ePlatformVariantType = MDPPLATFORM_PANEL_VARIANT_NONE;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Brightness_Enable enter\n"));
  #endif
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
  int i = 0;
  if(odm_data_is_valid){
    //DEBUG((EFI_D_ERROR, "DisplayDxe: callback DSIDriver_Write enter start, %d rows\n", panel_gpDSIInitSequenceBuffer_rows));
    for(i=0;i<panel_gpDSIInitSequenceBuffer_rows;i++){
      Status = DSIDriver_Write(panel_on_instance[i].cmd_data[0], &panel_on_instance[i].cmd_data[1], (panel_on_instance[i].cmd_length-1));
      if (MDP_STATUS_OK != Status){
        DEBUG((EFI_D_ERROR, "DSIDriver_Write panel_on_instance command send failed\n"));
      }
    }
    //DEBUG((EFI_D_ERROR, "DisplayDxe: callback DSIDriver_Write enter stop\n"));
    MDP_OSAL_DELAYMS(30);
  }
#endif
  // Configure Backlight enable gpio on Nebula
  if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (MDP_STATUS_OK != (Status = GetPanelVariantType(&ePlatformVariantType)))
  {
    //DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Brightness_Enable: Getting PMIC mode failed with error(%d), power configuration Failed!\n", Status));
  }
  else if (MDPPLATFORM_PANEL_VARIANT_LCD == ePlatformVariantType)
  {
	  eLocalStatus = PmicGpioProtocol->ConfigDigitalOutput(PMIC_B,
                                                    EFI_PM_GPIO_1,
                                                    EFI_PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
                                                    EFI_PM_GPIO_VIN0,
                                                    EFI_PM_GPIO_SOURCE_GND,
                                                    EFI_PM_GPIO_OUT_BUFFER_HIGH, 1
                                                    );
    if (EFI_SUCCESS != eLocalStatus)
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Backlight enable gpio (6) config fialed - %d!\n", eLocalStatus));
	  Status = MDP_STATUS_FAILED;
    }
  }

  /* Configure PWM */
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS) ||defined(ODM_PROJECT_HXB_SLM927_LianDi)
    eLocalStatus = PmicGpioProtocol->ConfigDigitalOutput(PMIC_A,
                                                    EFI_PM_GPIO_8,
                                                    EFI_PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
                                                    EFI_PM_GPIO_VIN0,
                                                    EFI_PM_GPIO_SOURCE_SPECIAL_FUNCTION1,
                                                    EFI_PM_GPIO_OUT_BUFFER_HIGH, 0
                                                    );
    if (EFI_SUCCESS != eLocalStatus)
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Backlight enable gpio (8) config fialed - %d!\n", eLocalStatus));
      Status = MDP_STATUS_FAILED;
    }
#endif
  if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicPwmProtocolGuid, NULL, (void **)&PMICPWMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMICPWM Protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  } 
  else
  {
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
    eLocalStatus = PMICPWMProtocol->PwmConfig(PMIC_A,
                                          EFI_PM_PWM_RSRC_PWM_1,
                                          255,
                                          3,
                                          2,
                                          EFI_PM_PWM_CLK_19_2_MHZ,
                                          EFI_PM_PWM_SIZE_9BIT);
#else
    eLocalStatus = PMICPWMProtocol->PwmConfig(PMIC_A,
                                          EFI_PM_PWM_RSRC_PWM_1,
                                          0,
                                          1,
                                          2,
                                          EFI_PM_PWM_CLK_19_2_MHZ,
                                          EFI_PM_PWM_SIZE_9BIT);
    if (EFI_SUCCESS != eLocalStatus)
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: PwmConfig failed error %d !\n", eLocalStatus));
	  Status = MDP_STATUS_FAILED;
    }
#endif
  } 
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Brightness_Enable exit\n"));
  #endif
  return Status;
}


/**********************************************************************************************
*
* FUNCTION: Panel_Default_Peripheral_Power()
*
* DESCRIPTION:
*   Secondary power sequence for other PMIC modules such as IBB/LAB.
*
***********************************************************************************************/
MDP_Status Panel_Default_Peripheral_Power(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams, bool32 bPowerUp)
{
  MDP_Status                       Status               = MDP_STATUS_OK;
  EFI_STATUS                       eLocalStatus         = EFI_SUCCESS;
  MDPPlatformPanelVariantType      ePlatformVariantType = MDPPLATFORM_PANEL_VARIANT_NONE;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Peripheral_Power enter\n"));
  #endif
  if (MDP_STATUS_OK != (Status = GetPanelVariantType(&ePlatformVariantType)))
  {
      //DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Peripheral_Power: Getting PMIC mode failed with error(%d), skipping peripheral power configuration!\n", Status));
  }
  else
  {
    EFI_QCOM_PMIC_IBB_PROTOCOL   *PmicIBBProtocol  = NULL;
    EFI_QCOM_PMIC_AB_PROTOCOL    *PmicABProtocol   = NULL;
    EFI_QCOM_PMIC_LCDB_PROTOCOL  *PmicLCDBProtocol = NULL;
	EFI_QCOM_PMIC_GPIO_PROTOCOL  *PmicGpioProtocol = NULL;

    if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicIbbProtocolGuid, NULL, (VOID **)&PmicIBBProtocol))
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC IBB Protocol failed!\n"));
      Status = MDP_STATUS_NO_RESOURCES;
    }
    else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicAbProtocolGuid, NULL, (VOID **)&PmicABProtocol))
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC AB Protocol failed!\n"));
      Status = MDP_STATUS_NO_RESOURCES;
    }
    else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
      Status = MDP_STATUS_NO_RESOURCES;
    }
	else if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicLcdbProtocolGuid, NULL, (VOID **)&PmicLCDBProtocol))
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC LCDB Protocol failed!\n"));
      Status = MDP_STATUS_NO_RESOURCES;
    }
    else if (TRUE == bPowerUp)
    {
      // ********** Brightness Power-up Sequence **********

      // Configure the power grid based on the module type
      switch (ePlatformVariantType)
      {
      case MDPPLATFORM_PANEL_VARIANT_LCD:
        {
          // Power up
          /************************************************************************/
          /* Turn On IBB(+5.5v) first, wait for 8ms, turn on LAB(-5.5v)           */
          /************************************************************************/
          // Enable LCD mode
          
          // Turn on LCDB
          eLocalStatus = PmicGpioProtocol->ConfigDigitalOutput(PMIC_B,
                                                    EFI_PM_GPIO_5,
                                                    EFI_PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
                                                    EFI_PM_GPIO_VIN0,
                                                    EFI_PM_GPIO_SOURCE_GND,
                                                    EFI_PM_GPIO_OUT_BUFFER_HIGH, 1
                                                    );
        }
        break;
      case MDPPLATFORM_PANEL_VARIANT_OLED:
        {
          /* No need to setup LAB/IBB manually for OLED panel as that is controlled by swire */
        }
        break;
      default:
        break;
      }
    }
    else
    {
      // ********** Brightness Power-down Sequence **********

      // Configure the power grid based on the module type
      switch (ePlatformVariantType)
      {
      case MDPPLATFORM_PANEL_VARIANT_LCD:
        // Power down
        eLocalStatus = PmicGpioProtocol->ConfigDigitalOutput(PMIC_B,
                                                    EFI_PM_GPIO_5,
                                                    EFI_PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
                                                    EFI_PM_GPIO_VIN0,
                                                    EFI_PM_GPIO_SOURCE_GND,
                                                    EFI_PM_GPIO_OUT_BUFFER_LOW, 0
                                                    );

        break;

      case MDPPLATFORM_PANEL_VARIANT_OLED:
      default:
        break;
      }
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Peripheral_Power exit\n"));
  #endif
  return Status;
}


/**********************************************************************************************
*
* FUNCTION: Panel_Default_Brightness_Level()
*
* DESCRIPTION:
*   The function can control the panel brightness level.
*
***********************************************************************************************/
MDP_Status Panel_Default_Brightness_Level(MDP_Display_IDType eDisplayId, BacklightConfigType *pBacklightConfig)
{
  MDP_Status Status                             = MDP_STATUS_OK;
  EFI_QCOM_PMIC_PWM_PROTOCOL  *PMICPWMProtocol  = NULL;
  EFI_STATUS                   eLocalStatus     = EFI_SUCCESS;
  uint32 uBrightnessValue                       = (511 * pBacklightConfig->uLevel) / 100;
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
  uBrightnessValue = 255;
#endif
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Brightness_Level, uBrightnessValue=%d\n", uBrightnessValue));
  if (MDP_PANEL_BACKLIGHTTYPE_PMIC == pBacklightConfig->eBacklightType)
  {
    /* Configure PWM */
    if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicPwmProtocolGuid, NULL, (void **)&PMICPWMProtocol))
    {
      DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMICPWM Protocol failed!\n"));
      Status = MDP_STATUS_NO_RESOURCES;
    } 
    else
    {
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
      eLocalStatus = PMICPWMProtocol->PwmConfig(PMIC_A,
                                            EFI_PM_PWM_RSRC_PWM_1,
                                            0,//uBrightnessValue,
                                            3,
                                            2,
                                            EFI_PM_PWM_CLK_19_2_MHZ,
                                            EFI_PM_PWM_SIZE_9BIT);
      if (EFI_SUCCESS != eLocalStatus)
      {
        DEBUG((EFI_D_ERROR, "DisplayDxe: PwmConfig failed error %d !\n", eLocalStatus));
  	  Status = MDP_STATUS_FAILED;
      }
#else
      eLocalStatus = PMICPWMProtocol->PwmConfig(PMIC_A,
                                            EFI_PM_PWM_RSRC_PWM_1,
                                            uBrightnessValue,
                                            1,
                                            2,
                                            EFI_PM_PWM_CLK_19_2_MHZ,
                                            EFI_PM_PWM_SIZE_9BIT);
      if (EFI_SUCCESS != eLocalStatus)
      {
        DEBUG((EFI_D_ERROR, "DisplayDxe: PwmConfig failed error %d !\n", eLocalStatus));
  	  Status = MDP_STATUS_FAILED;
      }
#endif
    }
  }
  else if (MDP_PANEL_BACKLIGHTTYPE_DSI == pBacklightConfig->eBacklightType)
  {
    if (pBacklightConfig->uNumBits > 16)
    {
      DEBUG((EFI_D_ERROR, "Backlight dcs bit width is not available\n"));
      Status = MDP_STATUS_BAD_PARAM;
    }
    else
    {
      PlatformPanelBacklightControl panelBacklightControl = {
        0x00,
        {0x51, 0x00, 0x00}, // Using standard MIPI DCS commands to control brightness
      };

      if (pBacklightConfig->uNumBits > 8)
      {
        // Calculate brightness
        panelBacklightControl.uCmdType   = 0x39; // Use dcs long write type, e.g. 10bits: first byte is bits 0:7, the second byte is bits 8:9.
        panelBacklightControl.command[1] = DISP_DIV_ROUND_UP(((1 << pBacklightConfig->uNumBits) - 1) * pBacklightConfig->uLevel, 100) &  0xFF;
        panelBacklightControl.command[2] = DISP_DIV_ROUND_UP(((1 << pBacklightConfig->uNumBits) - 1) * pBacklightConfig->uLevel, 100) >> 0x08;
      }
      else
      {
        // Default to calculate brightness based on 8 bit mode
        panelBacklightControl.uCmdType   = 0x15; // Use dcs short write type as only needs one byte.
        panelBacklightControl.command[1] = DISP_DIV_ROUND_UP(0xFF * pBacklightConfig->uLevel, 100) & 0xFF;
      }

      Status = DSIDriver_Write(panelBacklightControl.uCmdType,
                               panelBacklightControl.command,
                               sizeof(panelBacklightControl.command));
      if (MDP_STATUS_OK != Status)
      {
        DEBUG((EFI_D_ERROR, "Backlight brightness DCS command send failed\n"));
      }
	}
  }
  else
  {
    // Nothing to do for other configurations
  }
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
  //DEBUG((EFI_D_ERROR, "DisplayDxe: release g_project_feature_entry_t\n"));
  if(g_project_feature_entry_t!=NULL)
    FreePool(g_project_feature_entry_t);
#endif
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_Default_Brightness_Level exit\n"));
  #endif
  return Status;
}

/**********************************************************************************************
*
* FUNCTION: DP_USBPlugInvertedOrientation()
*
* DESCRIPTION:
*   Get DP plug polarity (TRUE = inverted, FALSE = normal).
*
***********************************************************************************************/
bool32 DP_USBPlugInvertedOrientation (void)
{ 
  /* USB driver support for detecting orientation is not available. 
   * Use Hardcoded cable polarity 
   */
  bool32  bPolarity = DP_PLUG_INVERTED_POLARITY;

  // For Klocwork - will never be true when this fn. is called
  if (PCD_EXTERNAL_DISPLAY_DP != PcdGet32(PcdExtDisplayType))
  {
     bPolarity = !bPolarity;
  }

  return bPolarity;
}


/**********************************************************************************************
*
* FUNCTION: ExternalPanel_Default_PowerUp()
*
* DESCRIPTION:
*   The default power up function for external display.
*
***********************************************************************************************/
MDP_Status ExternalPanel_Default_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                    Status            = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL            *TLMMProtocol      = NULL;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: ExternalPanel_Default_PowerUp enter\n"));
  #endif
  if (MDP_STATUS_OK != (Status =  PlatformClientInit(eDisplayId, pPowerParams)))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Failed to initialize handle for External (HDMI) display NPA node.\n"));
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
    /*
    * Voting for Display NPA node to be ON
    */
    npa_issue_required_request(pPowerParams->sNPAClient[eDisplayId], PMIC_NPA_MODE_ID_GENERIC_ACTIVE );

    switch (PcdGet32(PcdExtDisplayType))
    {
      case PCD_EXTERNAL_DISPLAY_DP:
        npa_issue_required_request(pPowerParams->sNPAClient[eDisplayId], PMIC_NPA_MODE_ID_GENERIC_ACTIVE );

        /* Configure USB_DP_OE_N (EN_N) GPIO */
        if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(43, 1, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_2MA), DAL_TLMM_GPIO_ENABLE))
        {
          DEBUG((EFI_D_ERROR, "DP: failed to configure USB_DP_OE_N GPIO as output \n"));        
          Status = MDP_STATUS_FAILED;
        }
        if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(43, 1, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_2MA), GPIO_LOW_VALUE))
        {
          DEBUG((EFI_D_ERROR, "DP: failed to drive USB_DP_OE_N GPIO \n"));  
          Status = MDP_STATUS_FAILED;
        }
           
        /* Configure gpio for chip select OE_N of USB-DP Mux logic (SBU_SW_OE) */      
        if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(51, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), DAL_TLMM_GPIO_ENABLE))
        {
          DEBUG((EFI_D_ERROR, "DP: failed to configure USB_EURO_SEL_DC GPIO as output \n"));      
          Status = MDP_STATUS_FAILED;
        }
        if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(51, 0, GPIO_OUTPUT, GPIO_PULL_UP, GPIO_16MA), GPIO_LOW_VALUE))
        {
          DEBUG((EFI_D_ERROR, "DP: failed to drive USB_EURO_SEL_DC GPIO \n"));
          Status = MDP_STATUS_FAILED;
        }
           
        break;
  
      default:
        break;
    }

  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: ExternalPanel_Default_PowerUp exit\n"));
  #endif
  return Status;
}


/**********************************************************************************************
*
* FUNCTION: ExternalPanel_Default_PowerDown()
*
* DESCRIPTION:
*   The default power down function for external display.
*
***********************************************************************************************/
MDP_Status ExternalPanel_Default_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status                    Status            = MDP_STATUS_OK;
  EFI_TLMM_PROTOCOL             *TLMMProtocol     = NULL;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: ExternalPanel_Default_PowerDown enter\n"));
  #endif
  if (NULL == pPowerParams->sNPAClient[eDisplayId])
  {
    DEBUG ((EFI_D_ERROR, "DisplayDxe: NULL Handle for HDMI NPA node.\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol))
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: Locate TLMM protocol failed!\n"));
    Status = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
    switch (PcdGet32(PcdExtDisplayType))
    {
      case PCD_EXTERNAL_DISPLAY_DP:
        break;
 
      default:
        break;
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: ExternalPanel_Default_PowerDown exit\n"));
  #endif
  return Status;
}

#ifdef __cplusplus
}
#endif
