/*****************************************************************************/
/* Copyright (c) 2019 LONTIUM Inc.                                 */
/*                                                                           */
/* This program is free software; you can redistribute it and/or modify      */
/* it under the terms of the GNU General Public License as published by      */
/* the Free Software Foundation, using version 2 of the License.             */
/*                                                                           */
/* This program is distributed in the hope that it will be useful,           */
/* but WITHOUT ANY WARRANTY; without even the implied warranty of            */
/* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              */
/* GNU General Public License for more details.                              */
/*                                                                           */
/* You should have received a copy of the GNU General Public License         */
/* along with this program;                                        */
/*****************************************************************************/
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
#include "DDIChipInfo.h"
#include "MDPSystem.h"
#include "MDPPeripherals.h"
#include "MDPPlatformLibPanelCommon.h"
#include "DisplayUtils.h"
#include "pmapp_npa.h"
#include "DDITlmm.h"
#include "HALDSILib.h"
#include "odm_features.h"
#include "I2cApi.h"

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
#include "lt9211.h"
extern unsigned int LT9211EXB_IIC_Write_byte(unsigned char addr, unsigned char reg_data);
extern unsigned int LT9211EXB_IIC_Read_byte(unsigned char addr);
#define _Mipi_PortA_
#define MIPI_LANE_CNT  0 // 0: 4lane
#define MIPI_SETTLE_VALUE 0x0A //0x05  0x0a
#define PCR_M_VALUE 0x17 //0x14 , for display quality
#define OUTPUT_LVDS_1_PORT 1
#define OUTPUT_LVDS_2_PORT 2


#if defined(ODM_PROJECT_HXB_SNM927D_TianBu_768p)
#define LT9211_OutPutModde OUTPUT_LVDS_1_PORT  //OUTPUT_LVDS_2_PORT
#elif defined(ODM_PROJECT_HXB_SNM927D_TianBu_1080p)
#define LT9211_OutPutModde OUTPUT_LVDS_2_PORT  //OUTPUT_LVDS_2_PORT
#else
#define LT9211_OutPutModde OUTPUT_LVDS_2_PORT
#endif

#define Delay_ms(x) MDP_OSAL_DELAYMS(x)
enum {
	hfp = 0,
	hs,
	hbp,
	hact,
	htotal,
	vfp,
	vs,
	vbp,
	vact,
	vtotal,
	pclk_10khz
};
//static int  video_1366x768_60Hz[]     ={26, 110,110,1366,  1592,  13, 6,  13, 768,   800,  81000};
//static int video_1920x1080_60Hz[]    ={60, 60, 140,1920,  2180,  9,  7,  15, 1080, 1111, 143000};
#if defined(ODM_PROJECT_HXB_SNM927D_TianBu_768p)
static int  video_1920x1080_60Hz[]     ={26, 110,110,1366,  1612,  13, 6,  13, 768,   800,  77376};//TianBu video_1366x768_60Hz
#elif defined(ODM_PROJECT_HXB_SNM927D_TianBu_1080p)
static int video_1920x1080_60Hz[]   ={88, 44, 148,1920,  2200,  4,  5,  36, 1080, 1125, 148500};
#else
static int video_1920x1080_60Hz[]   ={88, 44, 148,1920,  2200,  4,  5,  36, 1080, 1125, 148500};
#endif
//static int  video_1920x1080_60Hz[]    ={88, 44, 148,1920,  2200,  4,  5,  36, 1080, 1125, 111375};

void LT9211_SystemInt(void)
{
	/* system clock init */
	LT9211EXB_IIC_Write_byte(0xff,0x82);
	LT9211EXB_IIC_Write_byte(0x01,0x18);
	LT9211EXB_IIC_Write_byte(0xff,0x86);
	LT9211EXB_IIC_Write_byte(0x06,0x61);
	LT9211EXB_IIC_Write_byte(0x07,0xa8); //fm for sys_clk
	LT9211EXB_IIC_Write_byte(0xff,0x87);
	LT9211EXB_IIC_Write_byte(0x14,0x08); //default value
	LT9211EXB_IIC_Write_byte(0x15,0x00); //default value
	LT9211EXB_IIC_Write_byte(0x18,0x0f);
	LT9211EXB_IIC_Write_byte(0x22,0x08); //default value
	LT9211EXB_IIC_Write_byte(0x23,0x00); //default value
	LT9211EXB_IIC_Write_byte(0x26,0x0f);
	LT9211EXB_IIC_Write_byte(0xff,0x81);
	LT9211EXB_IIC_Write_byte(0x0B,0xFE); //rpt reset
}

