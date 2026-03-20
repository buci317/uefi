#include <Uefi.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
//#include <Library/printfLib.h>
#include <Library/DebugLib.h>
#include "Protocol/EFISmem.h"
#include "com_dtypes.h"
#include "Library/smem.h"
#include "smem_type.h"
#include "I2CHapticDxe.h"
#include "aw862x.h"

#define AW862X_RAM_BASE_ADDRH       0x08
#define AW862X_RAM_BASE_ADDRL       0x00
#define AW862X_RAM_MAX              0x2000
static int aw862x_ram_len = 515;
static unsigned char aw862x_ram_data[AW862X_RAM_MAX] = {
0x85, 0x08, 0x05, 0x0a, 0x02, 0x00, 0x07, 0x0f, 0x17, 0x1e, 0x26, 0x2d, 0x35, 0x3c, 0x42, 0x49,
0x4f, 0x55, 0x5b, 0x60, 0x65, 0x69, 0x6d, 0x71, 0x74, 0x77, 0x7a, 0x7c, 0x7d, 0x7e, 0x7e, 0x7e,
0x7e, 0x7d, 0x7c, 0x7a, 0x77, 0x75, 0x71, 0x6e, 0x6a, 0x65, 0x60, 0x5b, 0x55, 0x4f, 0x49, 0x43,
0x3c, 0x35, 0x2e, 0x26, 0x1f, 0x17, 0x10, 0x08, 0x00, 0xf9, 0xf1, 0xea, 0xe2, 0xdb, 0xd3, 0xcc,
0xc5, 0xbe, 0xb8, 0xb1, 0xab, 0xa6, 0xa0, 0x9c, 0x97, 0x93, 0x8f, 0x8c, 0x89, 0x87, 0x85, 0x83,
0x82, 0x82, 0x82, 0x82, 0x83, 0x84, 0x86, 0x88, 0x8b, 0x8e, 0x92, 0x96, 0x9b, 0x9f, 0xa5, 0xaa,
0xb0, 0xb6, 0xbd, 0xc4, 0xcb, 0xd2, 0xd9, 0xe1, 0xe8, 0xf0, 0xf8, 0x00, 0x06, 0x0e, 0x16, 0x1d,
0x25, 0x2c, 0x34, 0x3b, 0x41, 0x48, 0x4e, 0x54, 0x5a, 0x5f, 0x64, 0x69, 0x6d, 0x71, 0x74, 0x77,
0x79, 0x7b, 0x7d, 0x7e, 0x7e, 0x7e, 0x7e, 0x7d, 0x7c, 0x7a, 0x78, 0x75, 0x72, 0x6e, 0x6a, 0x66,
0x61, 0x5c, 0x56, 0x50, 0x4a, 0x44, 0x3d, 0x36, 0x2f, 0x27, 0x20, 0x18, 0x11, 0x09, 0x01, 0xfa,
0xf2, 0xeb, 0xe3, 0xdb, 0xd4, 0xcd, 0xc6, 0xbf, 0xb8, 0xb2, 0xac, 0xa6, 0xa1, 0x9c, 0x98, 0x93,
0x90, 0x8c, 0x89, 0x87, 0x85, 0x83, 0x82, 0x82, 0x82, 0x82, 0x83, 0x84, 0x86, 0x88, 0x8b, 0x8e,
0x92, 0x96, 0x9a, 0x9f, 0xa4, 0xaa, 0xaf, 0xb6, 0xbc, 0xc3, 0xca, 0xd1, 0xd8, 0xe0, 0xe7, 0xef,
0xf7, 0xff, 0x05, 0x0d, 0x15, 0x1d, 0x24, 0x2b, 0x33, 0x3a, 0x41, 0x47, 0x4d, 0x53, 0x59, 0x5f,
0x64, 0x68, 0x6c, 0x70, 0x74, 0x77, 0x79, 0x7b, 0x7d, 0x7e, 0x7e, 0x7e, 0x7e, 0x7d, 0x7c, 0x7a,
0x78, 0x75, 0x72, 0x6f, 0x6b, 0x66, 0x61, 0x5c, 0x57, 0x51, 0x4b, 0x44, 0x3e, 0x37, 0x30, 0x28,
0x21, 0x19, 0x12, 0x0a, 0x02, 0xfb, 0xf3, 0xec, 0xe4, 0xdc, 0xd5, 0xce, 0xc7, 0xc0, 0xb9, 0xb3,
0xad, 0xa7, 0xa2, 0x9d, 0x98, 0x94, 0x90, 0x8d, 0x8a, 0x87, 0x85, 0x83, 0x82, 0x82, 0x82, 0x82,
0x83, 0x84, 0x86, 0x88, 0x8a, 0x8e, 0x91, 0x95, 0x99, 0x9e, 0xa3, 0xa9, 0xaf, 0xb5, 0xbb, 0xc2,
0xc9, 0xd0, 0xd7, 0xdf, 0xe6, 0xee, 0xf6, 0xfe, 0x04, 0x0c, 0x14, 0x1c, 0x23, 0x2b, 0x32, 0x39,
0x40, 0x46, 0x4d, 0x53, 0x58, 0x5e, 0x63, 0x68, 0x6c, 0x70, 0x73, 0x76, 0x79, 0x7b, 0x7c, 0x7e,
0x7e, 0x7e, 0x7e, 0x7d, 0x7c, 0x7b, 0x78, 0x76, 0x73, 0x6f, 0x6b, 0x67, 0x62, 0x5d, 0x58, 0x52,
0x4c, 0x45, 0x3f, 0x38, 0x31, 0x29, 0x22, 0x1a, 0x13, 0x0b, 0x03, 0xfc, 0xf4, 0xed, 0xe5, 0xdd,
0xd6, 0xcf, 0xc8, 0xc1, 0xba, 0xb4, 0xae, 0xa8, 0xa2, 0x9d, 0x99, 0x94, 0x90, 0x8d, 0x8a, 0x87,
0x85, 0x84, 0x82, 0x82, 0x82, 0x82, 0x82, 0x84, 0x85, 0x88, 0x8a, 0x8d, 0x91, 0x95, 0x99, 0x9e,
0xa3, 0xa8, 0xae, 0xb4, 0xba, 0xc1, 0xc8, 0xcf, 0xd6, 0xde, 0xe5, 0xed, 0xf5, 0xfd, 0x03, 0x0b,
0x13, 0x1b, 0x22, 0x2a, 0x31, 0x38, 0x3f, 0x46, 0x4c, 0x52, 0x58, 0x5d, 0x62, 0x67, 0x6b, 0x6f,
0x73, 0x76, 0x78, 0x7b, 0x7c, 0x7d, 0x7e, 0x7e, 0x7e, 0x7e, 0x7c, 0x7b, 0x79, 0x76, 0x73, 0x70,
0x6c, 0x67, 0x63, 0x5e, 0x58, 0x52, 0x4c, 0x46, 0x3f, 0x39, 0x31, 0x2a, 0x23, 0x1b, 0x14, 0x0c,
0x04, 0xfd, 0xf5, 0xee, 0xe6, 0xde, 0xd7, 0xd0, 0xc8, 0xc2, 0xbb, 0xb5, 0xae, 0xa9, 0xa3, 0x9e,
0x99, 0x95, 0x91, 0x8d, 0x8a, 0x88, 0x86, 0x84, 0x83, 0x82, 0x82, 0x82, 0x82, 0x84, 0x85, 0x87,
0x8a, 0x8d, 0x90, 0x94, 0x98, 0x9d, 0xa2, 0xa7, 0xad, 0xb3, 0xba, 0xc0, 0xc7, 0xce, 0xd5, 0xdd,
0xe4, 0xec, 0xf4,
};


