#include <Uefi.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include "Protocol/EFISmem.h"
#include "com_dtypes.h"
#include "Library/smem.h"
#include "smem_type.h"
#include "I2CHapticDxe.h"
#include "aw862xx.h"
/**********************************************************
 *
 *   [Haptic Ram]
 *
 *********************************************************/
#define AW862XX_RAM_BASE_ADDRH		(0x08)
#define AW862XX_RAM_BASE_ADDRL		(0x00)
#define AW862XX_RAM_MAX			(0x0C00)

#ifdef AW862XX_MOTOR_170HZ
static int aw862xx_ram_len = 76;
#else
static int aw862xx_ram_len = 56;
#endif

#ifdef AW862XX_MOTOR_170HZ
static unsigned char aw862xx_ram_data[AW862XX_RAM_MAX] = { /* 170HZ */
0x85, 0x08, 0x05, 0x08, 0x4b, 0x00, 0x04, 0x08, 0x0d, 0x11, 0x15, 0x19, 0x1d, 0x20, 0x23, 0x26,
0x29, 0x2b, 0x2d, 0x2f, 0x30, 0x31, 0x31, 0x31, 0x31, 0x30, 0x2f, 0x2e, 0x2c, 0x2a, 0x27, 0x24,
0x21, 0x1e, 0x1a, 0x16, 0x12, 0x0e, 0x0a, 0x05, 0x01, 0xfd, 0xf9, 0xf5, 0xf0, 0xec, 0xe8, 0xe4,
0xe1, 0xde, 0xda, 0xd8, 0xd5, 0xd3, 0xd2, 0xd0, 0xcf, 0xcf, 0xcf, 0xcf, 0xcf, 0xd0, 0xd2, 0xd3,
0xd6, 0xd8, 0xdb, 0xde, 0xe1, 0xe5, 0xe9, 0xed, 0xf1, 0xf5, 0xf9, 0xfe,
};
#else
static unsigned char aw862xx_ram_data[AW862XX_RAM_MAX] = { /* 235HZ */
0x55, 0x08, 0x05, 0x08, 0x37, 0x00, 0x0f, 0x1e, 0x2d, 0x3c, 0x49, 0x55, 0x60, 0x69, 0x71, 0x77,
0x7c, 0x7e, 0x7e, 0x7d, 0x7a, 0x75, 0x6e, 0x65, 0x5b, 0x4f, 0x43, 0x35, 0x26, 0x17, 0x08, 0xf9,
0xea, 0xdb, 0xcc, 0xbe, 0xb1, 0xa6, 0x9c, 0x93, 0x8c, 0x87, 0x83, 0x82, 0x82, 0x84, 0x88, 0x8e,
0x96, 0x9f, 0xaa, 0xb6, 0xc4, 0xd2, 0xe1, 0xf0,
};
#endif

static struct aw862xx aw862xx;

static struct aw862xx_dts_info aw862xx_dts_info = {
	.aw862xx_f0_ref = 2350,
	.aw862xx_f0_cali_percent = 7,
	.aw862xx_cont_drv1_lvl = 0x7F,
	.aw862xx_cont_brk_time = 0x06,
	.aw862xx_cont_brk_gain = 0x08,
	.aw862xx_cont_drv1_time = 0x04,
	.aw862xx_cont_drv2_time = 0x14,
	.aw862xx_cont_track_margin = 0x0F,
	.aw862xx_lra_vrms = 1000, /* Motor rated voltage, mV */
	.aw862xx_d2s_gain = 0x05,
};

static int aw862xx_set_wav_seq(unsigned char index)
{
	int ret = 0;

	ret = haptic_nv_i2c_write(AW862XX_REG_WAVCFG1, index);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set %d wave failed\n", __func__, index));
	return ret;
}

static int aw862xx_set_wav_loop(unsigned char loop)
{
	int ret = 0;

/*	ret = haptic_nv_i2c_write_bits(AW862XX_REG_WAVCFG9,
				       AW862XX_BIT_WAVCFG9_SEQ1LOOP_MASK,
				       (loop << 4));*/
	ret = haptic_nv_i2c_write(AW862XX_REG_WAVCFG9, (loop << 4));
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set wave loop failed\n", __func__));
	return ret;
}

