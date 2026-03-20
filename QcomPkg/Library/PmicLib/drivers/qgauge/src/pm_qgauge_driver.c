/*! \file
*  
*  \brief  pm_qgauge_driver.c driver implementation.
*  \details qgauge driver implementation.
*  &copy;
*  Copyright (c) 2018 Qualcomm Technologies, Inc.  All Rights Reserved. 
*  Qualcomm Technologies Proprietary and Confidential.
*/

/*===========================================================================

EDIT HISTORY FOR MODULE


when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
02/21/18    sv     Initial revision
========================================================================== */

/*===========================================================================

                    INCLUDE FILES

===========================================================================*/
#include "pm_qgauge_driver.h"
#include "CoreVerify.h"
#include "pm_utils.h"
#include "hw_module_type.h"


/*===========================================================================

                        STATIC VARIABLES

===========================================================================*/

/* Static global variable to store the qgauge driver data */
static pm_qgauge_data_type *pm_qgauge_data_arr[PM_MAX_NUM_PMICS];

static qgauge_register_ds qgauge_reg[1] =
{
  {
    0x4800,    //base_address         
    0x004,     //perph_type           
    0x005,     //perph_subtype        
    0x008,     //status1              
    0x009,     //status2              
    0x00A,     //status3              
    0x010,     //int_rt_sts           
    0x011,     //int_set_type         
    0x012,     //int_polarity_high    
    0x013,     //int_polarity_low     
    0x014,     //int_latched_clr      
    0x015,     //int_en_set           
    0x016,     //int_en_clr           
    0x018,     //int_latched_sts      
    0x019,     //int_pending_sts      
    0x043,     //qg_mode_ctl1
    0x046,     //en_ctl               
    0x04B,     //vabt_empty_threshold 
    0x04c,     //vabt_low_threshold   
    0x0c0,     //last_adc_v_data0     
    0x0c1,     //last_adc_v_data1     
    0x0c2,     //last_adc_i_data0     
    0x0c3,     //last_adc_i_data1     
    0x0c6,     //last_bust_avg_i_data0
    0x0c7,     //last_bust_avg_i_data1
  }
};


/*===========================================================================

                        FUNCTION DEFINITIONS

===========================================================================*/
void pm_qgauge_driver_init(pm_comm_info_type *comm_ptr, peripheral_info_type *peripheral_info, uint8 pmic_index)
{
    pm_qgauge_data_type *qgauge_ptr = NULL;
    //pm_err_flag_type err_flag = PM_ERR_FLAG__SUCCESS;
    uint32 prop_id_arr = PM_PROP_QGAUGE_NUM;
    
    qgauge_ptr = pm_qgauge_data_arr[pmic_index];

    if (NULL == qgauge_ptr)
    {
        pm_malloc( sizeof(pm_qgauge_data_type), (void**)&qgauge_ptr);

        /* Assign Comm ptr */
        qgauge_ptr->comm_ptr = comm_ptr;

        /* qgauge Register Info - Obtaining Data through dal config */
        qgauge_ptr->qgauge_register = qgauge_reg;
        CORE_VERIFY_PTR(qgauge_ptr->qgauge_register);

        qgauge_ptr->num_of_peripherals = pm_target_information_get_periph_count_info(prop_id_arr, pmic_index);
        CORE_VERIFY(qgauge_ptr->num_of_peripherals != 0);

        /* qgauge Subtype pointer malloc */
        pm_malloc(sizeof(uint8)*(qgauge_ptr->num_of_peripherals), (void**)&(qgauge_ptr->periph_subtype));

        /* Save qgauge's Peripheral Subtype value */
        qgauge_ptr->periph_subtype[0] = peripheral_info->peripheral_subtype;


        pm_qgauge_data_arr[pmic_index] = qgauge_ptr;
    }
}

pm_qgauge_data_type* pm_qgauge_get_data(uint8 pmic_index)
{
  if(pmic_index < PM_MAX_NUM_PMICS)
  {
      return pm_qgauge_data_arr[pmic_index];
  }

  return NULL;
}

uint8 pm_qgauge_get_num_peripherals(uint8 pmic_index)
{
  if((pmic_index < PM_MAX_NUM_PMICS)&&
  	  (pm_qgauge_data_arr[pmic_index] != NULL))
  {
      return pm_qgauge_data_arr[pmic_index]->num_of_peripherals;
  }

  return 0;
}


void pm_qgauge_get_pmic_info(uint8 *pmic_index, uint8 *slave_id)
{
    uint8 i = 0;

    if(!pmic_index || !slave_id)
        return;

    for(i = 0; i < PM_MAX_NUM_PMICS; i++)
    {
        if(pm_qgauge_data_arr[i])
        {
            *pmic_index = pm_qgauge_data_arr[i]->comm_ptr->pmic_index;
            *slave_id   = pm_qgauge_data_arr[i]->comm_ptr->slave_id;
            break;
        }
    }

    return;
}