void LT9211_MipiRxPhy(void)
{
	DEBUG((EFI_D_ERROR, "Port A PHY Config\n"));
	#if 1//yelsin for WYZN CUSTOMER 2Lane 9211 mipi2RGB
	LT9211EXB_IIC_Write_byte(0xff,0xd0);
	LT9211EXB_IIC_Write_byte(0x00,MIPI_LANE_CNT);// 0: 4 Lane / 1: 1 Lane / 2 : 2 Lane / 3: 3 Lane
	#endif

	/* Mipi rx phy */
	LT9211EXB_IIC_Write_byte(0xff,0x82);
	LT9211EXB_IIC_Write_byte(0x02,0x44); //port A mipi rx enable
	/*port A/B input 8205/0a bit6_4:EQ current setting*/
	LT9211EXB_IIC_Write_byte(0x05,0x36); //port A CK lane swap  0x32--0x36 for WYZN Glassbit2- Port A mipi/lvds rx s2p input clk select: 1 = From outer path.
	LT9211EXB_IIC_Write_byte(0x0d,0x26); //bit6_4:Port B Mipi/lvds rx abs refer current  0x26 0x76
	LT9211EXB_IIC_Write_byte(0x17,0x0c);
	LT9211EXB_IIC_Write_byte(0x1d,0x0c);

	LT9211EXB_IIC_Write_byte(0x0a,0x81);//eq control for LIEXIN  horizon line display issue 0xf7->0x80
	LT9211EXB_IIC_Write_byte(0x0b,0x00);//eq control  0x77->0x00
	#ifdef _Mipi_PortA_ 
	/*port a*/
	LT9211EXB_IIC_Write_byte(0x07,0x9f); //port clk enable  （只开Portb时,porta的lane0 clk要打开）
	LT9211EXB_IIC_Write_byte(0x08,0xfc); //port lprx enable
	#endif  
	#ifdef _Mipi_PortB_	
	/*port a*/
	LT9211EXB_IIC_Write_byte(0x07,0x9f); //port clk enable  （只开Portb时,porta的lane0 clk要打开）
	LT9211EXB_IIC_Write_byte(0x08,0xfc); //port lprx enable	
	/*port b*/
	LT9211EXB_IIC_Write_byte(0x0f,0x9F); //port clk enable
	LT9211EXB_IIC_Write_byte(0x10,0xfc); //port lprx enable
	LT9211EXB_IIC_Write_byte(0x04,0xa1);
	#endif
	/*port diff swap*/
	LT9211EXB_IIC_Write_byte(0x09,0x01); //port a diff swap
	LT9211EXB_IIC_Write_byte(0x11,0x01); //port b diff swap

	/*port lane swap*/
	LT9211EXB_IIC_Write_byte(0xff,0x86);
	LT9211EXB_IIC_Write_byte(0x33,0x1b); //port a lane swap 1b:no swap
	LT9211EXB_IIC_Write_byte(0x34,0x1b); //port b lane swap 1b:no swap
}

void LT9211_MipiRxDigital(void)
{	  
	LT9211EXB_IIC_Write_byte(0xff,0x86);
	#ifdef _Mipi_PortA_
	LT9211EXB_IIC_Write_byte(0x30,0x85); //mipirx HL swap
	#endif

	#ifdef _Mipi_PortB_	
	LT9211EXB_IIC_Write_byte(0x30,0x8f); //mipirx HL swap
	#endif
	 LT9211EXB_IIC_Write_byte(0xff,0xD8);
	#ifdef _Mipi_PortA_
	LT9211EXB_IIC_Write_byte(0x16,0x00); //mipirx HL swap	  bit7- 0:portAinput
	#endif

	#ifdef _Mipi_PortB_	
	LT9211EXB_IIC_Write_byte(0x16,0x80); //mipirx HL swap bit7- portBinput
	#endif

	LT9211EXB_IIC_Write_byte(0xff,0xd0);
	LT9211EXB_IIC_Write_byte(0x43,0x12); //rpta mode enable,ensure da_mlrx_lptx_en=0

	LT9211EXB_IIC_Write_byte(0x02,MIPI_SETTLE_VALUE); //mipi rx controller	//settle值
}

