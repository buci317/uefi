/**
 * @file:  cpr_image_target.c
 *
 * Copyright (c) 2018 Qualcomm Technologies, Inc.
 * All Rights Reserved.
 * QUALCOMM Proprietary and Confidential.
 *
 * $DateTime: 2021/09/09 02:40:01 $
 * $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/CPRTargetLib/image/xbl/target/Agatti/cpr_image_target.c#4 $
 * $Change: 32816032 $
 */
#include "cpr_image_target.h"
#include "cpr_logs.h"
#include "cpr.h"
#include "cpr_smem.h"
#include "cpr_utils.h"
#include "pm_smps.h"
#include "cpr_utils.h"
#include "mss_clamp_io.h"
#include "cpr_voltage_plan.h"
#include "cpr_data.h"
#include "cpr_image_target_init.h"
#include "cpr_target_hwio.h"


typedef struct 
{
  cpr_voltage_mode mode;
  cpr_fuse_data *CPR_fuse;
} DDR_MX_fuse_data;


#define fuse_arr_size 2

cpr_fuse_data DDR_MX_NOM_L1 =
{
	.volt       = (cpr_fuse[]) { {.count = 2, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_MSB, CPR3_TARG_VOLT_NOM_4), CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR3_TARG_VOLT_NOM_3_0) } } },
	.quot       = NULL,
	.rosel      = NULL,
	.quotOffset = NULL,
	.voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW9_LSB, CPR3_TARG_VOLT_OFFSET_NOM) } } },
};


cpr_fuse_data  DDR_MX_Turbo_L1 =
{
	.volt       = (cpr_fuse[]) { {.count = 2, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR3_TARG_VOLT_TUR_4_3), CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_LSB, CPR3_TARG_VOLT_TUR_2_0) } } },
	.quot       = NULL,
	.rosel      = NULL,
	.quotOffset = NULL,
	.voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW9_LSB, CPR3_TARG_VOLT_OFFSET_TUR) } } },
};

//cpr_fuse_data * ddr_mx_nom_l1_ptr = &DDR_MX_NOM_L1;
//cpr_fuse_data * ddr_mx_turbo_l1_ptr = &DDR_MX_Turbo_L1; 
DDR_MX_fuse_data Target_volt_fuse[fuse_arr_size] = 
 {
					 {CPR_VOLTAGE_MODE_NOMINAL_L1, &DDR_MX_NOM_L1},
					 {CPR_VOLTAGE_MODE_TURBO_L1, &DDR_MX_Turbo_L1},
 };


int32 DDR_MX_target_volt_fuse(cpr_voltage_mode mode)
{
	for(int i=0;i<fuse_arr_size;i++)
	{
		if(Target_volt_fuse[i].mode==mode)
		{
			int32 dFuse1 = cpr_utils_decode_fuse_value(Target_volt_fuse[i].CPR_fuse->volt, 1, true );
			return dFuse1;
		}
	}
	
	return 0;
}


int32 DDR_MX_offset_fuse(cpr_voltage_mode mode)
{

	for(int i=0;i<fuse_arr_size;i++)
	{
		if(Target_volt_fuse[i].mode==mode)
		{
			//int32 dFuse1 = cpr_utils_decode_fuse_value( DDR_MX_fuse_data.CPR_fuse[Target_volt_fuse[i].CPR_fuse]->voltOffset, 1, true );
			int32 dFuse1 = cpr_utils_decode_fuse_value(Target_volt_fuse[i].CPR_fuse->voltOffset, 1, true );
			return dFuse1;
		}
	}
	
	return 0;
}


static uint32 cpr_pte_qc_spare_fuse;

const cpr_settings* cpr_image_target_get_settings(void)
{
    extern const cpr_settings cpr_settings_Agatti;

    return &cpr_settings_Agatti;
}

boolean cpr_image_target_is_turbo_mode_only(void)
{
    /*
     * CR 1050500:
     * TURBO_MODE_ONLY fuse: QC Spare 16[45] - bit 13 of 0x780324/0x784324
     */
    cpr_pte_qc_spare_fuse = CPR_HWIO_IN(SECURITY_CONTROL_CORE_REG_BASE + 0x004324);

    return ((cpr_pte_qc_spare_fuse & (1 << 13)) != 0);
}

