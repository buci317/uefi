#include <Uefi.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Protocol/EFITlmm.h>
#include <Protocol/EFII2CHaptics.h>
#include <i2c_api.h>
#include "I2CHapticDxe.h"
#include "aw862xx.h"
#include "aw862x.h"
#include "aw8623x.h"
#include "aw8624x.h"
#include "odm_features.h"

#define I2C_HAPTIC_REVISION		0x0000000000010005
#define HAPTIC_NV_UEFI_DRIVER_VERSION		("v0.1.0")

/**********************************************************
 *
 * value
 *
 *********************************************************/
static void *pI2CHandle;
static i2c_slave_config cfg;
static struct aw_func *g_aw_func;
static int g_chip_name;

/**********************************************************
 *
 * I2C Read/Write
 *
 *********************************************************/
int haptic_nv_i2c_write(unsigned char addr, unsigned char reg_data)
{
	i2c_status i2cstatus = I2C_SUCCESS;
	unsigned char wdbuf = 0;
	unsigned int bWrote = 0;
	int cnt = 0;
	int ret = -1;

	wdbuf = reg_data & 0x00ff;
	while (cnt < HAPTIC_NV_I2C_RETRIES) {
		i2cstatus = i2c_write(pI2CHandle, &cfg, addr, 1, &wdbuf, 1, &bWrote, 2500);
		if (i2cstatus != I2C_SUCCESS) {
			DEBUG((EFI_D_ERROR, "%a Write addr:0x%X data:0x%X error:%d\n",
				__func__, addr, reg_data, i2cstatus));
		} else {
			ret = 0;
			break;
		}
		cnt++;
		gBS->Stall(1000);
	}

	return ret;
}

int haptic_nv_i2c_read(unsigned char addr, unsigned char *val)
{
	unsigned int bRead = 0;
	unsigned char getdata = 0;
	i2c_status i2cstatus = I2C_SUCCESS;
	int cnt = 0;

	while (cnt < HAPTIC_NV_I2C_RETRIES) {
		i2cstatus = i2c_read(pI2CHandle, &cfg, addr, 1, &getdata, 1, &bRead, 2500);
		if (i2cstatus != I2C_SUCCESS) {
			DEBUG((EFI_D_ERROR, "%a i2c_read addr=0x%02X, cnt=%d i2cstatus=%d\n",
				__func__, addr, cnt, i2cstatus));
		} else {
			*val = getdata & 0x00ff;
			return 0;
		}
		cnt++;
		gBS->Stall(1000);
	}

	return -1;
}

int haptic_nv_i2c_write_bits(unsigned char addr, unsigned int mask, unsigned char value)
{
	int ret = 0;
	unsigned char reg_val;

	ret = haptic_nv_i2c_read(addr, &reg_val);
	if (ret)
		return ret;
	reg_val &= mask;
	reg_val |= (value & (~mask));
	ret = haptic_nv_i2c_write(addr, reg_val);
	return ret;
}

static void haptic_nv_sw_reset(void)
{
	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	haptic_nv_i2c_write(HAPTIC_NV_REG_ID, 0xAA);
	gBS->Stall(2000);
}

static void haptic_nv_hw_reset(void)
{
#ifdef HAPTIC_NV_RST_GPIO
	EFI_STATUS Status = EFI_SUCCESS;
	EFI_TLMM_PROTOCOL *TLMMProtocol = NULL;
	UINT32 config;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	Status = gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol);
	if (Status != EFI_SUCCESS) {
		DEBUG((EFI_D_ERROR, "%a Failed to get tlmm protocol\n", __func__));
		return;
	}

	config = EFI_GPIO_CFG(HAPTIC_NV_RST_GPIO, 0, GPIO_OUTPUT, GPIO_PULL_DOWN, GPIO_16MA);
	Status = TLMMProtocol->ConfigGpio((unsigned int)config, TLMM_GPIO_ENABLE);
	if (Status != EFI_SUCCESS) {
		DEBUG((EFI_D_ERROR, "%a Failed to set gpio %d", __func__, HAPTIC_NV_RST_GPIO));
		return;
	}
	Status = TLMMProtocol->GpioOut(config, GPIO_LOW_VALUE);
	if (Status != EFI_SUCCESS)
		DEBUG((EFI_D_ERROR, "%a Failed to pull gpio(low)\n", __func__));
	gBS->Stall(2000);
	Status = TLMMProtocol->GpioOut(config, GPIO_HIGH_VALUE);
	if (Status != EFI_SUCCESS)
		DEBUG((EFI_D_ERROR, "%a Failed to pull gpio(high)\n", __func__));
	gBS->Stall(5000);