void LT9211_SetVideoTiming(void)
{
	MDP_OSAL_DELAYMS(20);
	LT9211EXB_IIC_Write_byte(0xff,0xd0);
	LT9211EXB_IIC_Write_byte(0x0d,(unsigned char)(video_1920x1080_60Hz[vtotal]>>8)); //vtotal[15:8]
	LT9211EXB_IIC_Write_byte(0x0e,(unsigned char)(video_1920x1080_60Hz[vtotal])); //vtotal[7:0]
	LT9211EXB_IIC_Write_byte(0x0f,(unsigned char)(video_1920x1080_60Hz[vact]>>8)); //vactive[15:8]
	LT9211EXB_IIC_Write_byte(0x10,(unsigned char)(video_1920x1080_60Hz[vact])); //vactive[7:0]
	LT9211EXB_IIC_Write_byte(0x15,(unsigned char)(video_1920x1080_60Hz[vs])); //vs[7:0]
	LT9211EXB_IIC_Write_byte(0x17,(unsigned char)(video_1920x1080_60Hz[vfp]>>8)); //vfp[15:8]
	LT9211EXB_IIC_Write_byte(0x18,(unsigned char)(video_1920x1080_60Hz[vfp])); //vfp[7:0]
	LT9211EXB_IIC_Write_byte(0x11,(unsigned char)(video_1920x1080_60Hz[htotal]>>8)); //htotal[15:8]
	LT9211EXB_IIC_Write_byte(0x12,(unsigned char)(video_1920x1080_60Hz[htotal])); //htotal[7:0]
	LT9211EXB_IIC_Write_byte(0x13,(unsigned char)(video_1920x1080_60Hz[hact]>>8)); //hactive[15:8]
	LT9211EXB_IIC_Write_byte(0x14,(unsigned char)(video_1920x1080_60Hz[hact])); //hactive[7:0]
	LT9211EXB_IIC_Write_byte(0x16,(unsigned char)(video_1920x1080_60Hz[hs])); //hs[7:0]
	LT9211EXB_IIC_Write_byte(0x19,(unsigned char)(video_1920x1080_60Hz[hfp]>>8)); //hfp[15:8]
	LT9211EXB_IIC_Write_byte(0x1a,(unsigned char)(video_1920x1080_60Hz[hfp])); //hfp[7:0]
}

void LT9211_DesscPll(void)
{
	LT9211EXB_IIC_Write_byte(0xff,0x82);
	LT9211EXB_IIC_Write_byte(0x2d,0x48);
	LT9211EXB_IIC_Write_byte(0x35,0x82);
}

