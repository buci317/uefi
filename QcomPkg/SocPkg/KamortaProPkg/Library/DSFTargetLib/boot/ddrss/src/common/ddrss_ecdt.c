/****************************************************************************

 QUALCOMM Proprietary Design Data

 Copyright (c) 2014, Qualcomm Technologies Incorporated. All rights reserved.

 ****************************************************************************/

/*==============================================================================*/



/*================================================================================

when       who          what, where, why

--------   ---          --------------------------------------------------------

10/09/16   anunays     First version, includes decoding of Parameter entried and PRFS bands        Version-1

================================================================================*/



#include "ddrss.h"

#include "ddr_phy.h"

#include "target_config.h"

#include "ddr_phy_seq_hwioreg.h"



#if DSF_ECDT_2_EN

extern uint8 RL_WL_freq_range_table_size;



// Entry type

#define ENTRY_TYPE_MASK 0xC000

#define ENTRY_TYPE_SHIFT 14



// Entry types

#define TERMINATE 0

#define TARGET 1

#define PARAMETER 2



// Entry subtype

#define SUBTYPE_MASK 0x3000

#define SUBTYPE_SHIFT 12



// Terminate entry subtypes

#define TERM 0

#define QUIT 1



// Quit and/or clear entry

#define QUIT_BIT_MASK 0x0800

#define TARGET_RESTRICTIONS_CLEAR_MASK 0x003F

#define MANUFACTURER_ID_BIT 0x01

#define REVISION_ID_1_BIT 0x02

#define REVISION_ID_2_BIT 0x04

#define DENSITY_BIT 0x08

#define LOW_FREQ_BIT 0x10

#define HIGH_FREQ_BIT 0x20



// Target entry subtypes

#define MODE_REGISTER 0

#define FREQUENCY_MASK 1



// Mode register entry

#define MODE_SUBTYPE_MASK 0x0F00

#define MODE_SUBTYPE_SHIFT 8

#define MODE_VALUE_MASK 0x00FF

#define MANUFACTURER_ID 0

#define REVISION_ID_1 1

#define REVISION_ID_2 2

#define DRAM_DENSITY 3



// Frequency mask entry

#define FREQ_MASK_SUBTYPE_MASK 0x0C00

#define FREQ_MASK_SUBTYPE_SHIFT 10

#define LOW_FREQ 0

#define HIGH_FREQ 3

#define HIGH_FREQ_MASK 0x007F

#define HIGH_FREQ_SHIFT 8

#define LOW_FREQ_MASK 0x00FF

#define CLEAR_BIT_MASK 0x0200



// Parameter entry

#define PARAMETER_TYPE_MASK 0x2000

#define PARAMETER_TYPE_SHIFT 13

#define MSM_PARAMETER 0

#define DRAM_PARAMETER 1

#define PARAMETER_INDEX_MASK 0x2F00

#define PARAMETER_INDEX_SHIFT 8

#define PARAMETER_VALUE_MASK 0x00FF

#define CA_PU       0

#define CA_PD       1

#define CA_VOH      2

#define CA_ODT      3

#define CK_PU       4

#define CK_PD       5

#define CK_VOH      6

#define CK_ODT      7

#define DQ_PU       8

#define DQ_PD       9

#define DQ_VOH      10

#define DQ_ODT      11

#define DQS_PU      12

#define DQS_PD      13

#define DQS_VOH     14

#define DQS_ODT     15

#define DRAM_CA_ODT 32

#define DRAM_DQ_ODT 33



// Private functions

boolean DDRSS_eCDT_Decode_Terminate_Entry(DDR_STRUCT *ddr, uint16 entry);

boolean DDRSS_eCDT_Decode_Target_Entry(DDR_STRUCT *ddr, uint16 entry, DRAM_INFO *dram);

boolean DDRSS_eCDT_Decode_Parameter_Entry(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint16 entry);

boolean DDRSS_eCDT_Apply_DRAM_Parameter(DDR_STRUCT *ddr, uint8 index, uint8 value);

boolean DDRSS_eCDT_Apply_MSM_Parameter(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint8 index, uint8 value);