#else
	DEBUG((EFI_D_ERROR, "%a no need rst pin\n", __func__));
#endif
}

static int haptic_nv_read_chipid(unsigned int *reg, unsigned char type)
{
	unsigned int bRead = 0;
	unsigned char getdata[2] = {0};
	i2c_status i2cstatus = I2C_SUCCESS;
	int cnt = 0;

	while (cnt < HAPTIC_NV_I2C_RETRIES) {
		i2cstatus = i2c_read(pI2CHandle, &cfg, AW8623X_REG_CHIPIDH, 1, &getdata[0], 1, &bRead, 2500);
		if (getdata[0] == AW8623X_CHIP_ID_H) {
			i2cstatus = i2c_read(pI2CHandle, &cfg, AW8623X_REG_CHIPIDL, 1, &getdata[1], 1, &bRead, 2500);
			*reg = getdata[1] | getdata[0] << 8;
		} else if (getdata[0] == AW8624X_CHIP_ID_H) {
			i2cstatus = i2c_read(pI2CHandle, &cfg, AW8624X_REG_CHIPIDL, 1, &getdata[1], 1, &bRead, 2500);
			*reg = getdata[1] | getdata[0] << 8;
		} else {
			i2cstatus = i2c_read(pI2CHandle, &cfg, HAPTIC_NV_REG_ID, 1, &getdata[0], 1, &bRead, 2500);
			*reg = getdata[0];
		}
		if (i2cstatus != I2C_SUCCESS) {
			if (type == AWINIC_FIRST_TRY)
				DEBUG((EFI_D_ERROR, "%a reading chip id\n", __func__));
			else if (type == AWINIC_LAST_TRY)
				DEBUG((EFI_D_ERROR, "%a i2c_read cnt=%d error=%d\n", __func__, cnt, i2cstatus));
			else
				DEBUG((EFI_D_ERROR, "%a type is error\n", __func__));
		} else {
			return 0;
		}
		cnt++;
		gBS->Stall(1000);
	}


	return -1;

}

static int haptic_nv_parse_chipid(void)
{
	int ret = -1;
	unsigned char cnt = 0;
	unsigned char ef_id = 0xff;
	unsigned int reg = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));
	while (cnt < AW_READ_CHIPID_RETRIES) {
		/* hardware reset */
		haptic_nv_hw_reset();

		ret = haptic_nv_read_chipid(&reg, AWINIC_FIRST_TRY);
		if (ret) {
			cfg.slave_address = AW8622X_I2C_ADDR;
			DEBUG((EFI_D_ERROR, "%a try to replace i2c addr [(0x%02X)] to read chip id again\n",
			      __func__, cfg.slave_address));
			ret = haptic_nv_read_chipid(&reg, AWINIC_LAST_TRY);
			if (ret)
				break;
		}

		switch (reg) {
		case AW8623_CHIP_ID:
			g_chip_name = AW8623;
			DEBUG((EFI_D_ERROR, "%a aw8623 detected\n", __func__));
			return 0;
		case AW8624_CHIP_ID:
			g_chip_name = AW8624;
			DEBUG((EFI_D_ERROR, "%a aw8624 detected\n", __func__));
			return 0;
		case AW8622X_CHIP_ID:
			/* Distinguish products by AW862XX_REG_EFRD9. */
			haptic_nv_i2c_read(AW862XX_REG_EFRD9, &ef_id);
			if ((ef_id & 0x41) == AW86224_5_EF_ID) {
				g_chip_name = AW86224_5;
				DEBUG((EFI_D_ERROR, "%a aw86224_5 detected\n", __func__));
				return 0;
			}
			if ((ef_id & 0x41) == AW86223_EF_ID) {
				g_chip_name = AW86223;
				DEBUG((EFI_D_ERROR, "%a aw86223 detected\n", __func__));
				return 0;
			}
			g_chip_name = AW_NULL;
			DEBUG((EFI_D_ERROR, "%a unsupported ef_id = (0x%02X)\n", __func__, ef_id));
			break;
		case AW86214_CHIP_ID:
			if ((ef_id & 0x41) == AW86214_EF_ID) {
				g_chip_name = AW86214;
				DEBUG((EFI_D_ERROR, "%a aw86214 detected\n", __func__));
				return 0;
			}
			g_chip_name = AW_NULL;
			DEBUG((EFI_D_ERROR, "%a unsupported ef_id = (0x%02X)\n", __func__, ef_id));
			break;
		case AW86233_CHIP_ID:
			g_chip_name = AW86233;
			DEBUG((EFI_D_ERROR, "%a aw86233 detected\n", __func__));
			return 0;
		case AW86234_CHIP_ID:
			g_chip_name = AW86234;
			DEBUG((EFI_D_ERROR, "%a aw86234 detected\n", __func__));
			return 0;
		case AW86235_CHIP_ID:
			g_chip_name = AW86235;
			DEBUG((EFI_D_ERROR, "%a aw86235 detected\n", __func__));
			return 0;
		case AW86243_CHIP_ID:
			g_chip_name = AW86243;
			DEBUG((EFI_D_ERROR, "%a aw86243 detected\n", __func__));
			return 0;
		case AW86245_CHIP_ID:
			g_chip_name = AW86245;
			DEBUG((EFI_D_ERROR, "%a aw86245 detected\n", __func__));
			return 0;
		default:
			g_chip_name = AW_NULL;
			DEBUG((EFI_D_ERROR, "%a unsupported device revision (0x%x)\n", __func__, reg));
			break;
		}
		cnt++;

		gBS->Stall(1000);
	}
	return ret;

}

