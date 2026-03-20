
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
#include "lt8911.h"
#define LT8911_ADDR_LENGTH 1
#define IIC_MAX_TRANSFER_SIZE       250
extern unsigned int LT8911EXB_IIC_Write_byte(unsigned char addr, unsigned char reg_data);
extern unsigned int LT8911EXB_IIC_Read_byte(unsigned char addr);
/*static int lt8911_write_reg(int reg, unsigned char val)
{
	s32 ret;
	ret = i2c_smbus_write_byte_data(lt8911_i2c_client, reg, val);
	if (ret < 0) {
		DEBUG((EFI_D_ERROR, "i2c write fail: can't write 0x%02X to reg 0x%02X: %d\n",
				val, reg, ret));
		return ret;
	}
	return 0;
}
static int lt8911_read_reg(unsigned char reg, unsigned char *data)
{
	s32 ret;
	ret = i2c_smbus_read_byte_data(lt8911_i2c_client, reg);
	if (ret < 0) {
		DEBUG((EFI_D_ERROR, "i2c read fail: can't read from reg 0x%02X\n", reg));
		return ret;
	}
	*data = (unsigned char)ret;
	return 0;
}*/
/*void LT8911EXB_IIC_Write_byte(unsigned char RegAddr, unsigned char data)
{
	int ret;
	ret = lt8911_write_reg(RegAddr, data);
	if(ret < 0){
		DEBUG((EFI_D_ERROR, " can not write data to lt8911\n"));
	}
}
int LT8911EXB_IIC_Read_byte( unsigned char RegAddr )
{
	unsigned char readdata = 0;
	int ret;
	ret = lt8911_read_reg(RegAddr, &readdata);
	if(ret < 0){
		DEBUG((EFI_D_ERROR, " can not read data from lt8911\n");
		return -1;
	}
	return readdata;
	
}*/
//////////////////////////////////////////////////////////////////////////////////////////////////
#define _lt8911_debug_ 1
#define Delay_ms(x) MDP_OSAL_DELAYMS(x)
void LT8911EX_ChipID( void )                                                        // read Chip ID
{
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );                                         //register bank
	LT8911EXB_IIC_Write_byte( 0x08, 0x7f );
	DEBUG((EFI_D_ERROR, " LT8911EXB chip ID: %02x-%02x-%02x\n",
		LT8911EXB_IIC_Read_byte( 0x00 ),
		LT8911EXB_IIC_Read_byte( 0x01 ),
		LT8911EXB_IIC_Read_byte( 0x02 )));
	
}
#define _link_train_enable_
#define  _read_edid_  // read eDP panel EDID
#define _eDP_2G7_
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
unsigned char		Read_DPCD010A = 0x00;
unsigned char	ScrambleMode = 0;
unsigned char	flag_mipi_on = 0;
#ifdef _read_edid_ // read eDP panel EDID
unsigned char		EDID_DATA[128] = { 0 };
unsigned short int		EDID_Timing[11] = { 0 };
unsigned char	EDID_Reply = 0;
#endif
#define _1080P_eDP_Panel_
#define _MIPI_Lane_ 4   // 3 /2 / 1
#define _Nvid 0         // 0: 0x0080,default
static int Nvid_Val[] = { 0x0080, 0x0800 };
#ifdef _1920x1200_eDP_Panel_
#define eDP_lane		2
#define PCR_PLL_PREDIV	0x40
#define _6bit_
//#define _8bit_
//const struct video_timing video[] =
static int MIPI_Timing[] =
// hfp, hs,	hbp,	hact,	htotal,	vfp,	vs,	vbp,	vact,	vtotal,	pixel_CLK/10000
//-----|---|------|-------|--------|-----|-----|-----|--------|--------|---------------
{ 48, 32, 80, 1920, 2080, 5, 5, 20, 1200, 1230, 15350 };                                //
#endif
#ifdef _1080P_eDP_Panel_
#define eDP_lane		2
#define PCR_PLL_PREDIV	0x40
//According to the timing of the Mipi signal, modify the following parameters:
static int MIPI_Timing[] =
// hfp,	hs,	hbp,	hact,	htotal,	vfp,	vs,	vbp,	vact,	vtotal,	pixel_CLK/10000
//-----|---|------|-------|--------|-----|-----|-----|--------|--------|---------------
{ 88, 44, 148, 1920, 2200, 4, 5, 36, 1080, 1125, 14850 };   // VESA
//  { 48, 32, 80,   1920,   2080,   3,  5,  23,    1080,   1111,   13850 };    // SL156PP36
//#define _6bit_ // eDP panel Color Depth锛?62K color
#define _6bit_ // eDP panel Color Depth，262K color
//#define _8bit_   // eDP panel Color Depth，16.7M color
#endif
//-----------------------------------------
#ifdef _1366x768_eDP_Panel_
#define eDP_lane		1
#define PCR_PLL_PREDIV	0x40
static int MIPI_Timing[] =
// hfp,	hs,	hbp,	hact,	htotal,	vfp,	vs,	vbp,	vact,	vtotal,	pixel_CLK/10000
//-----|---|------|-------|--------|-----|-----|-----|--------|--------|---------------
{ 14, 56, 64, 1366, 1500, 1, 3, 28, 768, 800, 7200 };
#define _6bit_                                                                      // eDP panel Color Depth锛?62K color
#endif
void LT8911EXB_read_edid( void )
{
#ifdef _read_edid_
	unsigned char reg, i, j;
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	LT8911EXB_IIC_Write_byte( 0x00, 0x20 ); //Soft Link train
	LT8911EXB_IIC_Write_byte( 0xff, 0xa6 );
	LT8911EXB_IIC_Write_byte( 0x2a, 0x01 );
	/*set edid offset addr*/
	LT8911EXB_IIC_Write_byte( 0x2b, 0x40 ); //CMD
	LT8911EXB_IIC_Write_byte( 0x2b, 0x00 ); //addr[15:8]
	LT8911EXB_IIC_Write_byte( 0x2b, 0x50 ); //addr[7:0]
	LT8911EXB_IIC_Write_byte( 0x2b, 0x00 ); //data lenth
	LT8911EXB_IIC_Write_byte( 0x2b, 0x00 ); //data lenth
	LT8911EXB_IIC_Write_byte( 0x2c, 0x00 ); //start Aux read edid
//#ifdef _lt8911_debug_
	DEBUG((EFI_D_ERROR,"Read eDP EDID......" ));
//#endif
	Delay_ms( 20 );                         //more than 10ms
	reg = LT8911EXB_IIC_Read_byte( 0x25 );
	DEBUG((EFI_D_ERROR,"reg=%x\n",reg));
	if( ( reg & 0x0f ) == 0x0c )
	{
		for( j = 0; j < 8; j++ )
		{
			if( j == 7 )
			{
				LT8911EXB_IIC_Write_byte( 0x2b, 0x10 ); //MOT
			}else
			{
				LT8911EXB_IIC_Write_byte( 0x2b, 0x50 );
			}
			LT8911EXB_IIC_Write_byte( 0x2b, 0x00 );
			LT8911EXB_IIC_Write_byte( 0x2b, 0x50 );
			LT8911EXB_IIC_Write_byte( 0x2b, 0x0f );
			LT8911EXB_IIC_Write_byte( 0x2c, 0x00 ); //start Aux read edid
			Delay_ms( 50 );                         //more than 50ms
			if( LT8911EXB_IIC_Read_byte( 0x39 ) == 0x31 )
			{
				LT8911EXB_IIC_Read_byte( 0x2b );
				for( i = 0; i < 16; i++ )
				{
					EDID_DATA[j * 16 + i] = LT8911EXB_IIC_Read_byte( 0x2b );
				}
				EDID_Reply = 1;
			}else
			{
				EDID_Reply = 0;
#ifdef _lt8911_debug_
				DEBUG((EFI_D_ERROR,  "no_reply\n" ));
				
#endif
				//		DEBUG((EFI_D_ERROR, "*************End***************");
				return;
			}
		}
#if 1
		for( i = 0; i < 128; i++ ) //print edid data
		{
			DEBUG((EFI_D_ERROR, "0x%x ", EDID_DATA[i]));
		}
		DEBUG((EFI_D_ERROR,"eDP Timing = { H_FP / H_pluse / H_BP / H_act / H_tol / V_FP / V_pluse / V_BP / V_act / V_tol / D_CLK };" ));
		DEBUG((EFI_D_ERROR,"eDP Timing = { " ));
		EDID_Timing[hfp] = ( ( EDID_DATA[0x41] & 0xC0 ) * 4 + EDID_DATA[0x3e] );
		DEBUG((EFI_D_ERROR, "hfp=0x%d,", (unsigned int)EDID_Timing[hfp] ));         // HFB
		EDID_Timing[hs] = ( ( EDID_DATA[0x41] & 0x30 ) * 16 + EDID_DATA[0x3f] );
		DEBUG((EFI_D_ERROR, "hs=0x%d,", (unsigned int)EDID_Timing[hs] ));          // Hsync Wid
		EDID_Timing[hbp] = ( ( ( EDID_DATA[0x3a] & 0x0f ) * 0x100 + EDID_DATA[0x39] ) - ( ( EDID_DATA[0x41] & 0x30 ) * 16 + EDID_DATA[0x3f] ) - ( ( EDID_DATA[0x41] & 0xC0 ) * 4 + EDID_DATA[0x3e] ) );
		DEBUG((EFI_D_ERROR, "hbp=0x%d,", (unsigned int)EDID_Timing[hbp] ));         // HBP
		EDID_Timing[hact] = ( ( EDID_DATA[0x3a] & 0xf0 ) * 16 + EDID_DATA[0x38] );
		DEBUG((EFI_D_ERROR, "haact=0x%d,", (unsigned int)EDID_Timing[hact] ));        // H active
		EDID_Timing[htotal] = ( ( EDID_DATA[0x3a] & 0xf0 ) * 16 + EDID_DATA[0x38] + ( ( EDID_DATA[0x3a] & 0x0f ) * 0x100 + EDID_DATA[0x39] ) );
		DEBUG((EFI_D_ERROR, "htotal=0x%d,", (unsigned int)EDID_Timing[htotal] ));      // H total
		EDID_Timing[vfp] = ( ( EDID_DATA[0x41] & 0x0c ) * 4 + ( EDID_DATA[0x40] & 0xf0 ) / 16 );
		DEBUG((EFI_D_ERROR, "vfp=0x%d,", (unsigned int)EDID_Timing[vfp] ));         // VFB
		EDID_Timing[vs] = ( ( EDID_DATA[0x41] & 0x03 ) * 16 + EDID_DATA[0x40] & 0x0f );
		DEBUG((EFI_D_ERROR, "vs=0x%d,", (unsigned int)EDID_Timing[vs] ));          // Vsync Wid
		EDID_Timing[vbp] = ( ( ( EDID_DATA[0x3d] & 0x03 ) * 0x100 + EDID_DATA[0x3c] ) - ( ( EDID_DATA[0x41] & 0x03 ) * 16 + EDID_DATA[0x40] & 0x0f ) - ( ( EDID_DATA[0x41] & 0x0c ) * 4 + ( EDID_DATA[0x40] & 0xf0 ) / 16 ) );
		DEBUG((EFI_D_ERROR, "vbp=0x%d,", (unsigned int)EDID_Timing[vbp] ));         // VBP
		EDID_Timing[vact] = ( ( EDID_DATA[0x3d] & 0xf0 ) * 16 + EDID_DATA[0x3b] );
		DEBUG((EFI_D_ERROR, "vact=0x%d,", (unsigned int)EDID_Timing[vact] ));        // V active
		EDID_Timing[vtotal] = ( ( EDID_DATA[0x3d] & 0xf0 ) * 16 + EDID_DATA[0x3b] + ( ( EDID_DATA[0x3d] & 0x03 ) * 0x100 + EDID_DATA[0x3c] ) );
		DEBUG((EFI_D_ERROR, "vtotal=0x%d,", (unsigned int)EDID_Timing[vtotal] ));      // V total
		EDID_Timing[pclk_10khz] = ( EDID_DATA[0x37] * 0x100 + EDID_DATA[0x36] );
		DEBUG((EFI_D_ERROR, "clk=0x%d,", (unsigned int)EDID_Timing[pclk_10khz] ));  // CLK
		
#endif
	}
	return;
#endif
}
/***********************************************************
***********************************************************/
void LT8911EXB_MIPI_Video_Timing( void )                                    // ( struct video_timing *video_format )
{
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );
	LT8911EXB_IIC_Write_byte( 0x0d, (unsigned char)( MIPI_Timing[vtotal] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0e, (unsigned char)( MIPI_Timing[vtotal] % 256 ) );    //vtotal
	LT8911EXB_IIC_Write_byte( 0x0f, (unsigned char)( MIPI_Timing[vact] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x10, (unsigned char)( MIPI_Timing[vact] % 256 ) );      //vactive
	LT8911EXB_IIC_Write_byte( 0x11, (unsigned char)( MIPI_Timing[htotal] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x12, (unsigned char)( MIPI_Timing[htotal] % 256 ) );    //htotal
	LT8911EXB_IIC_Write_byte( 0x13, (unsigned char)( MIPI_Timing[hact] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x14, (unsigned char)( MIPI_Timing[hact] % 256 ) );      //hactive
	LT8911EXB_IIC_Write_byte( 0x15, (unsigned char)( MIPI_Timing[vs] % 256 ) );        //vsa
	LT8911EXB_IIC_Write_byte( 0x16, (unsigned char)( MIPI_Timing[hs] % 256 ) );        //hsa
	LT8911EXB_IIC_Write_byte( 0x17, (unsigned char)( MIPI_Timing[vfp] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x18, (unsigned char)( MIPI_Timing[vfp] % 256 ) );       //vfp
	LT8911EXB_IIC_Write_byte( 0x19, (unsigned char)( MIPI_Timing[hfp] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x1a, (unsigned char)( MIPI_Timing[hfp] % 256 ) );       //hfp
}
//------------------------------------
void LT8911EXB_eDP_Video_cfg( void )                                        // ( struct video_timing *video_format )
{
	unsigned int pclk_khz;
	unsigned char dessc_m;
	LT8911EXB_IIC_Write_byte( 0xff, 0xa8 );
	LT8911EXB_IIC_Write_byte( 0x2d, 0x88 );                                 // MSA from register
#ifdef _Msa_Active_Only_
	LT8911EXB_IIC_Write_byte( 0x05, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x06, 0x00 );                                 //htotal
	LT8911EXB_IIC_Write_byte( 0x07, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x08, 0x00 );                                 //h_start
	LT8911EXB_IIC_Write_byte( 0x09, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x0a, 0x00 );                                 //hsa
	LT8911EXB_IIC_Write_byte( 0x0b, (unsigned char)( MIPI_Timing[hact] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0c, (unsigned char)( MIPI_Timing[hact] % 256 ) );      //hactive
	LT8911EXB_IIC_Write_byte( 0x0d, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x0e, 0x00 );                                 //vtotal
	LT8911EXB_IIC_Write_byte( 0x11, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x12, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x14, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x15, (unsigned char)( MIPI_Timing[vact] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x16, (unsigned char)( MIPI_Timing[vact] % 256 ) );      //vactive
#else
	LT8911EXB_IIC_Write_byte( 0x05, (unsigned char)( MIPI_Timing[htotal] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x06, (unsigned char)( MIPI_Timing[htotal] % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x07, (unsigned char)( ( MIPI_Timing[hs] + MIPI_Timing[hbp] ) / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x08, (unsigned char)( ( MIPI_Timing[hs] + MIPI_Timing[hbp] ) % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x09, (unsigned char)( MIPI_Timing[hs] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0a, (unsigned char)( MIPI_Timing[hs] % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0b, (unsigned char)( MIPI_Timing[hact] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0c, (unsigned char)( MIPI_Timing[hact] % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0d, (unsigned char)( MIPI_Timing[vtotal] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x0e, (unsigned char)( MIPI_Timing[vtotal] % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x11, (unsigned char)( ( MIPI_Timing[vs] + MIPI_Timing[vbp] ) / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x12, (unsigned char)( ( MIPI_Timing[vs] + MIPI_Timing[vbp] ) % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x14, (unsigned char)( MIPI_Timing[vs] % 256 ) );
	LT8911EXB_IIC_Write_byte( 0x15, (unsigned char)( MIPI_Timing[vact] / 256 ) );
	LT8911EXB_IIC_Write_byte( 0x16, (unsigned char)( MIPI_Timing[vact] % 256 ) );
#endif
	    // ldvd de only mode to regenerate h/v sync.
	LT8911EXB_IIC_Write_byte(0xff,0xd8);
	LT8911EXB_IIC_Write_byte(0x20,(unsigned char)(MIPI_Timing[hfp]/256));
	LT8911EXB_IIC_Write_byte(0x21,(unsigned char)(MIPI_Timing[hfp]%256)); 
	LT8911EXB_IIC_Write_byte(0x22,(unsigned char)(MIPI_Timing[hs]/256));
	LT8911EXB_IIC_Write_byte(0x23,(unsigned char)(MIPI_Timing[hs]%256)); 
	LT8911EXB_IIC_Write_byte(0x24,(unsigned char)(MIPI_Timing[htotal]/256));
	LT8911EXB_IIC_Write_byte(0x25,(unsigned char)(MIPI_Timing[htotal]%256)); 
	LT8911EXB_IIC_Write_byte(0x26,(unsigned char)(MIPI_Timing[vfp]%256)); 
	LT8911EXB_IIC_Write_byte(0x27,(unsigned char)(MIPI_Timing[vs]%256)); 
	//de-sscpll to gererate pixel clock for pattern
	pclk_khz = MIPI_Timing[pclk_10khz];
	dessc_m =  (pclk_khz * 4) /(25*1000);
	LT8911EXB_IIC_Write_byte(0xff,0x85);  
   	LT8911EXB_IIC_Write_byte(0xaa,dessc_m);	//MK[30:24]
	//	LT8911EXB_IIC_Write_byte(0xab,0xba);	//MK[23:16]
	//	LT8911EXB_IIC_Write_byte(0xac,0xe1);	//MK[15:8]
	//	LT8911EXB_IIC_Write_byte(0xad,0x47);  //MK[7:0]
}
/***********************************************************
***********************************************************/
//------------------------------------
void LT8911EXB_init( void )
{
	unsigned char	i;
	unsigned char	pcr_pll_postdiv;
	unsigned char	pcr_m;
	unsigned short int Temp16;
	DEBUG((EFI_D_ERROR,"LT8911EXB_init\n"));
	/* init */
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x08, 0x7f ); // i2c over aux issue
	LT8911EXB_IIC_Write_byte( 0x49, 0xff ); // enable 0x87xx
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x5a, 0x0e ); // GPIO test output
	//for power consumption//
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x05, 0x06 );
	LT8911EXB_IIC_Write_byte( 0x43, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x44, 0x1f );
	LT8911EXB_IIC_Write_byte( 0x45, 0xf7 );
	LT8911EXB_IIC_Write_byte( 0x46, 0xf6 );
	LT8911EXB_IIC_Write_byte( 0x49, 0x7f );
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 );
	LT8911EXB_IIC_Write_byte( 0x12, 0x33 );
	/* mipi Rx analog */
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x32, 0x51 );
	LT8911EXB_IIC_Write_byte( 0x35, 0x22 ); //EQ current
	LT8911EXB_IIC_Write_byte( 0x3a, 0x77 ); //EQ 12.5db
	LT8911EXB_IIC_Write_byte( 0x3b, 0x77 ); //EQ 12.5db
	LT8911EXB_IIC_Write_byte( 0x4c, 0x0c );
	LT8911EXB_IIC_Write_byte( 0x4d, 0x00 );
	/* dessc_pcr  pll analog */
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x6a, 0x40 );
	LT8911EXB_IIC_Write_byte( 0x6b, PCR_PLL_PREDIV );
	Temp16 = MIPI_Timing[pclk_10khz];
	if( MIPI_Timing[pclk_10khz] < 8800 )
	{
		LT8911EXB_IIC_Write_byte( 0x6e, 0x82 ); //0x44:pre-div = 2 ,pixel_clk=44~ 88MHz
		pcr_pll_postdiv = 0x08;
	}else
	if( MIPI_Timing[pclk_10khz] < 17600 )
	{
		LT8911EXB_IIC_Write_byte( 0x6e, 0x81 ); //0x40:pre-div = 1, pixel_clk =88~176MHz
		pcr_pll_postdiv = 0x04;
	}else
	{
		LT8911EXB_IIC_Write_byte( 0x6e, 0x80 ); //0x40:pre-div = 0, pixel_clk =176~200MHz
		pcr_pll_postdiv = 0x02;
	}
	pcr_m = (unsigned char)( Temp16 * pcr_pll_postdiv / 25 / 100 );
	/* dessc pll digital */
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );     // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0xa9, 0x31 );
	LT8911EXB_IIC_Write_byte( 0xaa, 0x17 );
	LT8911EXB_IIC_Write_byte( 0xab, 0xba );
	LT8911EXB_IIC_Write_byte( 0xac, 0xe1 );
	LT8911EXB_IIC_Write_byte( 0xad, 0x47 );
	LT8911EXB_IIC_Write_byte( 0xae, 0x01 );
	LT8911EXB_IIC_Write_byte( 0xae, 0x11 );
	/* Digital Top */
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );             // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0xc0, 0x01 );             //select mipi Rx
#ifdef _6bit_
	LT8911EXB_IIC_Write_byte( 0xb0, 0xd0 );             //enable dither
#else
	LT8911EXB_IIC_Write_byte( 0xb0, 0x00 );             // disable dither
#endif
	/* mipi Rx Digital */
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );             // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x00, _MIPI_Lane_ % 4 );  // 0: 4 Lane / 1: 1 Lane / 2 : 2 Lane / 3: 3 Lane
	LT8911EXB_IIC_Write_byte( 0x02, 0x08 );             //settle
    LT8911EXB_IIC_Write_byte( 0x03, 0x00);
	LT8911EXB_IIC_Write_byte( 0x08, 0x00 );
//	LT8911EXB_IIC_Write_byte( 0x0a, 0x12 );               //pcr mode
	LT8911EXB_IIC_Write_byte( 0x0c, 0x80 );             //fifo position
	LT8911EXB_IIC_Write_byte( 0x1c, 0x80 );             //fifo position
	LT8911EXB_IIC_Write_byte( 0x24, 0x70 );             // 0x30  [3:0]  line limit	  //pcr mode( de hs vs)
	LT8911EXB_IIC_Write_byte( 0x31, 0x0a );
	/*stage1 hs mode*/
	LT8911EXB_IIC_Write_byte( 0x25, 0x90 );             // 0x80		   // line limit
	LT8911EXB_IIC_Write_byte( 0x2a, 0x3a );             // 0x04		   // step in limit
	LT8911EXB_IIC_Write_byte( 0x21, 0x4f );             // hs_step
	LT8911EXB_IIC_Write_byte( 0x22, 0xff );
	/*stage2 de mode*/
	LT8911EXB_IIC_Write_byte( 0x0a, 0x02 );             //de adjust pre line
	LT8911EXB_IIC_Write_byte( 0x38, 0x02 );             //de_threshold 1
	LT8911EXB_IIC_Write_byte( 0x39, 0x04 );             //de_threshold 2
	LT8911EXB_IIC_Write_byte( 0x3a, 0x08 );             //de_threshold 3
	LT8911EXB_IIC_Write_byte( 0x3b, 0x10 );             //de_threshold 4
	LT8911EXB_IIC_Write_byte( 0x3f, 0x04 );             //de_step 1
	LT8911EXB_IIC_Write_byte( 0x40, 0x08 );             //de_step 2
	LT8911EXB_IIC_Write_byte( 0x41, 0x10 );             //de_step 3
	LT8911EXB_IIC_Write_byte( 0x42, 0x60 );             //de_step 4
	/*stage2 hs mode*/
	LT8911EXB_IIC_Write_byte( 0x1e, 0x01 );             // 0x11
	LT8911EXB_IIC_Write_byte( 0x23, 0xf0 );             // 0x80			   //
	LT8911EXB_IIC_Write_byte( 0x2b, 0x80 );             // 0xa0
#ifdef _Test_Pattern_
	LT8911EXB_IIC_Write_byte( 0x26, ( pcr_m | 0x80 ) );
#else
	LT8911EXB_IIC_Write_byte( 0x26, pcr_m );
#endif
	LT8911EXB_MIPI_Video_Timing( );         //defualt setting is 1080P
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x03, 0x7b ); //PCR reset
	LT8911EXB_IIC_Write_byte( 0x03, 0xff );
#ifdef _eDP_2G7_
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x19, 0x31 );
	LT8911EXB_IIC_Write_byte( 0x1a, 0x36 ); // sync m
	LT8911EXB_IIC_Write_byte( 0x1b, 0x00 ); // sync_k [7:0]
	LT8911EXB_IIC_Write_byte( 0x1c, 0x00 ); // sync_k [13:8]
	// txpll Analog
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 );
	LT8911EXB_IIC_Write_byte( 0x09, 0x00 );// div hardware mode, for ssc.
	LT8911EXB_IIC_Write_byte( 0x02, 0x42 );
	LT8911EXB_IIC_Write_byte( 0x03, 0x00 ); // txpll en = 0
	LT8911EXB_IIC_Write_byte( 0x03, 0x01 ); // txpll en = 1
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x0c, 0x10 ); // cal en = 0
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfc );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfd );
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x0c, 0x11 ); // cal en = 1
	// ssc
//	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
//	LT8911EXB_IIC_Write_byte( 0x13, 0x83 );
//	LT8911EXB_IIC_Write_byte( 0x14, 0x41 );
//	LT8911EXB_IIC_Write_byte( 0x16, 0x0a );
//	LT8911EXB_IIC_Write_byte( 0x18, 0x0a );
//	LT8911EXB_IIC_Write_byte( 0x19, 0x33 );
#endif
#ifdef _eDP_1G62_
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x19, 0x31 );
	LT8911EXB_IIC_Write_byte( 0x1a, 0x20 ); // sync m
	LT8911EXB_IIC_Write_byte( 0x1b, 0x19 ); // sync_k [7:0]
	LT8911EXB_IIC_Write_byte( 0x1c, 0x99 ); // sync_k [13:8]
	// txpll Analog
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 );
	LT8911EXB_IIC_Write_byte( 0x09, 0x00 );// div hardware mode, for ssc.
	LT8911EXB_IIC_Write_byte( 0x02, 0x42 );
	LT8911EXB_IIC_Write_byte( 0x03, 0x00 ); // txpll en = 0
	LT8911EXB_IIC_Write_byte( 0x03, 0x01 ); // txpll en = 1
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x0c, 0x10 ); // cal en = 0
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfc );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfd );
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x0c, 0x11 ); // cal en = 1
	//ssc
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	LT8911EXB_IIC_Write_byte( 0x13, 0x83 );
	LT8911EXB_IIC_Write_byte( 0x14, 0x41 );
	LT8911EXB_IIC_Write_byte( 0x16, 0x0a );
	LT8911EXB_IIC_Write_byte( 0x18, 0x0a );
	LT8911EXB_IIC_Write_byte( 0x19, 0x33 );