void DDRSS_eCDT_Populate_PRFS_MC_Masks(DDR_STRUCT *ddr);



/** @Global_variable

*    @brief

*     termination variable describes when to terminate the eCDT Decode. When termination goes to 1, eCDT Decode will terminate.

*    target_mismatch_mask

*/



static boolean terminate = FALSE;

static uint8 target_mismatch_mask = 0;

static uint16 freq_mask = 0;

static uint16 prfs_mask = 0;

static uint16 mc_mask = 0;



//================================================================================================//

//Take list List from eCDT Encoder by opening the .bin file and taking entries

//================================================================================================//

/** @API 1. eCDT_Decode

*    @brief eCDT_Decode will decode list from .bin file

*/



//================================================================================================//

//Decode DDRSS_eCDT_Decode_Entry

//================================================================================================//

/** @API 2. DDRSS_eCDT_Decode_Entry

*    @brief DDRSS_eCDT_Decode_Entry will decode different types of entries using the list coming from populate_ecdt_from_file API.

*/



boolean DDRSS_eCDT_Decode_Entry(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint16* list, DRAM_INFO *dram)

{

    uint8 type = 0;

    uint16 entry = 0;

    uint16 index = 0;



    if(list == NULL) return TRUE;



    for(index = 0; index < (sizeof(EXTENDED_CDT_STRUCT) / 2); index++)

    {

        // Get entry type

        entry = list[index];

        type = (entry & ENTRY_TYPE_MASK) >> ENTRY_TYPE_SHIFT;



        // Process entry based on type

        if(type == TERMINATE)

        {

            if(DDRSS_eCDT_Decode_Terminate_Entry(ddr, entry) == FALSE)

            {

                return FALSE;

            }

        }

        else if(type == TARGET)

        {

            if(DDRSS_eCDT_Decode_Target_Entry(ddr, entry, dram) == FALSE)

            {

                return FALSE;

            }

        }

        else if(type == PARAMETER)

        {

            // Decode parameter only if target matches

            if(target_mismatch_mask == 0)

            {

                if(DDRSS_eCDT_Decode_Parameter_Entry(ddr, channel, entry) == FALSE)

                {

                    return FALSE;

                }

            }

        }

        else

        {

            return FALSE;

        }



        // Stop processing entries if termination is requested

        if(terminate == TRUE)

        {

            break;

        }

    }



    return TRUE;

}





//================================================================================================//

//DDRSS_eCDT_Decode_Terminate_Entry

//    To decode Terminate Entry

//================================================================================================//

/** @API 3. DDRSS_eCDT_Decode_Terminate_Entry

*    @brief DDRSS_eCDT_Decode_Terminate_Entry has two different sub entries.

*    If TERM is accounted the API will not consider any otehr entry and will temrinate

*   If Quit is found, the API will terminate only if Mismatch is found to be 0.

*/

boolean DDRSS_eCDT_Decode_Terminate_Entry(DDR_STRUCT *ddr, uint16 entry)

{

    uint8 subtype = 0;

    uint8 clear_mask = 0;



    // Get entry subtype

    subtype = (entry & SUBTYPE_MASK) >> SUBTYPE_SHIFT;



    // Process entry based on subtype

    if(subtype == TERM)

    {

        terminate = TRUE;

        return TRUE;

    }

    else if(subtype == QUIT)

    {

        // Check if we should quit the decoding

        if(entry & QUIT_BIT_MASK)

        {

            if(target_mismatch_mask == 0)

            {

                terminate = TRUE;

                return TRUE;

            }

        }



        // Get clear mask

        clear_mask = entry & TARGET_RESTRICTIONS_CLEAR_MASK;



        // Clear mismatches for mode register targets

        if(clear_mask & MANUFACTURER_ID_BIT)

        {

            target_mismatch_mask &= ~MANUFACTURER_ID_BIT;

        }



        if(clear_mask & REVISION_ID_1_BIT)

        {

            target_mismatch_mask &= ~REVISION_ID_1_BIT;

        }



        if(clear_mask & REVISION_ID_2_BIT)

        {

            target_mismatch_mask &= ~REVISION_ID_2_BIT;

        }



        if(clear_mask & DENSITY_BIT)

        {

            target_mismatch_mask &= ~DENSITY_BIT;

        }



        if((clear_mask & LOW_FREQ_BIT) || (clear_mask & HIGH_FREQ_BIT))

        {

            if(clear_mask & LOW_FREQ_BIT)

            {

                freq_mask &= HIGH_FREQ_MASK << HIGH_FREQ_SHIFT;

            }



            if(clear_mask & HIGH_FREQ_BIT)

            {

                freq_mask &= LOW_FREQ_MASK;

            }



            DDRSS_eCDT_Populate_PRFS_MC_Masks(ddr);

        }

    }

    else

    {

        return FALSE;

    }



    return TRUE;

}