static int aw862xx_set_wav_gain(unsigned char gain)
{
	int ret = 0;

	ret = haptic_nv_i2c_write(AW862XX_REG_PLAYCFG2, gain);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set wave gain %d failed\n", __func__, gain));
	return ret;
}

static void aw862xx_auto_brk_config(unsigned char flag)
{
	if (flag) {
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
					 AW862XX_BIT_PLAYCFG3_BRK_EN_MASK,
					 AW862XX_BIT_PLAYCFG3_BRK_ENABLE);
	} else {
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
					 AW862XX_BIT_PLAYCFG3_BRK_EN_MASK,
					 AW862XX_BIT_PLAYCFG3_BRK_DISABLE);
	}
}

static int aw862xx_set_ram_mode(void)
{
	int ret = 0;

	aw862xx_auto_brk_config(FALSE);
	ret = haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL2,
			       AW862XX_BIT_SYSCTRL2_WAVDAT_MODE_MASK,
			       AW862XX_BIT_SYSCTRL2_RATE_12K);
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a set waveform data upsample rate failed\n", __func__));
		return ret;
	}
	ret = haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				AW862XX_BIT_PLAYCFG3_PLAY_MODE_RAM);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a set ram mode failed\n", __func__));
	return ret;
}

static int aw862xx_play_go(void)
{
	int ret = 0;

/*	ret = haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG4,
			       AW862XX_BIT_PLAYCFG4_GO_MASK,
			       AW862XX_BIT_PLAYCFG4_GO_ON);*/
	ret = haptic_nv_i2c_write(AW862XX_REG_PLAYCFG4, 0x01);
	if (ret)
		DEBUG((EFI_D_ERROR, "%a play go failed\n", __func__));
	return ret;
}

static int aw862xx_raminit(unsigned char flag)
{
	int ret = 0;

	if (flag == 1) {
		ret = haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL1,
				AW862XX_BIT_SYSCTRL1_RAMINIT_MASK,
				AW862XX_BIT_SYSCTRL1_RAMINIT_ON);
		gBS->Stall(500);
	} else {
		ret = haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL1,
				AW862XX_BIT_SYSCTRL1_RAMINIT_MASK,
				AW862XX_BIT_SYSCTRL1_RAMINIT_OFF);
	}
	return ret;
}

static int aw862xx_sram_size(int size_flag)
{
	if (size_flag == AW862XX_HAPTIC_SRAM_2K) {
		haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_2K_MASK,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_2K_EN);
		haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_1K_MASK,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_1K_DIS);
	} else if (size_flag == AW862XX_HAPTIC_SRAM_1K) {
		haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_2K_MASK,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_2K_DIS);
		haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_1K_MASK,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_1K_EN);
	} else if (size_flag == AW862XX_HAPTIC_SRAM_3K) {
		haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_1K_MASK,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_1K_EN);
		haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_2K_MASK,
				       AW862XX_BIT_RTPCFG1_SRAM_SIZE_2K_EN);
	}
	return 0;
}

static int aw862xx_write_ram_data(void)
{
	int ret = 0;
	int i = 0;

	for (i = 0; i < aw862xx_ram_len; i++) {
		ret = haptic_nv_i2c_write(AW862XX_REG_RAMDATA, aw862xx_ram_data[i]);
		if (ret)
			return ret;
	}
	return ret;
}