#endif
	LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
	for( i = 0; i < 5; i++ ) //Check Tx PLL
	{
		Delay_ms( 5 );
		if( LT8911EXB_IIC_Read_byte( 0x37 ) & 0x02 )
		{
			DEBUG((EFI_D_ERROR, "LT8911 tx pll locked" ));
			break;
		}else
		{
			DEBUG((EFI_D_ERROR, "LT8911 tx pll unlocked" ));
			LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
			LT8911EXB_IIC_Write_byte( 0x09, 0xfc );
			LT8911EXB_IIC_Write_byte( 0x09, 0xfd );
			LT8911EXB_IIC_Write_byte( 0xff, 0x87 );
			LT8911EXB_IIC_Write_byte( 0x0c, 0x10 );
			LT8911EXB_IIC_Write_byte( 0x0c, 0x11 );
		}
	}
	// AUX reset
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x07, 0xfe );
	LT8911EXB_IIC_Write_byte( 0x07, 0xff );
	LT8911EXB_IIC_Write_byte( 0x0a, 0xfc );
	LT8911EXB_IIC_Write_byte( 0x0a, 0xfe );
	/* tx phy */
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x11, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x13, 0x10 );
	LT8911EXB_IIC_Write_byte( 0x14, 0x0c );
	LT8911EXB_IIC_Write_byte( 0x14, 0x08 );
	LT8911EXB_IIC_Write_byte( 0x13, 0x20 );
	LT8911EXB_IIC_Write_byte( 0xff, 0x82 ); // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x0e, 0x35 );
	LT8911EXB_IIC_Write_byte( 0xff, 0xa8 ); // Change Reg bank