//================================================================================================//

//DDRSS_eCDT_Decode_Target_Entry

//    To decode Target Entry

//================================================================================================//



/** @API 4. DDRSS_eCDT_Decode_Target_Entry

*    @brief DDRSS_eCDT_Decode_Target_Entry has two different sub entries.

*    MODE_REGISTER and FREQUENCY_MASK.

*    MODE_REGISTER type has 4 types which can be found depending on the Modesubtype entry values. Depending on the MODE_REGISTER type, if the DRAM MODE_REGISTER entries matches the the list entry Mismatch bit related to the corresponding MODE_REGISTER value is reset.

*    FREQUENCY_MASK type has 2 types i.e. Low freq and High freq. This frequency mask is required to use fill the register values for PRFS and BIMC registers. Freqeuencymask is used to find prfs_mask and mc_mask which will later apply settings to corresponding registers.

*/

boolean DDRSS_eCDT_Decode_Target_Entry(DDR_STRUCT *ddr, uint16 entry, DRAM_INFO *dram)

{

    uint8 subtype = 0;

    uint8 mr_field = 0;

    uint8 mr_value = 0;

    uint8 freq_mask_subtype = 0;



    // Get entry subtype

    subtype = (entry & SUBTYPE_MASK) >> SUBTYPE_SHIFT;



    // Process entry based on subtype

    if(subtype == MODE_REGISTER)

    {

        // Confirm pointer to DRAM information from mode register fields was provided

        if(dram == NULL)

        {

            return FALSE;

        }



        // Get mode register field and value

        mr_field = (entry & MODE_SUBTYPE_MASK) >> MODE_SUBTYPE_SHIFT;

        mr_value = (entry & MODE_VALUE_MASK);



        // Check field value matches DRAM information

        if(mr_field == MANUFACTURER_ID)

        {

            if(dram->manufacturer_id != mr_value)

            {

                target_mismatch_mask |= MANUFACTURER_ID_BIT;

            }

        }

        else if(mr_field == REVISION_ID_1)

        {

            if(dram->revision_id_1 != mr_value)

            {

                target_mismatch_mask |= REVISION_ID_1_BIT;

            }

        }

        else if(mr_field == REVISION_ID_2)

        {

            if(dram->revision_id_2 != mr_value)

            {

                target_mismatch_mask |= REVISION_ID_2_BIT;

            }

        }

        else if(mr_field == DRAM_DENSITY)

        {

            if(dram->density != mr_value)

            {

                target_mismatch_mask |= DENSITY_BIT;

            }

        }

        else

        {

            return FALSE;

        }

    }

    else if(subtype == FREQUENCY_MASK)

    {

        freq_mask_subtype = (entry & FREQ_MASK_SUBTYPE_MASK) >> FREQ_MASK_SUBTYPE_SHIFT;

        if(freq_mask_subtype == LOW_FREQ)

        {

            freq_mask &= HIGH_FREQ_MASK << HIGH_FREQ_SHIFT;

            freq_mask |= (entry & LOW_FREQ_MASK);

        }

        else if(freq_mask_subtype == HIGH_FREQ)

        {

            freq_mask &= LOW_FREQ_MASK;

            freq_mask |= (entry & HIGH_FREQ_MASK) << HIGH_FREQ_SHIFT;



            // Check if low frequency mask should be cleared

            if(entry & CLEAR_BIT_MASK)

            {

                freq_mask &= HIGH_FREQ_MASK << HIGH_FREQ_SHIFT;

            }

        }

        else

        {

            return FALSE;

        }



        DDRSS_eCDT_Populate_PRFS_MC_Masks(ddr);

    }



    return TRUE;

}