static int aw862xx_set_base_addr(void)
{
	int ret = 0;

	/* default 3k SRAM */
	aw862xx_sram_size(AW862XX_HAPTIC_SRAM_3K);

	/* RAM Base Addr */
	 /*ADDRH*/
	ret = haptic_nv_i2c_write_bits(AW862XX_REG_RTPCFG1,
			AW862XX_BIT_RTPCFG1_ADDRH_MASK,
			AW862XX_RAM_BASE_ADDRH);
	if (ret)
		return ret;
	/*ADDRL*/
	ret = haptic_nv_i2c_write(AW862XX_REG_RTPCFG2,
			AW862XX_RAM_BASE_ADDRL);
	if (ret)
		return ret;
	/* ram */
	ret = haptic_nv_i2c_write_bits(AW862XX_REG_RAMADDRH,
				AW862XX_BIT_RAMADDRH_MASK,
				AW862XX_RAM_BASE_ADDRH);
	if (ret)
		return ret;
	ret = haptic_nv_i2c_write(AW862XX_REG_RAMADDRL,
			AW862XX_RAM_BASE_ADDRL);
	return ret;
}

static int aw862xx_haptic_stop(void)
{
	unsigned char cnt = 40;
	unsigned char reg_val = 0;
	unsigned char force_flag = 1;
	int ret = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	aw862xx_raminit(TRUE);
	ret = haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3, AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				 AW862XX_BIT_PLAYCFG3_PLAY_MODE_STOP);
	if (ret)
		return ret;
	ret = haptic_nv_i2c_write(AW862XX_REG_PLAYCFG4, AW862XX_BIT_PLAYCFG4_GO_OFF);
	if (ret)
		return ret;
	aw862xx_raminit(FALSE);
	while (cnt) {
		ret = haptic_nv_i2c_read(AW862XX_REG_GLBRD5, &reg_val);
		if (ret)
			return ret;
		if ((reg_val & 0x0f) == AW862XX_BIT_GLBRD5_STATE_STANDBY
		    || (reg_val & 0x0f) == AW862XX_BIT_GLBRD5_STATE_I2S_GO) {
			cnt = 0;
			force_flag = 0;
			DEBUG((EFI_D_ERROR, "%a entered standby! glb_state=0x%02X\n", __func__, reg_val));
		} else {
			cnt--;
			DEBUG((EFI_D_ERROR, "%a wait for standby, glb_state=0x%02X\n", __func__, reg_val));
		}
		gBS->Stall(2000);
	}

	if (force_flag) {
		DEBUG((EFI_D_ERROR, "%a force to enter standby mode!\n", __func__));
		ret = haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL2,
				       AW862XX_BIT_SYSCTRL2_STANDBY_MASK,
				       AW862XX_BIT_SYSCTRL2_STANDBY_ON);
		if (ret)
			return ret;
		ret = haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL2,
				       AW862XX_BIT_SYSCTRL2_STANDBY_MASK,
				       AW862XX_BIT_SYSCTRL2_STANDBY_OFF);
		if (ret)
			return ret;
	}
	return ret;
}

static int aw862xx_haptic_play_mode(unsigned char play_mode)
{
	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	switch (play_mode) {
	case AW862XX_HAPTIC_STANDBY_MODE:
		DEBUG((EFI_D_ERROR, "%a enter standby mode\n", __func__));
		aw862xx.play_mode = AW862XX_HAPTIC_STANDBY_MODE;
		aw862xx_haptic_stop();
		break;
	case AW862XX_HAPTIC_RAM_MODE:
		DEBUG((EFI_D_ERROR, "%a enter ram mode\n", __func__));
		aw862xx.play_mode = AW862XX_HAPTIC_RAM_MODE;
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_RAM);
		break;
	case AW862XX_HAPTIC_RAM_LOOP_MODE:
		DEBUG((EFI_D_ERROR, "%a enter ram loop mode\n", __func__));
		aw862xx.play_mode = AW862XX_HAPTIC_RAM_LOOP_MODE;
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_RAM);
		break;
	case AW862XX_HAPTIC_RTP_MODE:
		DEBUG((EFI_D_ERROR, "%a enter rtp mode\n", __func__));
		aw862xx.play_mode = AW862XX_HAPTIC_RTP_MODE;
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_RTP);
		break;
	case AW862XX_HAPTIC_TRIG_MODE:
		DEBUG((EFI_D_ERROR, "%a enter trig mode\n", __func__));
		aw862xx.play_mode = AW862XX_HAPTIC_TRIG_MODE;
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_RAM);
		break;
	case AW862XX_HAPTIC_CONT_MODE:
		DEBUG((EFI_D_ERROR, "%a enter cont mode\n", __func__));
		aw862xx.play_mode = AW862XX_HAPTIC_CONT_MODE;
		haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_MASK,
				       AW862XX_BIT_PLAYCFG3_PLAY_MODE_CONT);
		break;
	default:
		DEBUG((EFI_D_ERROR, "%a play mode %d error\n", __func__, play_mode));
		break;
	}
	return 0;
}