#ifdef _Test_Pattern_
	LT8911EXB_IIC_Write_byte( 0x24, 0x50 ); // bit2 ~ bit 0 : test panttern image mode
	LT8911EXB_IIC_Write_byte( 0x25, 0x70 ); // bit6 ~ bit 4 : test Pattern color
	LT8911EXB_IIC_Write_byte( 0x27, 0x50 ); //0x50:Pattern; 0x10:mipi video
	LT8911EXB_IIC_Write_byte( 0x2d, 0x88 ); //  block
#else
	LT8911EXB_IIC_Write_byte( 0x27, 0x10 ); //0x50:Pattern; 0x10:mipi video
#endif
#ifdef _6bit_
	LT8911EXB_IIC_Write_byte( 0x17, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x18, 0x00 );
#else
	// _8bit_
	LT8911EXB_IIC_Write_byte( 0x17, 0x10 );
	LT8911EXB_IIC_Write_byte( 0x18, 0x20 );
#endif
	/* nvid */
	LT8911EXB_IIC_Write_byte( 0xff, 0xa0 );                             // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x00, (unsigned char)( Nvid_Val[_Nvid] / 256 ) );    // 0x08
	LT8911EXB_IIC_Write_byte( 0x01, (unsigned char)( Nvid_Val[_Nvid] % 256 ) );    // 0x00
}
void LT8911EXB_video_check( void )
{
	unsigned int reg = 0x00;
	/* mipi byte clk check*/
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );     // Change Reg bank
	LT8911EXB_IIC_Write_byte( 0x1d, 0x00 );     //FM select byte clk
	LT8911EXB_IIC_Write_byte( 0x40, 0xf7 );
	LT8911EXB_IIC_Write_byte( 0x41, 0x30 );
	if( ScrambleMode )
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x82 ); //eDP scramble mode;
	}
	else
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x02 ); // DP scramble mode;
	}
	LT8911EXB_IIC_Read_byte(0xa1);
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x09, 0x7d );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfd );
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	Delay_ms( 200 );
	DEBUG((EFI_D_ERROR,"ccccc= 0x%x",LT8911EXB_IIC_Read_byte( 0x50 )));
	if( LT8911EXB_IIC_Read_byte( 0x50 ) == 0x03 )
	{
		reg	   = LT8911EXB_IIC_Read_byte( 0x4d );
		reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x4e );
		reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x4f );
		DEBUG((EFI_D_ERROR, "video check: mipi byteclk =  0x%d\n", reg)); // mipi byteclk = reg * 1000
	}else
	{
		DEBUG((EFI_D_ERROR,  "video check: mipi clk unstable" ));
	}
	/* mipi vtotal check*/
	reg	   = LT8911EXB_IIC_Read_byte( 0x76 );
	reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x77 );
	DEBUG((EFI_D_ERROR,"video check: Vtotal =  0x%d\n", reg));
	/* mipi word count check*/
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );
	reg	   = LT8911EXB_IIC_Read_byte( 0x82 );
	reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x83 );
	reg	   = reg / 3;
	DEBUG((EFI_D_ERROR, "video check: Hact(word counter) =  0x%x\n", reg ));
	/* mipi Vact check*/
	reg	   = LT8911EXB_IIC_Read_byte( 0x85 );
	reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x86 );
	DEBUG((EFI_D_ERROR, "video check: Vact = 0x%d\n", reg ));
}
//------------------------------------------------------------------
void DpcdWrite( unsigned int Address, unsigned char Data )
{
	unsigned char	AddressH   = 0x0f & ( Address >> 16 );
	unsigned char	AddressM   = 0xff & ( Address >> 8 );
	unsigned char	AddressL   = 0xff & Address;
	unsigned char	reg;
	LT8911EXB_IIC_Write_byte( 0xff, 0xa6 );
	LT8911EXB_IIC_Write_byte( 0x2b, ( 0x80 | AddressH ) );  //CMD
	LT8911EXB_IIC_Write_byte( 0x2b, AddressM );             //addr[15:8]
	LT8911EXB_IIC_Write_byte( 0x2b, AddressL );             //addr[7:0]
	LT8911EXB_IIC_Write_byte( 0x2b, 0x00 );                 //data lenth
	LT8911EXB_IIC_Write_byte( 0x2b, Data );                 //data
	LT8911EXB_IIC_Write_byte( 0x2c, 0x00 );                 //start Aux
	Delay_ms( 20 );                                         //more than 10ms
	reg = LT8911EXB_IIC_Read_byte( 0x25 );
	if( ( reg & 0x0f ) == 0x0c )
	{
		return;
	}
}
//------------------------------------------------------------------
unsigned char DpcdRead( unsigned int Address )
{
	unsigned char	DpcdValue  = 0x00;
	unsigned char	AddressH   = 0x0f & ( Address >> 16 );
	unsigned char	AddressM   = 0xff & ( Address >> 8 );
	unsigned char	AddressL   = 0xff & Address;
	unsigned char	reg;
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	LT8911EXB_IIC_Write_byte( 0x00, 0x20 );                 //Soft Link train
	LT8911EXB_IIC_Write_byte( 0xff, 0xa6 );
	LT8911EXB_IIC_Write_byte( 0x2a, 0x01 );
	LT8911EXB_IIC_Write_byte( 0xff, 0xa6 );
	LT8911EXB_IIC_Write_byte( 0x2b, ( 0x90 | AddressH ) );  //CMD
	LT8911EXB_IIC_Write_byte( 0x2b, AddressM );             //addr[15:8]
	LT8911EXB_IIC_Write_byte( 0x2b, AddressL );             //addr[7:0]
	LT8911EXB_IIC_Write_byte( 0x2b, 0x00 );                 //data lenth
	LT8911EXB_IIC_Write_byte( 0x2c, 0x00 );                 //start Aux read edid
	Delay_ms( 50 );                                         //more than 10ms
	reg = LT8911EXB_IIC_Read_byte( 0x25 );
	if( ( reg & 0x0f ) == 0x0c )
	{
		if( LT8911EXB_IIC_Read_byte( 0x39 ) == 0x22 )
		{
			LT8911EXB_IIC_Read_byte( 0x2b );
			DpcdValue = LT8911EXB_IIC_Read_byte( 0x2b );
		}
	}else
	{
		LT8911EXB_IIC_Write_byte( 0xff, 0x81 ); // change bank
		LT8911EXB_IIC_Write_byte( 0x07, 0xfe );
		LT8911EXB_IIC_Write_byte( 0x07, 0xff );
		LT8911EXB_IIC_Write_byte( 0x0a, 0xfc );
		LT8911EXB_IIC_Write_byte( 0x0a, 0xfe );
	}
	return DpcdValue;
}
void LT8911EX_link_train( void )
{
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x06, 0xdf ); // rset VID TX
	LT8911EXB_IIC_Write_byte( 0x06, 0xff );
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	LT8911EXB_IIC_Write_byte( 0x17, 0xf0 ); // turn off scramble
//#ifdef _eDP_scramble_
	if( ScrambleMode )
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x82 ); // eDP scramble mode;
		/* Aux operater init */