//================================================================================================//

//DDRSS_eCDT_Decode_Parameter_Entry

//    To decode Parameter Entry

//================================================================================================//

/** @API 5. DDRSS_eCDT_Decode_Parameter_Entry

*    @brief DDRSS_eCDT_Decode_Parameter_Entry has two different sub entries.

*    MSM_PARAMETER_TYPE and DRAM_PARAMETER_TYPE.

*    MSM_PARAMETER_TYPE applies the settings to all the PRFS registers while DRAM_PARAMETER_TYPE applies settings to all the BIMC registers.

*/

boolean DDRSS_eCDT_Decode_Parameter_Entry(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint16 entry)

{

    uint8 type = 0;

    uint8 index = 0;

    uint8 value = 0;



    type = (entry & PARAMETER_TYPE_MASK) >> PARAMETER_TYPE_SHIFT;

    index = (entry & PARAMETER_INDEX_MASK) >> PARAMETER_INDEX_SHIFT;

    value = entry & PARAMETER_VALUE_MASK;



    if(type == DRAM_PARAMETER)

    {

        if(DDRSS_eCDT_Apply_DRAM_Parameter(ddr, index, value) == FALSE)

        {

            return FALSE;

        }

    }

    else if(type == MSM_PARAMETER)

    {

        if(DDRSS_eCDT_Apply_MSM_Parameter(ddr, channel, index, value) == FALSE)

        {

            return FALSE;

        }

    }

    else

    {

        return FALSE;

    }



    return TRUE;

}



//================================================================================================//

//DDRSS_eCDT_Apply_DRAM_Parameter

//    To decode DRAM Parameter Entry

//================================================================================================//

/** @API 5. DDRSS_eCDT_Apply_DRAM_Parameter

*    @brief DDRSS_eCDT_Apply_DRAM_Parameter

*    Depending on the mc_mask and the value decoded from the list entry, value will be put in the MR11 register.

*/

boolean DDRSS_eCDT_Apply_DRAM_Parameter(DDR_STRUCT *ddr, uint8 index, uint8 value)

{

    uint8 mc_index = 0;

    uint8 RL_WL_freq_range_table_size_mapped = *((uint8 *)ddr_external_shared_addr((uint32 *)&RL_WL_freq_range_table_size));



    // Storing mode registers value at respective places w.r.t frequency in ecdt runtime bimc structure

    for(mc_index = 0; mc_index < RL_WL_freq_range_table_size_mapped; mc_index++)

    {

        if((mc_mask >> mc_index) & 0x1)

        {

            if(index == DRAM_CA_ODT)

            {

                ddr->extended_cdt_runtime.bimc_freq_switch[mc_index].MR11 &= 0x8F;

                ddr->extended_cdt_runtime.bimc_freq_switch[mc_index].MR11 |= (value << 4);

            }

            else if(index == DRAM_DQ_ODT)

            {

                ddr->extended_cdt_runtime.bimc_freq_switch[mc_index].MR11 &= 0xF8;

                ddr->extended_cdt_runtime.bimc_freq_switch[mc_index].MR11 |= value;

            }

            else

            {

                return FALSE;

            }

        }

    } // mc_index



    return TRUE;

}



//================================================================================================//

//DDRSS_eCDT_Apply_MSM_Parameter

//    To apply override

//================================================================================================//

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_DQS_ODT_ENABLE_BMSK 0x00000040

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_DQS_ODT_ENABLE_SHFT        0x6



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_ODT_IN_DQS_BMSK 0x0000001c

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_ODT_IN_DQS_SHFT        0x2



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_DQ_ODT_ENABLE_BMSK 0x00000020

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_DQ_ODT_ENABLE_SHFT        0x5



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_ODT_IN_DQ_H_BMSK 0x00000003

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_ODT_IN_DQ_H_SHFT        0x0



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODT_IN_DQ_L_BMSK 0x80000000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODT_IN_DQ_L_SHFT       0x1f