static struct aw862x aw862x;

static struct aw862x_dts_data aw862x_dts_data = {
	.aw862x_f0_pre = 1700,
	.aw862x_f0_cali_percen = 7,
	.aw862x_cont_drv_lvl = 125,
	.aw862x_cont_drv_lvl_ov = 155,
	.aw862x_cont_td = 0xF06C,
	.aw862x_cont_zc_thr = 0x08F8,
	.aw862x_cont_num_brk = 3,
	.aw862x_f0_coeff = 260, /*Don't modify it*/
	.aw862x_brake_cont_config = {
					 {1, 1, 90, 42, 20, 5, 2, 2},
					 {0, 0, 0,  0,  0,  0, 0, 0},
					 {0, 0, 0,  0,  0,  0, 0, 0}
								    },
	.aw862x_f0_trace_parameter = {0x05, 0x03, 0x02, 0x0f},
	.aw862x_bemf_config = {0x10, 0x08, 0x23, 0xf8},
	.aw862x_sw_brake = {0x2c, 0x08}, /*cont brake,other brake*/
	.aw862x_tset = 0x11,
};

static int aw862x_set_wav_seq(unsigned char index)
{
	int ret = 0;

	ret = haptic_nv_i2c_write(AW862X_REG_WAVSEQ1, index);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set %d wave failed\n", __func__, index));
	return ret;
}