/*
   LT8911EXB_IIC_Write_byte( 0xff, 0xac );
   LT8911EXB_IIC_Write_byte( 0x00, 0x20 ); //Soft Link train
   LT8911EXB_IIC_Write_byte( 0xff, 0xa6 );
   LT8911EXB_IIC_Write_byte( 0x2a, 0x01 );
   DpcdWrite( 0x010a, 0x01 );
   Delay_ms( 10 );
   DpcdWrite( 0x0102, 0x00 );
   Delay_ms( 10 );
   DpcdWrite( 0x010a, 0x01 );
   Delay_ms( 200 );
   //*/
	}
//#else
	else
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x02 ); // DP scramble mode;
	}
//#endif
	/* Aux setup */
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	LT8911EXB_IIC_Write_byte( 0x00, 0x60 );     //Soft Link train
	LT8911EXB_IIC_Write_byte( 0xff, 0xa6 );
	LT8911EXB_IIC_Write_byte( 0x2a, 0x00 );
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x07, 0xfe );
	LT8911EXB_IIC_Write_byte( 0x07, 0xff );
	LT8911EXB_IIC_Write_byte( 0x0a, 0xfc );
	LT8911EXB_IIC_Write_byte( 0x0a, 0xfe );
	/* link train */
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	LT8911EXB_IIC_Write_byte( 0x1a, eDP_lane );
#ifdef _link_train_enable_
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	LT8911EXB_IIC_Write_byte( 0x00, 0x64 );
	LT8911EXB_IIC_Write_byte( 0x01, 0x0a );
	LT8911EXB_IIC_Write_byte( 0x0c, 0x85 );
	LT8911EXB_IIC_Write_byte( 0x0c, 0xc5 );