#define HWIO_DDR_PHY_DDRPHY_CMCDCRDT2_I0_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CMCDCRDT2_I0_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_0_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_0_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_1_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_1_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_2_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_2_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_3_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_3_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_4_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_4_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_5_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_5_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_6_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_6_CTL_CFG_HP_COARSE_R0_SHFT        0x0

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_7_CTL_CFG_HP_COARSE_R0_BMSK 0x0000001f

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_7_CTL_CFG_HP_COARSE_R0_SHFT        0x0



#define HWIO_DDR_PHY_DDRPHY_CMCDCRDT2_I0_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CMCDCRDT2_I0_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_0_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_0_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_1_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_1_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_2_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_2_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_3_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_3_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_4_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_4_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_5_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_5_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_6_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_6_CTL_CFG_HP_COARSE_R1_SHFT        0xa

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_7_CTL_CFG_HP_COARSE_R1_BMSK 0x00007c00

#define HWIO_DDR_PHY_DDRPHY_CDCEXT_RDT2_7_CTL_CFG_HP_COARSE_R1_SHFT        0xa



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_BMSK 0x00007000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQS_CNTL_SHFT        0xc



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_BMSK 0x00000e00

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_PULL_UP_DQ_CNTL_SHFT        0x9



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQS_BMSK 0x000001c0

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQS_SHFT        0x6



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQ_BMSK 0x00000038

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ODRV_DQ_SHFT        0x3



#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_DRIVER_VOH_MODE_BMSK 0x00018000

#define HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_DRIVER_VOH_MODE_SHFT        0xf



uint32 reg_offset_ddr_phy_ca[NUM_CH][NUM_CA_PCH] =

{

    {

        REG_OFFSET_DDR_PHY_CH(0) + CA0_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(0) + CA1_DDR_PHY_OFFSET

    },

    {

        REG_OFFSET_DDR_PHY_CH(1) + CA0_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(1) + CA1_DDR_PHY_OFFSET

    }

};



uint32 reg_offset_ddr_phy_dq[NUM_CH][NUM_DQ_PCH] =

{

    {

        REG_OFFSET_DDR_PHY_CH(0) + DQ0_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(0) + DQ1_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(0) + DQ2_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(0) + DQ3_DDR_PHY_OFFSET,

    },

    {

        REG_OFFSET_DDR_PHY_CH(1) + DQ0_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(1) + DQ1_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(1) + DQ2_DDR_PHY_OFFSET,

        REG_OFFSET_DDR_PHY_CH(1) + DQ3_DDR_PHY_OFFSET,

    }

};



 uint32 prfs_offset_L[NUM_PRFS_BANDS] =

{

    0,

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_LO_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG_ADDR(0))

};



uint32 prfs_offset_H[NUM_PRFS_BANDS] =

{

    0,

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_1_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_2_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0)),

    (HWIO_DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG_ADDR(0) - HWIO_DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG_ADDR(0))

};



/** @API 5. DDRSS_eCDT_Apply_MSM_Parameter

*    @brief DDRSS_eCDT_Apply_MSM_Parameter

*    Depending on the prfs_mask and the value decoded from the list entry, value will be put in the corresponding register.

*    This is achieved by calculating the offset of the register and index found from list entry. Depending on the ca_index, dq_index and prfs_index value will be added to the corresponding field.

*/

boolean DDRSS_eCDT_Apply_MSM_Parameter(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint8 index, uint8 value)