static i2c_status i2c_init(void)
{
	i2c_instance haptic_i2c_intance;
	i2c_status i2cstatus = I2C_SUCCESS;

	cfg.bus_frequency_khz = I2C_FAST_MODE_FREQ_KHZ;
	cfg.slave_address = AW8622X_I2C_ADDR;
	haptic_i2c_intance = HAPTIC_I2C_INSTANCE;

	i2cstatus = i2c_open(haptic_i2c_intance, &pI2CHandle);
	if (i2cstatus != I2C_SUCCESS) {
		DEBUG((EFI_D_ERROR, "%a Failed to initialize instance %d I2C %d\n",
			__func__, haptic_i2c_intance, i2cstatus));
	}

	return i2cstatus;
}

static int haptic_nv_hw_init(void)
{
	int ret = 0;
	i2c_status i2cstatus = I2C_SUCCESS;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	i2cstatus = i2c_init();
	if (i2cstatus != I2C_SUCCESS) {
		DEBUG((EFI_D_ERROR, "%a i2c_init failed\n", __func__));
		return -1;
	}

	ret = haptic_nv_parse_chipid();
	if (ret)
		DEBUG((EFI_D_ERROR, "%a haptic_nv_read_chipid failed ret=%d\n", __func__, ret));

	return ret;
}

static int haptic_nv_deinit(void)
{
	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	return 0;
}

#ifndef AW_F0_CALI
static int haptic_nv_ram_init(void)
{
	int ret = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	g_aw_func->haptic_nv_raminit(TRUE);
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a raminit error!\n", __func__));
		return ret;
	}
	ret = g_aw_func->haptic_nv_set_base_addr();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a set base_addr error!\n", __func__));
		return ret;
	}
	ret = g_aw_func->haptic_nv_write_ram_data();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a write ram data error!\n", __func__));
		return ret;
	}
	g_aw_func->haptic_nv_raminit(FALSE);
	return ret;
}

static int haptic_nv_haptic_play(void)
{
	int ret = 0;
	unsigned char wav_index = 0x01;
	unsigned char wav_loop = 0x0e;
	unsigned char gain = 0x80;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	ret = g_aw_func->haptic_nv_set_wav_seq(wav_index);
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a set wav_seq error!\n", __func__));
		return ret;
	}
	ret = g_aw_func->haptic_nv_set_wav_loop(wav_loop);
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a set wav_loop error!\n", __func__));
		return ret;
	}
	ret = g_aw_func->haptic_nv_set_wav_gain(gain);
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a set wav_gain error!\n", __func__));
		return ret;
	}
	ret = g_aw_func->haptic_nv_set_ram_mode();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a set ram mode error!\n", __func__));
		return ret;
	}

	DEBUG((EFI_D_ERROR, "%a play go start!\n", __func__));
	ret = g_aw_func->haptic_nv_play_go();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a play go error!\n", __func__));
		return ret;
	}
	return ret;
}
#endif