#else
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	LT8911EXB_IIC_Write_byte( 0x00, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x01, 0x0a );
	LT8911EXB_IIC_Write_byte( 0x14, 0x80 );
	LT8911EXB_IIC_Write_byte( 0x14, 0x81 );
	Delay_ms( 50 );
	LT8911EXB_IIC_Write_byte( 0x14, 0x84 );
	Delay_ms( 50 );
	LT8911EXB_IIC_Write_byte( 0x14, 0xc0 );
#endif
}
//-------------------------------------------
//*
void LT8911EX_link_train_result( void )
{
	unsigned char i, reg;
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	for( i = 0; i < 10; i++ )
	{
		reg = LT8911EXB_IIC_Read_byte( 0x82 );
		//DEBUG((EFI_D_ERROR, "0x82 = 0x%x\n", reg ));
		if( reg & 0x20 )
		{
			if( ( reg & 0x1f ) == 0x1e )
			{
				DEBUG((EFI_D_ERROR, "Link train success, 0x82 = 0x%02x\n", reg ));
			} else
			{
				DEBUG((EFI_D_ERROR,  "Link train fail, 0x82 = 0x%02x\n", reg ));
			}
			DEBUG((EFI_D_ERROR, "panel link rate: 0x%02x\n", LT8911EXB_IIC_Read_byte( 0x83 ) ));
			DEBUG((EFI_D_ERROR, "panel link count: 0x%02x\n", LT8911EXB_IIC_Read_byte( 0x84 ) ));
			return;
		}else
		{
			DEBUG((EFI_D_ERROR,  "link trian on going..." ));
		}
		Delay_ms( 100 );
	}
}
//*/
void LT8911EXB_MainLoop( void )
{
#ifndef _Test_Pattern_
	unsigned short int reg;
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	if( ScrambleMode )
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x82 );
	}else
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x02 );
	}
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
	LT8911EXB_IIC_Write_byte( 0x09, 0x7d );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfd );
	Delay_ms( 50 );
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	reg	   = LT8911EXB_IIC_Read_byte( 0x76 );
	reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x77 );
	if( ( reg > ( MIPI_Timing[vtotal] - 5 ) ) && ( reg < ( MIPI_Timing[vtotal] + 5 ) ) )
	{
		if( !flag_mipi_on )
		{
			LT8911EXB_IIC_Write_byte( 0xff, 0x81 );
			LT8911EXB_IIC_Write_byte( 0x03, 0x7b );
			LT8911EXB_IIC_Write_byte( 0x03, 0xff );
			LT8911EXB_IIC_Write_byte( 0xff, 0xa8 );
			LT8911EXB_IIC_Write_byte( 0x2d, 0x88 );
			flag_mipi_on = 1;
			DEBUG((EFI_D_ERROR, "PCR reset" ));
		}
	}else
	{
		LT8911EXB_IIC_Write_byte( 0xff, 0xa8 );
		LT8911EXB_IIC_Write_byte( 0x2d, 0x8c );
		flag_mipi_on = 0;
	}