cpr_domain_id cpr_image_target_railway_rail_to_cpr_domain(int railway_rail)
{
    switch(railway_rail)
    {
        case 0: return CPR_RAIL_MX;
        case 1: return CPR_RAIL_CX;
        case 2: return CPR_RAIL_WLAN;
        default:
            CPR_LOG_FATAL("Unsupported rail %u", railway_rail);
            break;
    }

    CPR_ASSERT(0);

    return (cpr_domain_id)0;
}

railway_corner cpr_image_target_cpr_mode_to_railway_corner(cpr_voltage_mode mode)
{
    railway_corner map[CPR_VOLTAGE_MODE_COUNT] = {
        [CPR_VOLTAGE_MODE_OFF                ] = RAILWAY_NO_REQUEST,
        [CPR_VOLTAGE_MODE_RETENTION          ] = RAILWAY_RETENTION,
        [CPR_VOLTAGE_MODE_MIN_SVS            ] = RAILWAY_SVS_MIN,
        [CPR_VOLTAGE_MODE_LOW_SVS            ] = RAILWAY_SVS_LOW,
        [CPR_VOLTAGE_MODE_SVS                ] = RAILWAY_SVS,
        [CPR_VOLTAGE_MODE_SVS_L1             ] = RAILWAY_SVS_HIGH,
        [CPR_VOLTAGE_MODE_NOMINAL            ] = RAILWAY_NOMINAL,
        [CPR_VOLTAGE_MODE_NOMINAL_L1         ] = RAILWAY_NOMINAL_L1,
        [CPR_VOLTAGE_MODE_TURBO              ] = RAILWAY_TURBO,
        [CPR_VOLTAGE_MODE_TURBO_L1           ] = RAILWAY_TURBO_L1,
        [CPR_VOLTAGE_MODE_SUPER_TURBO        ] = RAILWAY_SUPER_TURBO,
        [CPR_VOLTAGE_MODE_SUPER_TURBO_NO_CPR ] = RAILWAY_SUPER_TURBO_NO_CPR,
    };

    return (mode < CPR_VOLTAGE_MODE_COUNT) ? map[mode] : map[CPR_VOLTAGE_MODE_COUNT - 1];
}

cpr_voltage_mode cpr_image_target_railway_corner_to_cpr_mode(railway_corner corner)
{
    cpr_voltage_mode map[RAILWAY_CORNERS_COUNT] = {
        [RAILWAY_NO_REQUEST        ] = CPR_VOLTAGE_MODE_OFF,
        [RAILWAY_RETENTION         ] = CPR_VOLTAGE_MODE_RETENTION,
        [RAILWAY_SVS_MIN           ] = CPR_VOLTAGE_MODE_MIN_SVS,
        [RAILWAY_SVS_LOW           ] = CPR_VOLTAGE_MODE_LOW_SVS,
        [RAILWAY_SVS               ] = CPR_VOLTAGE_MODE_SVS,
        [RAILWAY_SVS_HIGH          ] = CPR_VOLTAGE_MODE_SVS_L1,
        [RAILWAY_NOMINAL           ] = CPR_VOLTAGE_MODE_NOMINAL,
	[RAILWAY_NOMINAL_L1        ] = CPR_VOLTAGE_MODE_NOMINAL_L1,
        [RAILWAY_TURBO             ] = CPR_VOLTAGE_MODE_TURBO,
        [RAILWAY_TURBO_L1          ] = CPR_VOLTAGE_MODE_TURBO_L1,
        [RAILWAY_SUPER_TURBO       ] = CPR_VOLTAGE_MODE_SUPER_TURBO,
        [RAILWAY_SUPER_TURBO_NO_CPR] = CPR_VOLTAGE_MODE_SUPER_TURBO_NO_CPR,
    };

    return (corner < RAILWAY_CORNERS_COUNT) ? map[corner] : map[RAILWAY_CORNERS_COUNT - 1];
}