void LT9211_DesscPll_mipi(void)
{
	unsigned long int pclk;
	unsigned char pll_lock_flag;
	unsigned char i;
	unsigned char pll_post_div;
	unsigned char pcr_m;
	pclk = video_1920x1080_60Hz[pclk_10khz];
	DEBUG((EFI_D_ERROR, "\r\n LT9211_DesscPll: set rx pll = %d\n", pclk));
	LT9211EXB_IIC_Write_byte(0xff,0x82);
	LT9211EXB_IIC_Write_byte(0x2d,0x48);
	if(pclk > 80000)
	{
		LT9211EXB_IIC_Write_byte(0x35,0x81);
		 pll_post_div = 0x01;
	}else if(pclk > 20000){
		LT9211EXB_IIC_Write_byte(0x35,0x82);
		pll_post_div = 0x02;
	}else{
		LT9211EXB_IIC_Write_byte(0x35,0x83); 
		pll_post_div = 0x04;
	}
	pcr_m = (unsigned char)((pclk*4*pll_post_div)/25000);
	DEBUG((EFI_D_ERROR, "\r\n LT9211_DesscPll: set rx pll pcr_m = %d\n", pcr_m));

	LT9211EXB_IIC_Write_byte(0xff,0xd0);
	LT9211EXB_IIC_Write_byte(0x2d,0x40); //M_up_limit
	LT9211EXB_IIC_Write_byte(0x31,0x10); //M_low_limit
	LT9211EXB_IIC_Write_byte(0x26,pcr_m|0x80);
	LT9211EXB_IIC_Write_byte(0xff,0x81); //dessc pll sw rst
	LT9211EXB_IIC_Write_byte(0x20,0xef);
	LT9211EXB_IIC_Write_byte(0x20,0xff);
	/* pll lock status */
	for(i = 0; i < 6 ; i++)
	{
		LT9211EXB_IIC_Write_byte(0xff,0x81);
		LT9211EXB_IIC_Write_byte(0x11,0xfb); /* pll lock logic reset */
		LT9211EXB_IIC_Write_byte(0x11,0xff);
		LT9211EXB_IIC_Write_byte(0xff,0x87);
		pll_lock_flag = LT9211EXB_IIC_Read_byte(0x04);
		if(pll_lock_flag & 0x01)
		{
			DEBUG((EFI_D_ERROR, "\r\n LT9211_DesscPll: dessc pll locked\n"));
			break;
		}else{
			LT9211EXB_IIC_Write_byte(0xff,0x81); //dessc pll sw rst
			LT9211EXB_IIC_Write_byte(0x20,0xef);
			LT9211EXB_IIC_Write_byte(0x20,0xff);
			DEBUG((EFI_D_ERROR, "\r\n LT9211_DesscPll: dessc pll unlocked,sw reset\n"));
		}
	}
}

void LT9211_MipiPcr(void)
{
	unsigned char loopx;
	unsigned char pcr_m;
	LT9211EXB_IIC_Write_byte(0xff,0xd0);
	LT9211EXB_IIC_Write_byte(0x0c,0x60);  //fifo position
	LT9211EXB_IIC_Write_byte(0x1c,0x60);  //fifo position
	LT9211EXB_IIC_Write_byte(0x24,0x70);  //pcr mode( de hs vs)
	LT9211EXB_IIC_Write_byte(0x2d,0x30); //M up limit
	LT9211EXB_IIC_Write_byte(0x31,0x0a); //M down limit
	/*stage1 hs mode*/
	LT9211EXB_IIC_Write_byte(0x25,0xf0);  //line limit
	LT9211EXB_IIC_Write_byte(0x2a,0x30);  //step in limit
	LT9211EXB_IIC_Write_byte(0x21,0x4f);  //hs_step
	LT9211EXB_IIC_Write_byte(0x22,0x00); 
	/*stage2 hs mode*/
	LT9211EXB_IIC_Write_byte(0x1e,0x01);  //RGD_DIFF_SND[7:4],RGD_DIFF_FST[3:0]
	LT9211EXB_IIC_Write_byte(0x23,0x80);  //hs_step
	/*stage2 de mode*/
	LT9211EXB_IIC_Write_byte(0x0a,0x02); //de adjust pre line
	LT9211EXB_IIC_Write_byte(0x38,0x02); //de_threshold 1
	LT9211EXB_IIC_Write_byte(0x39,0x04); //de_threshold 2
	LT9211EXB_IIC_Write_byte(0x3a,0x08); //de_threshold 3
	LT9211EXB_IIC_Write_byte(0x3b,0x10); //de_threshold 4
	LT9211EXB_IIC_Write_byte(0x3f,0x04); //de_step 1
	LT9211EXB_IIC_Write_byte(0x40,0x08); //de_step 2
	LT9211EXB_IIC_Write_byte(0x41,0x10); //de_step 3
	LT9211EXB_IIC_Write_byte(0x42,0x20); //de_step 4
	LT9211EXB_IIC_Write_byte(0x2b,0xa0); //stable out
	//MDP_OSAL_DELAYMS(100);
	LT9211EXB_IIC_Write_byte(0xff,0xd0);   //enable HW pcr_m
	//pcr_m = LT9211EXB_IIC_Read_byte(0x26);
	pcr_m = LT9211EXB_IIC_Read_byte(0x26);
	pcr_m &= 0x7f;
	LT9211EXB_IIC_Write_byte(0x26,pcr_m);
	LT9211EXB_IIC_Write_byte(0x27,0x0f);
	LT9211EXB_IIC_Write_byte(0xff,0x81);  //pcr reset
	LT9211EXB_IIC_Write_byte(0x20,0xbf); // mipi portB div issue
	LT9211EXB_IIC_Write_byte(0x20,0xff);
	MDP_OSAL_DELAYMS(5);
	LT9211EXB_IIC_Write_byte(0x0B,0x6F);
	LT9211EXB_IIC_Write_byte(0x0B,0xFF);
	MDP_OSAL_DELAYMS(20);//800->120
	for(loopx = 0; loopx < 10; loopx++) //Check pcr_stable 10
	{
		MDP_OSAL_DELAYMS(20);
		LT9211EXB_IIC_Write_byte(0xff,0xd0);
		if(LT9211EXB_IIC_Read_byte(0x87)&0x08){
			DEBUG((EFI_D_ERROR, "\r\nLT9211 pcr stable\n"));
			break;
		}else{
			DEBUG((EFI_D_ERROR, "\r\nLT9211 pcr unstable!!!!\n"));
		}
	}
	LT9211EXB_IIC_Write_byte(0xff,0xd0);
	DEBUG((EFI_D_ERROR, "LT9211 pcr_stable_M=%x\n",(LT9211EXB_IIC_Read_byte(0x94)&0x7F)));//打印M值
}