#if _lt8911_debug_
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );
	reg = LT8911EXB_IIC_Read_byte( 0x87 );
	DEBUG((EFI_D_ERROR, "Reg0xD087 =  0x%x\n", reg ));
	if( reg & 0x10 )
	{
		DEBUG((EFI_D_ERROR, "PCR Clock stable" ));
	}else
	{
		DEBUG((EFI_D_ERROR,  "PCR Clock unstable" ));
	}
#endif
#endif
}
enum
{
	_Level0_ = 0,                                               // 27.8 mA  0x83/0x00
	_Level1_,                                                   // 26.2 mA  0x82/0xe0
	_Level2_,                                                   // 24.6 mA  0x82/0xc0
	_Level3_,                                                   // 23 mA    0x82/0xa0
	_Level4_,                                                   // 21.4 mA  0x82/0x80
	_Level5_,                                                   // 18.2 mA  0x82/0x40
	_Level6_,                                                   // 16.6 mA  0x82/0x20
	_Level7_,                                                   // 15mA     0x82/0x00
	_Level8_,                                                   // 12.8mA   0x81/0x00
	_Level9_,                                                   // 11.2mA   0x80/0xe0
	_Level10_,                                                  // 9.6mA    0x80/0xc0
	_Level11_,                                                  // 8mA      0x80/0xa0
	_Level12_,                                                  // 6mA      0x80/0x80
};
unsigned char	Swing_Setting1[] = { 0x83, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x81, 0x80, 0x80, 0x80, 0x80 };
unsigned char	Swing_Setting2[] = { 0x00, 0xe0, 0xc0, 0xa0, 0x80, 0x40, 0x20, 0x00, 0x00, 0xe0, 0xc0, 0xa0, 0x80 };
unsigned char	Level = _Level7_;                                           // normal
/***********************************************************
***********************************************************/
void LT8911EX_TxSwingPreSet( void )
{
	LT8911EXB_IIC_Write_byte( 0xFF, 0x82 );
	LT8911EXB_IIC_Write_byte( 0x22, Swing_Setting1[Level] );    //lane 0 tap0
	LT8911EXB_IIC_Write_byte( 0x23, Swing_Setting2[Level] );
	LT8911EXB_IIC_Write_byte( 0x24, 0x80 );                     //lane 0 tap1
	LT8911EXB_IIC_Write_byte( 0x25, 0x00 );
	LT8911EXB_IIC_Write_byte( 0x26, Swing_Setting1[Level] );    //lane 1 tap0
	LT8911EXB_IIC_Write_byte( 0x27, Swing_Setting2[Level] );
	LT8911EXB_IIC_Write_byte( 0x28, 0x80 );                     //lane 1 tap1
	LT8911EXB_IIC_Write_byte( 0x29, 0x00 );
}
/***********************************************************
***********************************************************/
void PCR_Status( void )                                         // for debug
{
#ifdef _lt8911_debug_
	unsigned char reg;
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );
	reg = LT8911EXB_IIC_Read_byte( 0x87 );
	DEBUG((EFI_D_ERROR, "Reg0xD087 = 0x%x\n",reg));
	if( reg & 0x10 )
	{
		DEBUG((EFI_D_ERROR, "PCR Clock stable" ));
	}else
	{
		DEBUG((EFI_D_ERROR,  "PCR Clock unstable" ));
	}