{

    uint8 prfs_index = 0;

    uint8 dq_index = 0;

    uint8 ca_index = 0;

    uint8 ch = 0;

    uint32 reg_offset = 0;



    PHY_BUS dq = DQ_8997;

    PHY_BUS ca = CA_8997;



    // Detect 8997 or 8998 (NazgulQ or Nazgul)

    if(ddr->misc.platform_id == (DDR_SOC_MSM8997_V1 >> 16))

    {

        dq = DQ_8997;

        ca = CA_8997;

    }



    for(ch = 0; ch < NUM_CH; ch++)

    {

        if((channel >> ch) & 0x1)

        {

            for(prfs_index = 0; prfs_index < NUM_PRFS_BANDS; prfs_index++)

            {

                if((prfs_mask >> prfs_index) & 0x1)

                {

                    if(index < DQ_PU)

                    {

                        for(ca_index = 0; ca_index < ca; ca_index++)

                        {

                            reg_offset = reg_offset_ddr_phy_ca[ch][ca_index];



                            if(index == CA_PU)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    PULL_UP_DQ_CNTL,

                                    value);

                            }

                            else if(index == CA_PD)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    ODRV_DQ,

                                    value);

                            }

                            else if((index == CA_VOH) || (index == CK_VOH))

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    DRIVER_VOH_MODE,

                                    value);

                            }

                            else if(index == CK_PU)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    PULL_UP_DQS_CNTL,

                                    value);

                            }

                            else if(index == CK_PD)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    ODRV_DQS,

                                    value);

                            }

                            else

                            {

                                return FALSE;

                            }

                        } // ca_index

                    }

                    else

                    {

                        for(dq_index = 0; dq_index < dq; dq_index++)

                        {

                            reg_offset = reg_offset_ddr_phy_dq[ch][dq_index];



                            if(index == DQ_PU)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    PULL_UP_DQ_CNTL,

                                    value);

                            }

                            else if(index == DQ_PD)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    ODRV_DQ,

                                    value);

                            }

                            else if((index == DQ_VOH) || (index == DQS_VOH))

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    DRIVER_VOH_MODE,

                                    value);

                            }

                            else if(index == DQS_PU)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    PULL_UP_DQS_CNTL,

                                    value);

                            }

                            else if(index == DQS_PD)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    ODRV_DQS,

                                    value);

                            }

                            else if(index == DQS_ODT)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_H[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG,

                                    DQS_ODT_ENABLE,

                                    1);

                                HWIO_OUTXF(reg_offset + prfs_offset_H[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG,

                                    ODT_IN_DQS,

                                    value);

                            }

                            else if(index == DQ_ODT)

                            {

                                HWIO_OUTXF(reg_offset + prfs_offset_H[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG,

                                    DQ_ODT_ENABLE,

                                    1);

                                HWIO_OUTXF(reg_offset + prfs_offset_H[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_HI_CFG,

                                    ODT_IN_DQ_H,

                                    value >> 1);

                                HWIO_OUTXF(reg_offset + prfs_offset_L[prfs_index],

                                    DDR_PHY_DDRPHY_FPM_PRFS_0_PWRS_1_LO_CFG,

                                    ODT_IN_DQ_L,

                                    value);

                            }

                            else

                            {

                                return FALSE;

                            }

                        } // dq_index

                    }

                }

            } // prfs_index

        }

    } // ch



    return TRUE;

}



//================================================================================================//

//DDRSS_eCDT_Populate_PRFS_MC_Masks

//    To populate PRFS and MC index masks

//================================================================================================//



/** @API 4. DDRSS_eCDT_Populate_PRFS_MC_Masks

*    @brief DDRSS_eCDT_Populate_PRFS_MC_Masks

*/

void DDRSS_eCDT_Populate_PRFS_MC_Masks(DDR_STRUCT *ddr)

{

    uint8 freq_index = 0;

    uint8 prfs_index = 0;

    uint8 mc_index = 0;

    uint32 clk_khz = 0;



    // Clear PRFS and MC index masks

    prfs_mask = 0;

    mc_mask = 0;



    // Populate PRFS and MC index masks

    for(freq_index = 0; freq_index < MAX_NUM_CLOCK_PLAN; freq_index++)

    {

        if((freq_mask >> freq_index) & 1)

        {

            clk_khz = ddr->misc.clock_plan[freq_index].clk_freq_in_khz;



            prfs_index = DDRSS_Get_Freq_Index(ddr, clk_khz);

            prfs_mask |= (1 << prfs_index);



            mc_index = BIMC_Freq_Switch_Params_Index(ddr, clk_khz);

            mc_mask |= (1 << mc_index);

        }

    }

}



#endif // DSF_ECDT_2_EN