void LT9211_CSC(void)
{
	LT9211EXB_IIC_Write_byte(0xff,0xf9);
	LT9211EXB_IIC_Write_byte(0x86,0x00);
	LT9211EXB_IIC_Write_byte(0x87,0x00);
}

void LT9211_TxPhy(void)
{
	LT9211EXB_IIC_Write_byte(0xff,0x82);
	if( (LT9211_OutPutModde == OUTPUT_LVDS_2_PORT) || (LT9211_OutPutModde ==OUTPUT_LVDS_1_PORT) )
	{
		 /* dual-port lvds tx phy */
		LT9211EXB_IIC_Write_byte(0x62,0x00); //ttl output disable
		if(LT9211_OutPutModde == OUTPUT_LVDS_2_PORT){
			LT9211EXB_IIC_Write_byte(0x3b,0xb8);
		}else{
			LT9211EXB_IIC_Write_byte(0x36,0x03);
			LT9211EXB_IIC_Write_byte(0x38,0x04);
			LT9211EXB_IIC_Write_byte(0x3a,0x93);
			LT9211EXB_IIC_Write_byte(0xff,0x82);
			LT9211EXB_IIC_Write_byte(0x37,0x28);
			LT9211EXB_IIC_Write_byte(0x3b,0x38);
		}
	 // LT9211EXB_IIC_Write_byte(0x3b,0xb8); //dual port lvds enable
		LT9211EXB_IIC_Write_byte(0x3e,0x92);
//		LT9211EXB_IIC_Write_byte(0x3f,0x48);
//		LT9211EXB_IIC_Write_byte(0x40,0x31);
		LT9211EXB_IIC_Write_byte(0x3f,0x44);//降幅
 		LT9211EXB_IIC_Write_byte(0x40,0x00);//降幅
		LT9211EXB_IIC_Write_byte(0x43,0x80);
		LT9211EXB_IIC_Write_byte(0x44,0x00);
		LT9211EXB_IIC_Write_byte(0x45,0x00);
		LT9211EXB_IIC_Write_byte(0x49,0x00);
		LT9211EXB_IIC_Write_byte(0x4a,0x01);
		LT9211EXB_IIC_Write_byte(0x4e,0x00);
		LT9211EXB_IIC_Write_byte(0x4f,0x00);
		LT9211EXB_IIC_Write_byte(0x50,0x00);
		LT9211EXB_IIC_Write_byte(0x53,0x00);
		LT9211EXB_IIC_Write_byte(0x54,0x01);
		LT9211EXB_IIC_Write_byte(0xff,0x81);
		LT9211EXB_IIC_Write_byte(0x20,0x7b);
		LT9211EXB_IIC_Write_byte(0x20,0xff);//mlrx mltx calib reset
	}
}