static void aw862xx_haptic_set_pwm_12K(void)
{
	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL2,
				AW862XX_BIT_SYSCTRL2_WAVDAT_MODE_MASK,
				AW862XX_BIT_SYSCTRL2_RATE_12K);
}

static int aw862xx_haptic_swicth_motor_protect_config(void)
{
	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	haptic_nv_i2c_write_bits(AW862XX_REG_PWMCFG1,
				 AW862XX_BIT_PWMCFG1_PRC_EN_MASK,
				 AW862XX_BIT_PWMCFG1_PRC_DISABLE);
	haptic_nv_i2c_write_bits(AW862XX_REG_PWMCFG3,
				 AW862XX_BIT_PWMCFG3_PR_EN_MASK,
				 AW862XX_BIT_PWMCFG3_PR_ENABLE);
	return 0;
}

static int aw862xx_haptic_vbat_mode_config(unsigned char flag)
{
	unsigned char val = 0;

	if (flag == AW862XX_HAPTIC_CONT_VBAT_HW_ADJUST_MODE) {
		val = AW862XX_BIT_GLBCFG2_START_DLY_250US;
		haptic_nv_i2c_write(AW862XX_REG_GLBCFG2, val);
		haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL1,
					 AW862XX_BIT_SYSCTRL1_VBAT_MODE_MASK,
					 AW862XX_BIT_SYSCTRL1_VBAT_MODE_HW);
	} else {
		haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL1,
					 AW862XX_BIT_SYSCTRL1_VBAT_MODE_MASK,
					 AW862XX_BIT_SYSCTRL1_VBAT_MODE_SW);
	}
	return 0;
}

static int aw862xx_misc_para_init(void)
{
	aw862xx_haptic_play_mode(AW862XX_HAPTIC_STANDBY_MODE);
	aw862xx_auto_brk_config(FALSE);
	aw862xx_haptic_set_pwm_12K();

	aw862xx.cont_drv1_lvl = aw862xx_dts_info.aw862xx_cont_drv1_lvl;
	aw862xx.cont_drv2_lvl = aw862xx_dts_info.aw862xx_cont_drv2_lvl;
	aw862xx.cont_drv1_time = aw862xx_dts_info.aw862xx_cont_drv1_time;
	aw862xx.cont_drv2_time = aw862xx_dts_info.aw862xx_cont_drv2_time;
	aw862xx.cont_brk_time = aw862xx_dts_info.aw862xx_cont_brk_time;

	haptic_nv_i2c_write_bits(AW862XX_REG_TRGCFG8,
				       AW862XX_BIT_TRGCFG8_TRG_TRIG1_MODE_MASK,
				       AW862XX_BIT_TRGCFG8_TRIG1);
	haptic_nv_i2c_write_bits(AW862XX_REG_ANACFG8,
					AW862XX_BIT_ANACFG8_TRTF_CTRL_HDRV_MASK,
					AW862XX_BIT_ANACFG8_TRTF_CTRL_HDRV);

	/* cont_brk_time */
	haptic_nv_i2c_write(AW862XX_REG_CONTCFG10, aw862xx.cont_brk_time);


	/* cont_brk_gain */
	haptic_nv_i2c_write_bits(AW862XX_REG_CONTCFG5,
				AW862XX_BIT_CONTCFG5_BRK_GAIN_MASK,
				aw862xx_dts_info.aw862xx_cont_brk_gain);
	/* set motor protect */
	aw862xx_haptic_swicth_motor_protect_config();
	aw862xx_haptic_vbat_mode_config(AW862XX_HAPTIC_CONT_VBAT_HW_ADJUST_MODE);

	aw862xx_dts_info.aw862xx_cont_drv2_lvl = AW862XX_DRV2_LVL_FORMULA(aw862xx_dts_info.aw862xx_f0_ref,
									  aw862xx_dts_info.aw862xx_lra_vrms);
	DEBUG((EFI_D_ERROR, "%a lra_vrms=%d, cont_drv2_lvl=0x%02X\n",
	       __func__, aw862xx_dts_info.aw862xx_lra_vrms,
	       aw862xx_dts_info.aw862xx_cont_drv2_lvl));
	if (aw862xx_dts_info.aw862xx_cont_drv2_lvl > AW862XX_DRV2_LVL_MAX) {
		DEBUG((EFI_D_ERROR, "%a cont_drv2_lvl[0x%02X] is error, restore max vale[0x%02X]\n",
		       __func__, aw862xx_dts_info.aw862xx_cont_drv2_lvl,
		       AW862XX_DRV2_LVL_MAX));
		aw862xx_dts_info.aw862xx_cont_drv2_lvl = AW862XX_DRV2_LVL_MAX;
	}
	return 0;
}