static int aw862x_set_wav_loop(unsigned char loop)
{
	int ret = 0;

	ret = haptic_nv_i2c_write(AW862X_REG_WAVLOOP1, loop);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set wave loop failed\n", __func__));
	return ret;
}

static int aw862x_set_wav_gain(unsigned char gain)
{
	int ret = 0;

	ret = haptic_nv_i2c_write(AW862X_REG_DATDBG, gain);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set wave gain %d failed\n", __func__, gain));
	return ret;
}

static int aw862x_set_ram_mode(void)
{
	int ret = 0;

	ret = haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
			AW862X_BIT_SYSCTRL_PLAY_MODE_MASK,
			AW862X_BIT_SYSCTRL_PLAY_MODE_RAM);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set ram mode failed\n", __func__));
	return ret;
}

static int aw862x_play_go(void)
{
	int ret = 0;

	haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
			AW862X_BIT_SYSCTRL_WORK_MODE_MASK,
			AW862X_BIT_SYSCTRL_ACTIVE);
	haptic_nv_i2c_write_bits(AW862X_REG_GO,
			AW862X_BIT_GO_MASK,
			AW862X_BIT_GO_ENABLE);
	return ret;
}

static int aw862x_raminit(unsigned char flag)
{
	int ret = 0;

	if (flag == 1) {
		ret = haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
	AW862X_BIT_SYSCTRL_RAMINIT_MASK, AW862X_BIT_SYSCTRL_RAMINIT_EN);
		gBS->Stall(1000);
	} else {
		ret = haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
	AW862X_BIT_SYSCTRL_RAMINIT_MASK, AW862X_BIT_SYSCTRL_RAMINIT_OFF);
	}

	return ret;
}

static int aw862x_write_ram_data(void)
{
	int ret = 0;
	int i = 0;

	for (i = 0; i < aw862x_ram_len; i++) {
		ret = haptic_nv_i2c_write(AW862X_REG_RAMDATA, aw862x_ram_data[i]);
		if (ret)
			return ret;
	}

	return ret;
}

static int aw862x_set_base_addr(void)
{
	int ret = 0;

	/* RAM Base Addr */
	ret = haptic_nv_i2c_write(AW862X_REG_BASE_ADDRH,
			AW862X_RAM_BASE_ADDRH);
	if (ret)
		return ret;
	ret = haptic_nv_i2c_write(AW862X_REG_BASE_ADDRL,
			AW862X_RAM_BASE_ADDRL);
	if (ret)
		return ret;
	/* ram */
	ret = haptic_nv_i2c_write(AW862X_REG_RAMADDRH,
			AW862X_RAM_BASE_ADDRH);
	if (ret)
		return ret;
	ret = haptic_nv_i2c_write(AW862X_REG_RAMADDRL,
			AW862X_RAM_BASE_ADDRL);

	return ret;
}

static int aw862x_haptic_stop(void)
{
	int ret = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	ret = haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
	AW862X_BIT_SYSCTRL_WORK_MODE_MASK, AW862X_BIT_SYSCTRL_STANDBY);
	return ret;
}

static int aw862x_haptic_play_init(void)
{
	if (aw862x.play_mode == AW862X_HAPTIC_CONT_MODE) {
		haptic_nv_i2c_write(AW862X_REG_SW_BRAKE,
				    aw862x_dts_data.aw862x_sw_brake[0]);
	} else {
		haptic_nv_i2c_write(AW862X_REG_SW_BRAKE,
				    aw862x_dts_data.aw862x_sw_brake[1]);
	}
	return 0;
}

static void aw862x_interrupt_clear(void)
{
	unsigned char reg_val = 0;

	haptic_nv_i2c_read(AW862X_REG_SYSINT, &reg_val);
	DEBUG((EFI_D_ERROR, "%a reg SYSINT=0x%x\n", __func__, reg_val));
}