#endif
}
void LT8911_MainLoop( void )
{
	unsigned short int reg, H_act, V_act;
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	if( ScrambleMode )
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x82 ); //video check from mipi
	}else
	{
		LT8911EXB_IIC_Write_byte( 0xa1, 0x02 );
	}
	LT8911EXB_IIC_Write_byte( 0xff, 0x81 );     //video check rst
	LT8911EXB_IIC_Write_byte( 0x09, 0x7d );
	LT8911EXB_IIC_Write_byte( 0x09, 0xfd );
	Delay_ms( 50 );
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );
	reg	   = LT8911EXB_IIC_Read_byte( 0x82 );
	reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x83 );
	H_act  = reg / 3;
#ifdef _lt8911_debug_
	DEBUG((EFI_D_ERROR, "Hact(word counter) = 0x%x\n", H_act)); // H active = word counter / 3
#endif
	reg	   = LT8911EXB_IIC_Read_byte( 0x85 );
	V_act  = reg * 256 + LT8911EXB_IIC_Read_byte( 0x86 );
#ifdef _lt8911_debug_
	DEBUG((EFI_D_ERROR, "Vact = 0x%x\n", V_act));
#endif
	LT8911EXB_IIC_Write_byte( 0xff, 0x85 );
	reg	   = LT8911EXB_IIC_Read_byte( 0x76 );
	reg	   = reg * 256 + LT8911EXB_IIC_Read_byte( 0x77 );