static int aw862xx_haptic_read_lra_f0(void)
{
	unsigned char reg_val = 0;
	unsigned int f0_reg = 0;
	unsigned long f0_tmp = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	/* F_LRA_F0_H */
	haptic_nv_i2c_read(AW862XX_REG_CONTRD14, &reg_val);
	f0_reg = (f0_reg | reg_val) << 8;
	/* F_LRA_F0_L */
	haptic_nv_i2c_read(AW862XX_REG_CONTRD15, &reg_val);
	f0_reg |= (reg_val << 0);
	if (!f0_reg) {
		DEBUG((EFI_D_ERROR, "%a didn't get lra f0 because f0_reg value is 0!\n", __func__));
		aw862xx.f0 = 0;
		return -1;
	}
	f0_tmp = 384000 * 10 / f0_reg;
	aw862xx.f0 = (unsigned int)f0_tmp;
	DEBUG((EFI_D_ERROR, "%a lra_f0=%d\n", __func__, aw862xx.f0));
	return 0;
}

static int aw862xx_haptic_cont_get_f0(void)
{
	int ret = 0;
	int drv_width = 0;
	unsigned char reg_val = 0;
	unsigned int cnt = 200;
	unsigned char get_f0_flag = FALSE;
	unsigned char brk_en_temp = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	aw862xx.f0 = aw862xx_dts_info.aw862xx_f0_ref;
	/* enter standby mode */
	aw862xx_haptic_stop();
	/* config dts d2s_gain */
	haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL7, AW862XX_BIT_SYSCTRL7_D2S_GAIN_MASK,
				 aw862xx_dts_info.aw862xx_d2s_gain);
	/* f0 calibrate work mode */
	aw862xx_haptic_play_mode(AW862XX_HAPTIC_CONT_MODE);
	/* enable f0 detect */
	haptic_nv_i2c_write_bits(AW862XX_REG_CONTCFG1,
			       AW862XX_BIT_CONTCFG1_EN_F0_DET_MASK,
			       AW862XX_BIT_CONTCFG1_F0_DET_ENABLE);
	/* cont config */
	haptic_nv_i2c_write_bits(AW862XX_REG_CONTCFG6,
				 AW862XX_BIT_CONTCFG6_TRACK_EN_MASK,
				 AW862XX_BIT_CONTCFG6_TRACK_ENABLE);
	/* enable auto brake */
	haptic_nv_i2c_read(AW862XX_REG_PLAYCFG3, &reg_val);
	brk_en_temp = 0x04 & reg_val;
	haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
			       AW862XX_BIT_PLAYCFG3_BRK_EN_MASK,
			       AW862XX_BIT_PLAYCFG3_BRK_ENABLE);
	/* f0 driver level */
	haptic_nv_i2c_write_bits(AW862XX_REG_CONTCFG6,
			       AW862XX_BIT_CONTCFG6_DRV1_LVL_MASK,
			       aw862xx_dts_info.aw862xx_cont_drv1_lvl);
	haptic_nv_i2c_write(AW862XX_REG_CONTCFG7,
			    aw862xx_dts_info.aw862xx_cont_drv2_lvl);
	/* DRV1_TIME */
	haptic_nv_i2c_write(AW862XX_REG_CONTCFG8,
			  aw862xx_dts_info.aw862xx_cont_drv1_time);
	/* DRV2_TIME */
	haptic_nv_i2c_write(AW862XX_REG_CONTCFG9,
			  aw862xx_dts_info.aw862xx_cont_drv2_time);
	/* TRACK_MARGIN */
	haptic_nv_i2c_write(AW862XX_REG_CONTCFG11,
			    aw862xx_dts_info.aw862xx_cont_track_margin);
	/* DRV_WIDTH */
	if (!aw862xx_dts_info.aw862xx_f0_ref)
		return -1;
	drv_width = AW862XX_DRV_WIDTH_FORMULA(aw862xx_dts_info.aw862xx_f0_ref,
					      aw862xx_dts_info.aw862xx_cont_track_margin,
					      aw862xx_dts_info.aw862xx_cont_brk_gain);
	if (drv_width < AW_DRV_WIDTH_MIN)
		drv_width = AW_DRV_WIDTH_MIN;
	if (drv_width > AW_DRV_WIDTH_MAX)
		drv_width = AW_DRV_WIDTH_MAX;
	reg_val = (unsigned char)drv_width;
	DEBUG((EFI_D_ERROR, "%a cont_drv_width=0x%02X\n", __func__, reg_val));
	haptic_nv_i2c_write(AW862XX_REG_CONTCFG3, reg_val);
	/* cont play go */
	aw862xx_play_go();
	gBS->Stall(20000);
	while (cnt) {
		haptic_nv_i2c_read(AW862XX_REG_GLBRD5, &reg_val);
		if ((reg_val & 0x0f) == 0x00) {
			cnt = 0;
			get_f0_flag = TRUE;
			DEBUG((EFI_D_ERROR, "%a entered standby mode! glb_state=0x%02X\n",
			       __func__, reg_val));
		} else {
			cnt--;
			DEBUG((EFI_D_ERROR, "%a waitting for standby, glb_state=0x%02X\n",
			      __func__, reg_val));
		}
		gBS->Stall(10000);
	}
	if (get_f0_flag)
		aw862xx_haptic_read_lra_f0();
	else
		DEBUG((EFI_D_ERROR, "%a enter standby mode failed, stop reading f0!\n", __func__));
	/* restore default config */
	haptic_nv_i2c_write_bits(AW862XX_REG_CONTCFG1,
				AW862XX_BIT_CONTCFG1_EN_F0_DET_MASK,
				AW862XX_BIT_CONTCFG1_F0_DET_DISABLE);
	/* recover auto break config */
	haptic_nv_i2c_write_bits(AW862XX_REG_PLAYCFG3,
				AW862XX_BIT_PLAYCFG3_BRK_EN_MASK,
				brk_en_temp);
	return ret;
}