static int aw862x_haptic_active(void)
{
	aw862x_haptic_play_init();
	haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_WORK_MODE_MASK,
				AW862X_BIT_SYSCTRL_ACTIVE);
	aw862x_interrupt_clear();
	haptic_nv_i2c_write_bits(AW862X_REG_SYSINTM,
				AW862X_BIT_SYSINTM_UVLO_MASK,
				AW862X_BIT_SYSINTM_UVLO_EN);
	return 0;
}

static int aw862x_haptic_play_mode(unsigned char play_mode)
{
	switch (play_mode) {
	case AW862X_HAPTIC_STANDBY_MODE:
		DEBUG((EFI_D_ERROR, "%a enter standby mode\n", __func__));
		aw862x.play_mode = AW862X_HAPTIC_STANDBY_MODE;
		haptic_nv_i2c_write_bits(AW862X_REG_SYSINTM,
				AW862X_BIT_SYSINTM_UVLO_MASK,
				AW862X_BIT_SYSINTM_UVLO_OFF);
		haptic_nv_i2c_write_bits(AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_WORK_MODE_MASK,
				AW862X_BIT_SYSCTRL_STANDBY);
		break;
	case AW862X_HAPTIC_RAM_MODE:
		DEBUG((EFI_D_ERROR, "%a enter ram mode\n", __func__));
		aw862x.play_mode = AW862X_HAPTIC_RAM_MODE;
		haptic_nv_i2c_write_bits(
				AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_PLAY_MODE_MASK,
				AW862X_BIT_SYSCTRL_PLAY_MODE_RAM);
		aw862x_haptic_active();
		break;
	case AW862X_HAPTIC_RAM_LOOP_MODE:
		DEBUG((EFI_D_ERROR, "%a enter ram loop mode\n", __func__));
		aw862x.play_mode = AW862X_HAPTIC_RAM_LOOP_MODE;
		haptic_nv_i2c_write_bits(
				AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_PLAY_MODE_MASK,
				AW862X_BIT_SYSCTRL_PLAY_MODE_RAM);
		aw862x_haptic_active();
		break;
	case AW862X_HAPTIC_RTP_MODE:
		DEBUG((EFI_D_ERROR, "%a enter rtp mode\n", __func__));
		aw862x.play_mode = AW862X_HAPTIC_RTP_MODE;
		haptic_nv_i2c_write_bits(
				AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_PLAY_MODE_MASK,
				AW862X_BIT_SYSCTRL_PLAY_MODE_RTP);
		aw862x_haptic_active();
		break;
	case AW862X_HAPTIC_TRIG_MODE:
		DEBUG((EFI_D_ERROR, "%a enter trig mode\n", __func__));
		aw862x.play_mode = AW862X_HAPTIC_TRIG_MODE;
		haptic_nv_i2c_write_bits(
				AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_PLAY_MODE_MASK,
				AW862X_BIT_SYSCTRL_PLAY_MODE_RAM);
		aw862x_haptic_active();
		break;
	case AW862X_HAPTIC_CONT_MODE:
		DEBUG((EFI_D_ERROR, "%a enter cont mode\n", __func__));
		aw862x.play_mode = AW862X_HAPTIC_CONT_MODE;
		haptic_nv_i2c_write_bits(
				AW862X_REG_SYSCTRL,
				AW862X_BIT_SYSCTRL_PLAY_MODE_MASK,
				AW862X_BIT_SYSCTRL_PLAY_MODE_CONT);
		aw862x_haptic_active();
		break;
	default:
		DEBUG((EFI_D_ERROR, "%a play mode %d err\n", __func__, play_mode));
		break;
	}
	return 0;
}

static void aw862x_haptic_set_pwm_24K(void)
{

	haptic_nv_i2c_write_bits(AW862X_REG_PWMDBG,
				AW862X_BIT_PWMDBG_PWM_MODE_MASK,
				AW862X_BIT_PWMDBG_PWM_24K);

}

static void aw862x_haptic_swicth_motorprotect_config(void)
{
	haptic_nv_i2c_write_bits(AW862X_REG_PWMPRC,
				 AW862X_BIT_PWMPRC_PRC_EN_MASK,
				 AW862X_BIT_PWMPRC_PRC_DISABLE);
	haptic_nv_i2c_write_bits(AW862X_REG_PRLVL,
				 AW862X_BIT_PRLVL_PR_EN_MASK,
				 AW862X_BIT_PRLVL_PR_ENABLE);
}

