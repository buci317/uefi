#ifndef _I2C_HAPTIC_DXE_H_
#define _I2C_HAPTIC_DXE_H_
/******************************************************
 *
 * Marco
 *
 ******************************************************/
/* #define AW_F0_CALI */
/* #define AW_MAXIMUM_F0_CALI_DATA */
#define HAPTIC_NV_REG_ID		(0x00)
#define HAPTIC_NV_RST_GPIO		(99)
#define AW_READ_CHIPID_RETRIES		(2)
#define HAPTIC_NV_I2C_RETRIES		(5)

#define AW8622X_I2C_ADDR		(0x58)
#define AW862X_I2C_ADDR			(0x5A)
#define AW_DRV_WIDTH_MIN		(0)
#define AW_DRV_WIDTH_MAX		(255)
#define AW_F0_CALI_DATA_MIN		(0x20)
#define AW_F0_CALI_DATA_MAX		(0x1F)
#define AW8624X_F0_CALI_DATA_MIN	(0x40)
#define AW8624X_F0_CALI_DATA_MAX	(0x3F)
#define HAPTIC_I2C_INSTANCE		I2C_INSTANCE_002

enum aw862xx_ef_id {
	AW86223_EF_ID = 0x01,
	AW86224_5_EF_ID = 0x00,
	AW86214_EF_ID = 0x41,
};

enum haptic_nv_chip_id {
	AW8623_CHIP_ID = 0x23,
	AW8624_CHIP_ID = 0x24,
	AW8622X_CHIP_ID = 0x00,
	AW86214_CHIP_ID = 0X01,
	AW8623X_CHIP_ID_H = 0X23,
	AW86233_CHIP_ID = 0X2330,
	AW86234_CHIP_ID = 0X2340,
	AW86235_CHIP_ID = 0X2350,
	AW8624X_CHIP_ID_H = 0x24,
	AW86243_CHIP_ID = 0x2430,
	AW86245_CHIP_ID = 0x2450,
};

enum haptic_nv_chip_name {
	AW_NULL = 0,
	AW8623 = 1,
	AW8624 = 2,
	AW86223 = 3,
	AW86224_5 = 4,
	AW86214 = 5,
	AW86233 = 6,
	AW86234 = 7,
	AW86235 = 8,
	AW86243 = 9,
	AW86245 = 10,
};

enum haptic_nv_read_chip_type {
	AWINIC_FIRST_TRY = 0,
	AWINIC_LAST_TRY = 1,
};

struct aw_func {
	int (*haptic_nv_stop)(void);
	int (*haptic_nv_raminit)(unsigned char flag);
	int (*haptic_nv_set_base_addr)(void);
	int (*haptic_nv_write_ram_data)(void);
	int (*haptic_nv_set_wav_seq)(unsigned char index);
	int (*haptic_nv_set_wav_loop)(unsigned char loop);
	int (*haptic_nv_set_wav_gain)(unsigned char gain);
	int (*haptic_nv_set_ram_mode)(void);
	int (*haptic_nv_play_go)(void);
	int (*haptic_nv_misc_para_init)(void);
	int (*haptic_nv_f0_calibration)(void);
	int (*haptic_nv_offset_cali)(void);
};




/**********************************************************
 *
 * [Extern Function]
 *
 *********************************************************/
extern int haptic_nv(void);
extern int haptic_nv_i2c_write(unsigned char addr, unsigned char value);
extern int haptic_nv_i2c_read(unsigned char addr, unsigned char *dataBuffer);
extern int haptic_nv_i2c_write_bits(unsigned char addr, unsigned int mask, unsigned char value);

#endif