static void aw862xx_haptic_upload_lra(unsigned int flag)
{
	switch (flag) {
	case AW862XX_WRITE_ZERO:
		DEBUG((EFI_D_ERROR, "%a write zero to trim_lra!\n", __func__));
		haptic_nv_i2c_write_bits(AW862XX_REG_TRIMCFG3,
				       AW862XX_BIT_TRIMCFG3_TRIM_LRA_MASK,
				       0x00);
		break;
	case AW862XX_F0_CALI:
		DEBUG((EFI_D_ERROR, "%a write f0_cali_data to trim_lra = 0x%02X\n",
			__func__, aw862xx.f0_cali_data));
		haptic_nv_i2c_write_bits(AW862XX_REG_TRIMCFG3,
				       AW862XX_BIT_TRIMCFG3_TRIM_LRA_MASK,
				       (char)aw862xx.f0_cali_data);
		break;
	case AW862XX_OSC_CALI:
		DEBUG((EFI_D_ERROR, "%a write osc_cali_data to trim_lra = 0x%02X\n",
		      __func__, aw862xx.osc_cali_data));
		haptic_nv_i2c_write_bits(AW862XX_REG_TRIMCFG3,
				       AW862XX_BIT_TRIMCFG3_TRIM_LRA_MASK,
				       (char)aw862xx.osc_cali_data);
		break;
	default:
		break;
	}
}