static int aw862x_haptic_vbat_mode(unsigned char flag)
{
	if (flag == AW862X_HAPTIC_VBAT_HW_COMP_MODE) {
		haptic_nv_i2c_write_bits(AW862X_REG_ADCTEST,
				AW862X_BIT_DETCTRL_VBAT_MODE_MASK,
				AW862X_BIT_DETCTRL_VBAT_HW_COMP);
	} else {
		haptic_nv_i2c_write_bits(AW862X_REG_ADCTEST,
				AW862X_BIT_DETCTRL_VBAT_MODE_MASK,
				AW862X_BIT_DETCTRL_VBAT_SW_COMP);
	}
	return 0;
}

static int aw862x_misc_para_init(void)
{
	int ret = 0;
	unsigned char reg_flag = 0;
	unsigned char bemf_config = 0;


	ret = haptic_nv_i2c_read(AW862X_REG_EF_RDATAH, &reg_flag);
	if ((ret == 0) && ((reg_flag & 0x1) == 1))
		aw862x.chipid_flag = 1;
	else
		DEBUG((EFI_D_ERROR, "%a to read register AW862X_REG_EF_RDATAH: %d\n", __func__, ret));
	aw862x_haptic_play_mode(AW862X_HAPTIC_STANDBY_MODE);
	aw862x_haptic_set_pwm_24K();
	aw862x_haptic_swicth_motorprotect_config();
	aw862x_haptic_vbat_mode(AW862X_HAPTIC_VBAT_HW_COMP_MODE);
	/* f0 calibration config */
	aw862x.f0_pre = aw862x_dts_data.aw862x_f0_pre;
	aw862x.cont_drv_lvl = aw862x_dts_data.aw862x_cont_drv_lvl;
	aw862x.cont_drv_lvl_ov = aw862x_dts_data.aw862x_cont_drv_lvl_ov;
	aw862x.cont_td = aw862x_dts_data.aw862x_cont_td;
	aw862x.cont_zc_thr = aw862x_dts_data.aw862x_cont_zc_thr;
	aw862x.cont_num_brk = aw862x_dts_data.aw862x_cont_num_brk;
	haptic_nv_i2c_write_bits(AW862X_REG_R_SPARE, AW862X_BIT_R_SPARE_MASK,
				 AW862X_BIT_R_SPARE_ENABLE);

	/*brake*/
	haptic_nv_i2c_write(AW862X_REG_SW_BRAKE,
			    (aw862x_dts_data.aw862x_sw_brake[0]));
	haptic_nv_i2c_write(AW862X_REG_THRS_BRA_END, 0x00);
	haptic_nv_i2c_write_bits(AW862X_REG_WAVECTRL,
				 AW862X_BIT_WAVECTRL_NUM_OV_DRIVER_MASK,
				 AW862X_BIT_WAVECTRL_NUM_OV_DRIVER);
	aw862x.f0_value = 20000 / aw862x_dts_data.aw862x_f0_pre + 1;
	/* zero cross */
	haptic_nv_i2c_write(
			AW862X_REG_ZC_THRSH_H, (aw862x.cont_zc_thr>>8));
	haptic_nv_i2c_write(
			AW862X_REG_ZC_THRSH_L, (aw862x.cont_zc_thr>>0));
	haptic_nv_i2c_write(
			AW862X_REG_TSET,
			aw862x_dts_data.aw862x_tset);

	/* bemf */
	bemf_config = aw862x_dts_data.aw862x_bemf_config[0];
	haptic_nv_i2c_write(AW862X_REG_BEMF_VTHH_H, bemf_config);
	bemf_config = aw862x_dts_data.aw862x_bemf_config[1];
	haptic_nv_i2c_write(AW862X_REG_BEMF_VTHH_L, bemf_config);
	bemf_config = aw862x_dts_data.aw862x_bemf_config[2];
	haptic_nv_i2c_write(AW862X_REG_BEMF_VTHL_H, bemf_config);
	bemf_config = aw862x_dts_data.aw862x_bemf_config[3];
	haptic_nv_i2c_write(AW862X_REG_BEMF_VTHL_L, bemf_config);
	return 0;

}

static int aw862x_haptic_set_f0_preset(void)
{
	unsigned int f0_reg = 0;

	f0_reg = 1000000000/(aw862x.f0_pre*aw862x_dts_data.aw862x_f0_coeff);
	haptic_nv_i2c_write(AW862X_REG_F_PRE_H, ((f0_reg>>8)&0xff));
	haptic_nv_i2c_write(AW862X_REG_F_PRE_L, ((f0_reg>>0)&0xff));

	return 0;
}