void cpr_image_target_enable_measurements(cpr_rail* rail, cpr_measurement_type type)
{
    /* TODO: set rail to PWM */
      //workaround for Cx sensor formation for Aging calibration
      //programming below moved to xbl_sec for security device boot issues
	  //HWIO_OUTF(MSS_CLAMP_IO, UNCLAMP_ALL, 0x1);
      //HWIO_OUTF(MSS_CLAMP_MEM,  UNCLAMP_ALL, 0x1);
}

void cpr_image_target_disable_measurements(cpr_rail* rail, cpr_measurement_type type)
{
    /* TODO: reset rail */
}

//Function to be called after SMEM is initialized to push out the CPR settings
//to SMEM. These settings are to be picked up by the RPM CPR driver during boot.
//Must be done before the RPM FW execution begins.
void cpr_externalize_state()
{
    CPR_LOG_INFO("Exporting CPR state");

    cpr_smem_serialize_config( cpr_utils_get_rail_state( CPR_RAIL_CX ),
            false );
    cpr_smem_serialize_config( cpr_utils_get_rail_state( CPR_RAIL_MX ),
            true );
	cpr_smem_serialize_config( cpr_utils_get_rail_state( CPR_RAIL_LPI_CX),
			true );
	cpr_smem_serialize_config( cpr_utils_get_rail_state( CPR_RAIL_LPI_MX),
			true );

    CPR_LOG_INFO("--- Done with CPR state export ---");
}


uint32 volt_round_up(uint32 aVal, uint32 multiplier)
{
    if(aVal % multiplier == 0)
    {
        return aVal;
    }

    return aVal + multiplier - (aVal % multiplier);
}
#if 0
cpr_fuse* apc0_turbo_fuse  = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW5_MSB , CPR7_TARG_VOLT_TUR) } } };
cpr_fuse* apc0_nom_fuse  = (cpr_fuse[]) { {.count = 2, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW6_LSB, CPR7_TARG_VOLT_NOM_5_2), CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW5_MSB, CPR7_TARG_VOLT_NOM_1_0) } } };

vpp_voltage_settings_t apc0_setting[] = {
    /*                                               olv_        olv_fuse         olv_  step_              */
    /* corner,  freq,  ref_mV, ceil_mV, floor_mV, ceil_mv,       multipler, fuse_adjust  size,    olv_fuse*/
    {APC_NOM, 1516800,     872,     872,      704,      0,                8,          0,     4, &apc0_nom_fuse,  },
	{APC_TUR, 1708800,     988,     988,      788,      0,                8,          0,     4, &apc0_turbo_fuse,},
} ;
#endif

void cpr_image_target_cust_init()
{
#if 0	
	uint32 no_supported_corners = sizeof (apc0_setting)/sizeof (apc0_setting[0]);
	for (int i = 0; i < no_supported_corners; i++)
	{
		apc0_setting[i].olv_ceil_mV = apc0_setting[i].olv_ref_mV 
									+ (uint16) (cpr_utils_decode_fuse_value( *apc0_setting[i].olv_fuse, 1, true )*apc0_setting[i].olv_fuse_multiplier)
									+ apc0_setting[i].olv_fuse_adjust;
	
		apc0_setting[i].olv_ceil_mV = MIN(apc0_setting[i].initial_ceil_mV, MAX(apc0_setting[i].olv_ceil_mV, apc0_setting[i].initial_floor_mV));
	
		// round up to multiple of pmic step size
		apc0_setting[i].olv_ceil_mV = volt_round_up( apc0_setting[i].olv_ceil_mV, apc0_setting[i].step_size); 
	
	}
#endif
}

void cpr_set_apc0_olv(uint32 corner)
{
#if 0
	uint8 pmic_chip_id = 1;
	uint8 pmic_peripheral_index = PM_SMPS_1;

	cpr_image_target_cust_init();
	
	pm_smps_volt_level( pmic_chip_id, pmic_peripheral_index, (apc0_setting[corner].olv_ceil_mV*1000), TRUE);
#endif
}

uint8 cpr_image_decode_vp_id(void)
{
        return 0;
}

bool cpr_image_apply_margin_offset(void)
{
    return false;
}