static int aw862xx_haptic_f0_calibration(void)
{
	int ret = 0;
	unsigned char reg_val = 0;
	unsigned int f0_limit = 0;
	char f0_cali_lra = 0;
	int f0_cali_step = 0;
	unsigned int f0_cali_min = aw862xx_dts_info.aw862xx_f0_ref *
				(100 - aw862xx_dts_info.aw862xx_f0_cali_percent) / 100;
	unsigned int f0_cali_max =  aw862xx_dts_info.aw862xx_f0_ref *
				(100 + aw862xx_dts_info.aw862xx_f0_cali_percent) / 100;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	aw862xx_haptic_upload_lra(AW862XX_WRITE_ZERO);
	if (aw862xx_haptic_cont_get_f0()) {
		DEBUG((EFI_D_ERROR, "%a get f0 error, user defafult f0\n", __func__));
	} else {
		/* max and min limit */
		f0_limit = aw862xx.f0;
		DEBUG((EFI_D_ERROR, "%a f0_ref = %d, f0_cali_min = %d, f0_cali_max = %d, f0 = %d\n",
			  __func__, aw862xx_dts_info.aw862xx_f0_ref,
			  f0_cali_min, f0_cali_max, aw862xx.f0));

		if (aw862xx.f0 < f0_cali_min) {
			DEBUG((EFI_D_ERROR, "I2CHapticDxe: f0 is too small, f0 = %d\n", aw862xx.f0));
#ifdef AW_MAXIMUM_F0_CALI_DATA
			aw862xx.f0_cali_data = AW_F0_CALI_DATA_MIN;
			aw862xx_haptic_upload_lra(AW862XX_F0_CALI);
#endif
			return -1;
		}

		if (aw862xx.f0 > f0_cali_max) {
			DEBUG((EFI_D_ERROR, "I2CHapticDxe: f0 is too large, f0 = %d\n", aw862xx.f0));
#ifdef AW_MAXIMUM_F0_CALI_DATA
			aw862xx.f0_cali_data = AW_F0_CALI_DATA_MAX;
			aw862xx_haptic_upload_lra(AW862XX_F0_CALI);
#endif
			return -1;
		}

		DEBUG((EFI_D_ERROR, "%a f0_limit = %d\n", __func__, (int)f0_limit));
		/* calculate cali step */
		f0_cali_step = 100000 * ((int)f0_limit -
					 (int)aw862xx_dts_info.aw862xx_f0_ref) /
		    ((int)aw862xx_dts_info.aw862xx_f0_ref * 24);
		DEBUG((EFI_D_ERROR, "%a f0_cali_step = %d\n", __func__, f0_cali_step));
		if (f0_cali_step >= 0) {	/*f0_cali_step >= 0 */
			if (f0_cali_step % 10 >= 5)
				f0_cali_step = 32 + (f0_cali_step / 10 + 1);
			else
				f0_cali_step = 32 + f0_cali_step / 10;
		} else {	/* f0_cali_step < 0 */
			if (f0_cali_step % 10 <= -5)
				f0_cali_step = 32 + (f0_cali_step / 10 - 1);
			else
				f0_cali_step = 32 + f0_cali_step / 10;
		}
		if (f0_cali_step > 31)
			f0_cali_lra = (char)f0_cali_step - 32;
		else
			f0_cali_lra = (char)f0_cali_step + 32;
		/* update cali step */
		aw862xx.f0_cali_data = (int)f0_cali_lra;
		aw862xx_haptic_upload_lra(AW862XX_F0_CALI);

		haptic_nv_i2c_read(AW862XX_REG_TRIMCFG3, &reg_val);

		DEBUG((EFI_D_ERROR, "%a final trim_lra=0x%02x\n", __func__, reg_val));
	}
	/* restore standby work mode */
	aw862xx_haptic_stop();
	return ret;
}