static int aw862x_haptic_read_f0(void)
{
	unsigned char reg_val = 0;
	unsigned int f0_reg = 0;
	unsigned long f0_tmp = 0;

	haptic_nv_i2c_read(AW862X_REG_F_LRA_F0_H, &reg_val);
	f0_reg = (reg_val<<8);
	haptic_nv_i2c_read(AW862X_REG_F_LRA_F0_L, &reg_val);
	f0_reg |= (reg_val<<0);
	if (!f0_reg || !aw862x_dts_data.aw862x_f0_coeff) {
		aw862x.f0 = 0;
		DEBUG((EFI_D_ERROR, "%a get f0 failed with the value becoming 0!\n", __func__));
		return -1;
	}

	f0_tmp = 1000000000 / (f0_reg * aw862x_dts_data.aw862x_f0_coeff);
	aw862x.f0 = (unsigned int)f0_tmp;
	DEBUG((EFI_D_ERROR, "%a f0=%d\n", __func__, aw862x.f0));
	return 0;
}

static int aw862x_haptic_read_beme(void)
{
	unsigned char reg_val = 0;

	haptic_nv_i2c_read(AW862X_REG_WAIT_VOL_MP, &reg_val);
	aw862x.max_pos_beme = (reg_val<<0);
	haptic_nv_i2c_read(AW862X_REG_WAIT_VOL_MN, &reg_val);
	aw862x.max_neg_beme = (reg_val<<0);

	DEBUG((EFI_D_ERROR, "%a max_pos_beme=%d\n", __func__, aw862x.max_pos_beme));
	DEBUG((EFI_D_ERROR, "%a max_neg_beme=%d\n", __func__, aw862x.max_neg_beme));

	return 0;
}

static int aw862x_haptic_get_f0(void)
{
	int ret = 0;
	unsigned char reg_val = 0;
	unsigned char f0_pre_num = 0;
	unsigned char f0_wait_num = 0;
	unsigned char f0_repeat_num = 0;
	unsigned char f0_trace_num = 0;
	unsigned int t_f0_ms = 0;
	unsigned int t_f0_trace_ms = 0;
	unsigned int i = 0;
	unsigned int f0_cali_cnt = 50;


	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	aw862x.f0 = aw862x.f0_pre;
	/* f0 calibrate work mode */
	aw862x_haptic_stop();
	aw862x_haptic_play_mode(AW862X_HAPTIC_CONT_MODE);

	haptic_nv_i2c_write_bits(AW862X_REG_CONT_CTRL,
				AW862X_BIT_CONT_CTRL_EN_CLOSE_MASK,
				AW862X_BIT_CONT_CTRL_OPEN_PLAYBACK);
	haptic_nv_i2c_write_bits(AW862X_REG_CONT_CTRL,
				AW862X_BIT_CONT_CTRL_F0_DETECT_MASK,
				AW862X_BIT_CONT_CTRL_F0_DETECT_ENABLE);
	/* LPF */
	haptic_nv_i2c_write_bits(AW862X_REG_DATCTRL,
				AW862X_BIT_DATCTRL_FC_MASK,
				AW862X_BIT_DATCTRL_FC_1000HZ);
	haptic_nv_i2c_write_bits(AW862X_REG_DATCTRL,
				AW862X_BIT_DATCTRL_LPF_ENABLE_MASK,
				AW862X_BIT_DATCTRL_LPF_ENABLE);

	/* preset f0 */
	aw862x_haptic_set_f0_preset();
	/* f0 driver level */
	haptic_nv_i2c_write(AW862X_REG_DRV_LVL, aw862x.cont_drv_lvl);
	/* f0 trace parameter */
	if (!aw862x.f0_pre) {
		DEBUG((EFI_D_ERROR, "%a fail to get t_f0_ms\n", __func__));
		return 0;
	}

	f0_pre_num = aw862x_dts_data.aw862x_f0_trace_parameter[0];
	f0_wait_num = aw862x_dts_data.aw862x_f0_trace_parameter[1];
	f0_repeat_num = aw862x_dts_data.aw862x_f0_trace_parameter[2];
	f0_trace_num = aw862x_dts_data.aw862x_f0_trace_parameter[3];
	haptic_nv_i2c_write(AW862X_REG_NUM_F0_1,
			    (f0_pre_num<<4)|(f0_wait_num<<0));
	haptic_nv_i2c_write(AW862X_REG_NUM_F0_2, (f0_repeat_num<<0));
	haptic_nv_i2c_write(AW862X_REG_NUM_F0_3, (f0_trace_num<<0));

	/* clear aw862x interrupt */
	ret = haptic_nv_i2c_read(AW862X_REG_SYSINT, &reg_val);

	/* play go and start f0 calibration */
	aw862x_play_go();

	/* f0 trace time */
	t_f0_ms = 1000*10 / aw862x.f0_pre;
	t_f0_trace_ms = t_f0_ms * (f0_pre_num + f0_wait_num +
			(f0_trace_num + f0_wait_num) * (f0_repeat_num - 1));
	DEBUG((EFI_D_ERROR, "%a t_f0_trace_ms = %dms\n", __func__, t_f0_trace_ms));
	gBS->Stall(t_f0_trace_ms * 1000 + 500);

	for (i = 0; i < f0_cali_cnt; i++) {
		ret = haptic_nv_i2c_read(AW862X_REG_GLB_STATE, &reg_val);
		/* f0 calibrate done */
		if ((reg_val & 0x0f) == 0x00) {
			aw862x_haptic_read_f0();
			aw862x_haptic_read_beme();
			break;
		}
		gBS->Stall(10000);
		DEBUG((EFI_D_ERROR, "%a f0 cali sleep 10ms,glb_state=0x%x\n", __func__, reg_val));
	}

	if (i == f0_cali_cnt)
		ret = -1;
	else
		ret = 0;

	haptic_nv_i2c_write_bits(AW862X_REG_CONT_CTRL,
				AW862X_BIT_CONT_CTRL_EN_CLOSE_MASK,
				AW862X_BIT_CONT_CTRL_CLOSE_PLAYBACK);
	haptic_nv_i2c_write_bits(AW862X_REG_CONT_CTRL,
				AW862X_BIT_CONT_CTRL_F0_DETECT_MASK,
				AW862X_BIT_CONT_CTRL_F0_DETECT_DISABLE);

	return ret;
}