void LT9211_TxDigital(void)
{
	DEBUG((EFI_D_ERROR, "\r\nLT9211 OUTPUT_MODE: \n"));
	if( (LT9211_OutPutModde == OUTPUT_LVDS_2_PORT) || (LT9211_OutPutModde == OUTPUT_LVDS_1_PORT) ) 
	{
		DEBUG((EFI_D_ERROR, "\rLT9211 set to OUTPUT_LVDS\n"));
		LT9211EXB_IIC_Write_byte(0xff,0x85);/* lvds tx controller */
		LT9211EXB_IIC_Write_byte(0x59,0x50);//0x40 bit4-LVDSTX Display color depth set 1-8bit, 0-6bit; 
		LT9211EXB_IIC_Write_byte(0x5a,0xaa);
		LT9211EXB_IIC_Write_byte(0x5b,0xaa);
		if( LT9211_OutPutModde == OUTPUT_LVDS_2_PORT )
		{
			LT9211EXB_IIC_Write_byte(0x5c,0x01);//lvdstx port sel 01:dual;00:single
		}
		else
		{
			LT9211EXB_IIC_Write_byte(0x5c,0x00);
		}
		LT9211EXB_IIC_Write_byte(0x88,0x50);
		LT9211EXB_IIC_Write_byte(0xa1,0x77);
		LT9211EXB_IIC_Write_byte(0xff,0x86);
		LT9211EXB_IIC_Write_byte(0x40,0x40); //tx_src_sel
		/*port src sel*/
		LT9211EXB_IIC_Write_byte(0x41,0x34);
		LT9211EXB_IIC_Write_byte(0x42,0x10);
		LT9211EXB_IIC_Write_byte(0x43,0x23);//pt0_tx_src_sel
		LT9211EXB_IIC_Write_byte(0x44,0x41);
		LT9211EXB_IIC_Write_byte(0x45,0x02);//pt1_tx_src_scl
#if 1//PORT_OUT_SWAP
		DEBUG((EFI_D_ERROR, "\r\nSAWP reg8646 = 0x%x\n",LT9211EXB_IIC_Read_byte(0x46)));
		//LT9211EXB_IIC_Write_byte(0x46,0x40); //pt0/1_tx_src_scl yelsin
#endif
#ifdef lvds_format_JEIDA
	LT9211EXB_IIC_Write_byte(0xff,0x85);
	LT9211EXB_IIC_Write_byte(0x59,0xd0);
	LT9211EXB_IIC_Write_byte(0xff,0xd8);
	LT9211EXB_IIC_Write_byte(0x11,0x40);
#endif
	}
}

void LT9211_Txpll(void)
{
	unsigned char loopx;
	if( (LT9211_OutPutModde == OUTPUT_LVDS_2_PORT) || (LT9211_OutPutModde == OUTPUT_LVDS_1_PORT) )
	{
		LT9211EXB_IIC_Write_byte(0xff,0x82);
		LT9211EXB_IIC_Write_byte(0x36,0x01); //b7:txpll_pd
		if( LT9211_OutPutModde == OUTPUT_LVDS_1_PORT ){
			LT9211EXB_IIC_Write_byte(0x37,0x29);
		}else{
			LT9211EXB_IIC_Write_byte(0x37,0x2a);
		}
		LT9211EXB_IIC_Write_byte(0x38,0x06);
		LT9211EXB_IIC_Write_byte(0x39,0x30);
		LT9211EXB_IIC_Write_byte(0x3a,0x8e);
		LT9211EXB_IIC_Write_byte(0xff,0x87);
		LT9211EXB_IIC_Write_byte(0x37,0x14);
		LT9211EXB_IIC_Write_byte(0x13,0x00);
		LT9211EXB_IIC_Write_byte(0x13,0x80);
		MDP_OSAL_DELAYMS(50);
		for(loopx = 0; loopx < 10; loopx++) //Check Tx PLL cal
		{
			LT9211EXB_IIC_Write_byte(0xff,0x87);
			if(LT9211EXB_IIC_Read_byte(0x1f)& 0x80)
			{
				if(LT9211EXB_IIC_Read_byte(0x20)& 0x80)
				{
					DEBUG((EFI_D_ERROR, "\r\nLT9211 tx pll lock\n"));
				}else{
					DEBUG((EFI_D_ERROR, "\r\nLT9211 tx pll unlocked\n"));
				}
				DEBUG((EFI_D_ERROR, "\r\nLT9211 tx pll cal done\n"));
				break;
			}else{
				DEBUG((EFI_D_ERROR, "\r\nLT9211 tx pll unlocked\n"));
			}
		}
	}
	LT9211EXB_IIC_Write_byte(0xff,0x81);
	LT9211EXB_IIC_Write_byte(0x20,0xF1);
	LT9211EXB_IIC_Write_byte(0x20,0xFF);
	LT9211EXB_IIC_Write_byte(0x0D,0xfB);
	MDP_OSAL_DELAYMS(5);
	LT9211EXB_IIC_Write_byte(0x0D,0xff);
	DEBUG((EFI_D_ERROR, "\r\n system success\n"));
}