static int aw862xx_select_d2s_gain(uint8_t reg)
{
	int d2s_gain = 0;

	switch (reg) {
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_1:
		d2s_gain = 1;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_2:
		d2s_gain = 2;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_4:
		d2s_gain = 4;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_5:
		d2s_gain = 5;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_8:
		d2s_gain = 8;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_10:
		d2s_gain = 10;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_20:
		d2s_gain = 20;
		break;
	case AW862XX_BIT_SYSCTRL7_D2S_GAIN_40:
		d2s_gain = 40;
		break;
	default:
		d2s_gain = -1;
		break;
	}

	return d2s_gain;
}

static int aw862xx_offset_cali(void)
{
	uint8_t reg_val[2] = {0};
	int os_code = 0;
	int d2s_gain = 0;

	/* d2s_gain */
	haptic_nv_i2c_write_bits(AW862XX_REG_SYSCTRL7,
				 AW862XX_BIT_SYSCTRL7_D2S_GAIN_MASK,
				 aw862xx_dts_info.aw862xx_d2s_gain);
	d2s_gain = aw862xx_select_d2s_gain(aw862xx_dts_info.aw862xx_d2s_gain);
	if (d2s_gain <= 0) {
		DEBUG((EFI_D_ERROR, "%a d2s_gain is error\n", __func__));
		return -1;
	}
 	aw862xx_raminit(TRUE);
	haptic_nv_i2c_write_bits(AW862XX_REG_DETCFG1, AW862XX_BIT_DETCFG1_RL_OS_MASK,
				 AW862XX_BIT_DETCFG1_OS);
	haptic_nv_i2c_write_bits(AW862XX_REG_DETCFG2, AW862XX_BIT_DETCFG2_DIAG_GO_MASK,
 				 AW862XX_BIT_DETCFG2_DIAG_GO_ON);

	gBS->Stall(3000);
	haptic_nv_i2c_read(AW862XX_REG_DET_OS, &reg_val[0]);
	haptic_nv_i2c_read(AW862XX_REG_DET_LO, &reg_val[1]);
 	aw862xx_raminit(FALSE);
	os_code = (reg_val[1] & (~AW862XX_BIT_DET_LO_OS_MASK)) >> 2;
	os_code = (reg_val[0] << 2) | os_code;
	os_code = AW862XX_OS_FORMULA(os_code, d2s_gain);
	DEBUG((EFI_D_ERROR, "%a os_code is %d mV\n", __func__, os_code));
	if (os_code > 15 || os_code < -15)
		return -1;

 	return 0;
}

struct aw_func aw862xx_func_list = {
	.haptic_nv_stop = aw862xx_haptic_stop,
	.haptic_nv_raminit = aw862xx_raminit,
	.haptic_nv_set_base_addr = aw862xx_set_base_addr,
	.haptic_nv_write_ram_data = aw862xx_write_ram_data,
	.haptic_nv_set_wav_seq = aw862xx_set_wav_seq,
	.haptic_nv_set_wav_loop = aw862xx_set_wav_loop,
	.haptic_nv_set_wav_gain = aw862xx_set_wav_gain,
	.haptic_nv_set_ram_mode = aw862xx_set_ram_mode,
	.haptic_nv_play_go = aw862xx_play_go,
	.haptic_nv_misc_para_init = aw862xx_misc_para_init,
	.haptic_nv_f0_calibration = aw862xx_haptic_f0_calibration,
	.haptic_nv_offset_cali = aw862xx_offset_cali,
};