static void aw862x_haptic_upload_lra(unsigned int flag)
{
	switch (flag) {
	case AW862X_HAPTIC_F0_CALI_LRA:
		DEBUG((EFI_D_ERROR, "%a f0_cali_lra=%d\n", __func__, aw862x.f0_calib_data));
		haptic_nv_i2c_write(AW862X_REG_TRIM_LRA,
				 (char)aw862x.f0_calib_data);
		break;
	case AW862X_HAPTIC_RTP_CALI_LRA:
		DEBUG((EFI_D_ERROR, "%a rtp_cali_lra=%d\n", __func__, aw862x.lra_calib_data));
		haptic_nv_i2c_write(AW862X_REG_TRIM_LRA,
				 (char)aw862x.lra_calib_data);
		break;
	case AW862X_HAPTIC_ZERO:
		DEBUG((EFI_D_ERROR, "%a write zero to trim_lra!\n", __func__));
		haptic_nv_i2c_write(AW862X_REG_TRIM_LRA, 0);
		break;
	default:
		break;
	}
}

static int aw862x_haptic_f0_calibration(void)
{
	unsigned char reg_val = 0;
	unsigned int f0_limit = 0;
	char f0_cali_lra = 0;
	int f0_cali_step = 0;

	aw862x_haptic_upload_lra(AW862X_HAPTIC_ZERO);
	if (aw862x_haptic_get_f0()) {
		DEBUG((EFI_D_ERROR, "%a get f0 error, user defafult f0\n", __func__));
	} else {
		 /* max and min limit */
		f0_limit = aw862x.f0;
		if (aw862x.f0*100 < aw862x_dts_data.aw862x_f0_pre *
		(100-aw862x_dts_data.aw862x_f0_cali_percen)) {
			DEBUG((EFI_D_ERROR, "I2CHapticDxe: f0 is too small, f0 = %d\n", aw862x.f0));
#ifdef AW_MAXIMUM_F0_CALI_DATA
			aw862x.f0_calib_data = AW_F0_CALI_DATA_MIN;
			aw862x_haptic_upload_lra(AW862X_HAPTIC_F0_CALI_LRA);
#endif
			return -1;
		}
		if (aw862x.f0*100 > aw862x_dts_data.aw862x_f0_pre *
		(100+aw862x_dts_data.aw862x_f0_cali_percen)) {
			DEBUG((EFI_D_ERROR, "I2CHapticDxe: f0 is too large, f0 = %d\n", aw862x.f0));
#ifdef AW_MAXIMUM_F0_CALI_DATA
			aw862x.f0_calib_data = AW_F0_CALI_DATA_MAX;
			aw862x_haptic_upload_lra(AW862X_HAPTIC_F0_CALI_LRA);
#endif
			return -1;
		}
		/* calculate cali step */
		f0_cali_step =
		100000*((int)f0_limit-(int)aw862x.f0_pre)/((int)aw862x.f0_pre*25);
		if (f0_cali_step >= 0) {  /*f0_cali_step >= 0*/
			if (f0_cali_step % 10 >= 5) {
				f0_cali_step = f0_cali_step/10 + 1 +
					(aw862x.chipid_flag == 1 ? 32 : 16);
			} else {
				f0_cali_step = f0_cali_step/10 +
					(aw862x.chipid_flag == 1 ? 32 : 16);
			}
		} else { /*f0_cali_step < 0*/
			if (f0_cali_step % 10 <= -5) {
				f0_cali_step =
					(aw862x.chipid_flag == 1 ? 32 : 16) +
					(f0_cali_step/10 - 1);
			} else {
				f0_cali_step =
					(aw862x.chipid_flag == 1 ? 32 : 16) +
					f0_cali_step/10;
			}
		}
		if (aw862x.chipid_flag == 1) {
			if (f0_cali_step > 31)
				f0_cali_lra = (char)f0_cali_step - 32;
			else
				f0_cali_lra = (char)f0_cali_step + 32;
		} else {
			if (f0_cali_step < 16 ||
			(f0_cali_step > 31 && f0_cali_step < 48)) {
				f0_cali_lra = (char)f0_cali_step + 16;
			} else {
				f0_cali_lra = (char)f0_cali_step - 16;
			}
		}
		aw862x.f0_calib_data = (unsigned int)f0_cali_lra;
		/* update cali step */
		aw862x_haptic_upload_lra(AW862X_HAPTIC_F0_CALI_LRA);
		haptic_nv_i2c_read(AW862X_REG_TRIM_LRA, &reg_val);
		DEBUG((EFI_D_ERROR, "%a final trim_lra=0x%02x\n", __func__, reg_val));
	}

	aw862x_haptic_play_mode(AW862X_HAPTIC_STANDBY_MODE);
	aw862x_haptic_stop();

	return 0;
}