void LT9211_TimingSet(void)
{
	//unsigned short int hact ;
	//unsigned short int vact ;
	//unsigned char fmt ;
	//unsigned char pa_lpn = 0;
	//unsigned char read_dat[6] = {0};
	//MDP_OSAL_DELAYMS(500);
	//LT9211EXB_IIC_Write_byte(0xff,0xd0);
	//read_dat[0] = LT9211EXB_IIC_Read_byte(0x82);
	//read_dat[1] = LT9211EXB_IIC_Read_byte(0x83);
	//hact = (read_dat[0]<<8) + read_dat[1];
	//hact = hact/3;
	//read_dat[2] = LT9211EXB_IIC_Read_byte(0x84);
	//fmt = read_dat[2]&0x0f;
	//read_dat[3] = LT9211EXB_IIC_Read_byte(0x85);
	//read_dat[4] = LT9211EXB_IIC_Read_byte(0x86);
	//vact = (read_dat[3]<<8)+read_dat[4];
	//read_dat[5] = LT9211EXB_IIC_Read_byte(0x9c);
	//pa_lpn = read_dat[5];
	//DEBUG((EFI_D_ERROR, "lt9211 read_dat:0x%x,0x%x,0x%x,0x%x,0x%x,0x%x\n",read_dat[0],read_dat[1],read_dat[2],read_dat[3],read_dat[4],read_dat[5]));
	//DEBUG((EFI_D_ERROR, "lt9211 hact = %d\n",hact));
	//DEBUG((EFI_D_ERROR, "lt9211 vact = %d\n",vact));
	//DEBUG((EFI_D_ERROR, "lt9211 fmt = %d\n", fmt));
	//DEBUG((EFI_D_ERROR, "lt9211 pa_lpn = %d\n", pa_lpn));
	MDP_OSAL_DELAYMS(50);
	LT9211_SetVideoTiming();
}

unsigned long int LT9211_ClockCheckDebug(void)
{
	unsigned long int fm_value;
	unsigned char temp_dat[3] = {0};
	LT9211EXB_IIC_Write_byte(0xff,0x86);
	LT9211EXB_IIC_Write_byte(0x00,0x0a);
	MDP_OSAL_DELAYMS(300);
	fm_value = 0;
	temp_dat[0] = LT9211EXB_IIC_Read_byte(0x08);
	fm_value = temp_dat[0] &(0x0f);
	fm_value = (fm_value<<8) ;
	temp_dat[1] = LT9211EXB_IIC_Read_byte(0x09);
	fm_value = fm_value + temp_dat[1];
	fm_value = (fm_value<<8) ;
	temp_dat[2] = LT9211EXB_IIC_Read_byte(0x0a);
	fm_value = fm_value + temp_dat[2];
	DEBUG((EFI_D_ERROR, "temp_dat:0x%x,0x%x,0x%x\n",temp_dat[0],temp_dat[1],temp_dat[2]));
	DEBUG((EFI_D_ERROR, "LT9211 dessc pixel clock: 0x%x\n",fm_value));
	return fm_value;
}