static int haptic_nv_func_init(void)
{
	int ret = 0;

	DEBUG((EFI_D_ERROR, "%a enter\n", __func__));

	if (g_chip_name == AW8623 || g_chip_name == AW8624)
		g_aw_func = &aw862x_func_list;
	else if (g_chip_name == AW86214 || g_chip_name == AW86223 || g_chip_name == AW86224_5)
		g_aw_func = &aw862xx_func_list;
	else if (g_chip_name == AW86233 || g_chip_name == AW86234 || g_chip_name == AW86235)
		g_aw_func = &aw8623x_func_list;
	else if (g_chip_name == AW86243 || g_chip_name == AW86245)
		g_aw_func = &aw8624x_func_list;
	else
		ret = -1;

	return ret;
}

int haptic_nv(void)
{
	int ret = 0;

	DEBUG((EFI_D_ERROR, "%a uefi driver version is %a\n", __func__, HAPTIC_NV_UEFI_DRIVER_VERSION));
	ret = haptic_nv_hw_init();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a hw init err\n", __func__));
		return ret;
	}
	ret = haptic_nv_func_init();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a func init err\n", __func__));
		return ret;
	}

	haptic_nv_sw_reset();
#ifdef AW_F0_CALI
	ret = g_aw_func->haptic_nv_offset_cali();
	if (ret < 0)
		haptic_nv_sw_reset();
	g_aw_func->haptic_nv_misc_para_init();
	ret = g_aw_func->haptic_nv_f0_calibration();
	if (ret < 0)
		DEBUG((EFI_D_ERROR, "%a f0 cali out of range!\n", __func__));
#else
	g_aw_func->haptic_nv_stop();
	ret = haptic_nv_ram_init();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a ram init err\n", __func__));
		return ret;
	}
	ret = haptic_nv_haptic_play();
	if (ret) {
		DEBUG((EFI_D_ERROR, "%a haptic play err\n", __func__));
		return ret;
	}
#endif
	return ret;
}

EFI_STATUS EFIAPI EFI_I2CHapticsInit(void)
{
	if (haptic_nv() == 0)
		DEBUG((EFI_D_ERROR, "%s Success\n", __func__));
	else
		DEBUG((EFI_D_ERROR, "%s Failed\n", __func__));

	return EFI_SUCCESS;
}

EFI_STATUS EFIAPI EFI_I2CHapticsEnable(IN UINT32 I2CDeviceIndex, IN BOOLEAN Enable)
{
	DEBUG((EFI_D_ERROR, "%s device: %d ,enable:%d\n", __func__, I2CDeviceIndex, Enable));
	return EFI_SUCCESS;
}

EFI_QCOM_I2C_HAPTICS_PROTOCOL I2CHapticsProtocalImplementation = {
	I2C_HAPTIC_REVISION,
	EFI_I2CHapticsInit,
	EFI_I2CHapticsEnable,
};

EFI_STATUS EFIAPI I2CHapticDxeInitialize(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE * SystemTable)
{
#if defined(ODM_PROJECT_MC541) || defined(ODM_PROJECT_MT5610)
#else
	return EFI_UNSUPPORTED;
#endif
	EFI_STATUS Status;

	Status = gBS->InstallProtocolInterface(
		&ImageHandle,
		&gQcomI2CHapticsProtocolGuid,
		EFI_NATIVE_INTERFACE,
		&I2CHapticsProtocalImplementation
	);
	if (EFI_ERROR(Status)) {
		DEBUG((EFI_D_ERROR, "[Haptics] Install EFI_QCOM_I2C_HAPTICS_PROTOCOL Failed. - %r\n", Status));
		return Status;
	}

	DEBUG((EFI_D_ERROR, "[Haptics] Install EFI_QCOM_I2C_HAPTICS_PROTOCOL Success. - %r\n", Status));

	EFI_I2CHapticsInit();
	return EFI_SUCCESS;
}