#ifdef _lt8911_debug_
	DEBUG((EFI_D_ERROR, "video check: Vtotal = 0x%x\n", reg ));
#endif
	if( ( reg > ( MIPI_Timing[vtotal] - 5 ) ) && ( reg < ( MIPI_Timing[vtotal] + 5 ) ) )
	{
		if( !flag_mipi_on )
		{
			LT8911EXB_IIC_Write_byte( 0xff, 0x81 ); //PCR reset
			LT8911EXB_IIC_Write_byte( 0x03, 0x7b );
			LT8911EXB_IIC_Write_byte( 0x03, 0xff );
			LT8911EXB_IIC_Write_byte( 0xff, 0xa8 );
			LT8911EXB_IIC_Write_byte( 0x2d, 0x88 );
			flag_mipi_on = 1;
#ifdef _lt8911_debug_
			DEBUG((EFI_D_ERROR, "PCR reset" ));
#endif
		}
	}else
	{
		LT8911EXB_IIC_Write_byte( 0xff, 0xa8 );
		LT8911EXB_IIC_Write_byte( 0x2d, 0x8c ); //edp output idle pattern;
		flag_mipi_on = 0;
	}
#ifdef _lt8911_debug_
	LT8911EXB_IIC_Write_byte( 0xff, 0xd0 );
	reg = LT8911EXB_IIC_Read_byte( 0x87 );
	DEBUG((EFI_D_ERROR, "Reg0xD087 =  0x%x\n", reg ));
	if( reg & 0x10 )
	{
		DEBUG((EFI_D_ERROR, "PCR Clock stable" ));
	}else
	{
		DEBUG((EFI_D_ERROR,  "PCR Clock unstable" ));
	}
#endif
}
/***********************************************************/
void LT8911EXB_LinkTrainResultCheck( void )
{
#ifdef _link_train_enable_
	unsigned char	i;
	unsigned char	val;
	LT8911EXB_IIC_Write_byte( 0xff, 0xac );
	for( i = 0; i < 10; i++ )
	{
		val = LT8911EXB_IIC_Read_byte( 0x82 );
		if( val & 0x20 )
		{
			if( ( val & 0x1f ) == 0x1e )
			{
				DEBUG((EFI_D_ERROR, "edp link train successed: 0x%x\n", val ));
			}else
			{
				DEBUG((EFI_D_ERROR, "edp link train failed: 0x%x\n", val ));
				LT8911EXB_IIC_Write_byte( 0xff, 0xac );
				LT8911EXB_IIC_Write_byte( 0x00, 0x00 );
				LT8911EXB_IIC_Write_byte( 0x01, 0x0a );
				LT8911EXB_IIC_Write_byte( 0x14, 0x80 );
				LT8911EXB_IIC_Write_byte( 0x14, 0x81 );
				Delay_ms( 50 );
				LT8911EXB_IIC_Write_byte( 0x14, 0x84 );
				Delay_ms( 50 );
				LT8911EXB_IIC_Write_byte( 0x14, 0xc0 );
			}
#ifdef _lt8911_debug_
			val = LT8911EXB_IIC_Read_byte( 0x83 );
			DEBUG((EFI_D_ERROR, "panel link rate: 0x%x\n", val ));
			val = LT8911EXB_IIC_Read_byte( 0x84 );
			DEBUG((EFI_D_ERROR, "panel link count: 0x%x\n", val ));
#endif
			return;
		}else
		{
			Delay_ms( 100 );
		}
	}
#endif
}
//----------------------------------------
void lt8911_init( void )
{
	DEBUG((EFI_D_ERROR, " start lt8911_init\n"));
	LT8911EX_ChipID( );
	LT8911EXB_eDP_Video_cfg( );
	LT8911EXB_init( );
	LT8911EXB_read_edid();
	ScrambleMode = 1;
	LT8911EX_TxSwingPreSet( );
	LT8911EX_link_train( );
	LT8911EXB_LinkTrainResultCheck( );
	LT8911EX_link_train_result( );
	LT8911EXB_video_check( );
	PCR_Status( );
	DEBUG((EFI_D_ERROR, " end lt8911_init\n"));
}