void LT9211_VideoCheckDebug(void)
{
	unsigned char sync_polarity;
	unsigned short int hact, vact,hs, vs,hbp, vbp,htotal, vtotal,hfp, vfp;
	unsigned char temp_dat[20] = {0};
	LT9211EXB_IIC_Write_byte(0xff,0x86);
	temp_dat[0] = LT9211EXB_IIC_Read_byte(0x70);
	sync_polarity = temp_dat[0];

	temp_dat[1] = LT9211EXB_IIC_Read_byte(0x71);
	vs = temp_dat[1];

	temp_dat[2] = LT9211EXB_IIC_Read_byte(0x72);
	hs = temp_dat[2];

	temp_dat[3] = LT9211EXB_IIC_Read_byte(0x73);
	hs = (hs<<8) + temp_dat[3];


	temp_dat[4] = LT9211EXB_IIC_Read_byte(0x74);
	vbp = temp_dat[4];

	temp_dat[5] = LT9211EXB_IIC_Read_byte(0x75);
	vfp = temp_dat[5];

	temp_dat[6] = LT9211EXB_IIC_Read_byte(0x76);
	hbp = temp_dat[6];
	temp_dat[7] = LT9211EXB_IIC_Read_byte(0x77);
	hbp = (hbp<<8) + temp_dat[7];

	temp_dat[8] = LT9211EXB_IIC_Read_byte(0x78);
	hfp = temp_dat[8];
	temp_dat[9] = LT9211EXB_IIC_Read_byte(0x79);
	hfp = (hfp<<8) + temp_dat[9];

	temp_dat[10] = LT9211EXB_IIC_Read_byte(0x7A);
	vtotal = temp_dat[10];
	temp_dat[11] = LT9211EXB_IIC_Read_byte(0x7B);
	vtotal = (vtotal<<8) + temp_dat[11];

	temp_dat[12] = LT9211EXB_IIC_Read_byte(0x7C);
	htotal = temp_dat[12];
	temp_dat[13] = LT9211EXB_IIC_Read_byte(0x7D);
	htotal = (htotal<<8) + temp_dat[13];

	temp_dat[14] = LT9211EXB_IIC_Read_byte(0x7E);
	vact = temp_dat[14];
	temp_dat[15] = LT9211EXB_IIC_Read_byte(0x7F);
	vact = (vact<<8)+ temp_dat[15];

	temp_dat[16] = LT9211EXB_IIC_Read_byte(0x80);
	hact = temp_dat[16];
	temp_dat[17] = LT9211EXB_IIC_Read_byte(0x81);
	hact = (hact<<8) + temp_dat[17];

	DEBUG((EFI_D_ERROR, "temp_dat:0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x,0x%x\n",\
		temp_dat[0],temp_dat[1],temp_dat[2],temp_dat[3],temp_dat[4],temp_dat[5],temp_dat[6],temp_dat[7],temp_dat[8],\
		temp_dat[9],temp_dat[10],temp_dat[11],temp_dat[12],temp_dat[13],temp_dat[14],temp_dat[15],temp_dat[16],temp_dat[17]));
	DEBUG((EFI_D_ERROR, "LT9211 sync_polarity = %d\n", sync_polarity));
	DEBUG((EFI_D_ERROR, "LT9211 vfp, vs, vbp, vact, vtotal = %d,%d,%d,%d,%d\n",vfp,vs,vbp,vact,vtotal));
}

void LT9211_ChipID(void)
{
	unsigned char buf[3] = {0};
	LT9211EXB_IIC_Write_byte(0xff,0x81);
	buf[0] = LT9211EXB_IIC_Read_byte(0x00);
	buf[1] = LT9211EXB_IIC_Read_byte(0x01);
	buf[2] = LT9211EXB_IIC_Read_byte(0x02);
	DEBUG((EFI_D_ERROR, "[%s] : lt9211 CHIP ID - 0x%x,0x%x,0x%x\n",__func__,buf[0],buf[1],buf[2]));
}

void lt9211_init(void)
{
	DEBUG((EFI_D_ERROR, "[%s][XBL/LCM] lcm_init() enter\n",__func__));
	MDP_OSAL_DELAYMS(10);
	LT9211_ChipID();
	LT9211_SystemInt();
	LT9211_MipiRxPhy();
	LT9211_MipiRxDigital(); 
	LT9211_TimingSet();
	LT9211_DesscPll_mipi();
	LT9211_MipiPcr();
	LT9211_TxDigital();
	LT9211_TxPhy();
	MDP_OSAL_DELAYMS(10);
	LT9211_Txpll();
	//LT9211_ClockCheckDebug();
	//LT9211_VideoCheckDebug();
	DEBUG((EFI_D_ERROR, "[%s][XBL/LCM] lcm_init() end\n",__func__));
}