static int aw862x_offset_cali(void)
{
	uint8_t reg_val = 0;
	int cont = 2000;

	DEBUG((EFI_D_ERROR, "%a enter!\n", __func__));

	aw862x_raminit(TRUE);
	haptic_nv_i2c_write_bits(AW862X_REG_DETCTRL,
				 AW862X_BIT_DETCTRL_DIAG_GO_MASK,
				 AW862X_BIT_DETCTRL_DIAG_GO_ENABLE);
	while (cont) {
		haptic_nv_i2c_read(AW862X_REG_DETCTRL, &reg_val);
		if ((reg_val & 0x01) == 0 || cont == 0)
			break;
		cont--;
	}
	aw862x_raminit(FALSE);
	if (cont == 0) {
		DEBUG((EFI_D_ERROR, "%a calibration offset failed!", __func__));
		return -1;
	}

	return 0;
}

struct aw_func aw862x_func_list = {
	.haptic_nv_stop = aw862x_haptic_stop,
	.haptic_nv_raminit = aw862x_raminit,
	.haptic_nv_set_base_addr = aw862x_set_base_addr,
	.haptic_nv_write_ram_data = aw862x_write_ram_data,
	.haptic_nv_set_wav_seq = aw862x_set_wav_seq,
	.haptic_nv_set_wav_loop = aw862x_set_wav_loop,
	.haptic_nv_set_wav_gain = aw862x_set_wav_gain,
	.haptic_nv_set_ram_mode = aw862x_set_ram_mode,
	.haptic_nv_play_go = aw862x_play_go,
	.haptic_nv_misc_para_init = aw862x_misc_para_init,
	.haptic_nv_f0_calibration = aw862x_haptic_f0_calibration,
	.haptic_nv_offset_cali = aw862x_offset_cali,
};
