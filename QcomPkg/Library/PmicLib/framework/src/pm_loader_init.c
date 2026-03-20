/*! \file pm_init.c
*   \n
*   \brief This file contains PMIC initialization function which initializes the PMIC Comm
*   \n layer, PMIC drivers and PMIC applications.
*   \n
*   \n &copy; Copyright 2010-2018 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This document is created by a code generator, therefore this section will
  not contain comments describing changes made to the module.


when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
12/05/17   aab     Added support to log number of SPMI transaction
11/19/17   aab     Aded check for RUMI target with out PMIC
09/13/17   aab     Added target specific fn call: pm_spmi_tgt_vrm_init() 
07/21/17   czq     Use Spare reg PON_PERPH_RB_SPARE instead of PON_DVDD_RB_SPARE 
03/29/17   aab     Added function pm_spmi_config_hw_interface_ports()
03/29/17   aab     Changed SPMI channel config call to SpmiCfg_ConfigureChannels()
01/04/17   aab     Updated pm_spmi_static_chnl_init(): Added MGPI and VIOCTL PVC configuration
01/20/17   aab     Added pm_spmi_static_chnl_init() and pm_spmi_vrm_init() to support SDM845 target
08/04/16   aab     Updated pm_driver_init() to support debug logging
01/25/16   aab     Updated pm_driver_init() to support RUMI targets with out PMIC
09/25/15   aab     Updated pm_device_setup(void) and Renamed pm_target_information_spmi_chnl_cfg() to pm_bus_init() 
08/08/15   aab     Added pm_device_setup()
06/23/15   aab     Updated pm_driver_init() to ensure if pm device is initialized.
                    pm_driver_init may be called directly in dload mode.
05/31/15   aab     Removed pm_oem_init()
07/16/14   akm     Comm change Updates
03/31/14   akm     Cleanup
01/15/13   aab     Fixed KW error
05/10/11   jtn     Fix RPM init bug for 8960
07/01/10   umr     Created.
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_resource_manager.h"
#include "pm_sbl_boot.h"
#include "pm_sbl_boot_target.h"
#include "pm_device.h"
#include "pm_comm.h"
#include "device_info.h"
#include "pm_target_information.h"
#include "SpmiCfg.h"
#include "SpmiBus.h"
#include "pm_boot.h"
#include "CoreVerify.h"
#include "pm_utils.h"
#include "pm_log_utils.h"
#include "pmio_pon.h"

#include "pm_smps_driver.h"
#include "pm_ldo_driver.h"
#include "pm_vs_driver.h"
#include "pm_clk_driver.h"
#include "pm_gpio_driver.h"
#include "pm_pbs_client_driver.h"
#include "pm_pbs_client.h"
#include "pm_bob_driver.h"


/*===========================================================================

                        FUNCTION PROTOTYPES

===========================================================================*/
static pm_err_flag_type pm_spmi_config_hw_interface_ports(void);


/*===========================================================================

                        GLOBALS and TYPE DEFINITIONS 

===========================================================================*/
#define PM_VRM_RSRC_ARR_SIZE  224   

static boolean pm_device_setup_done = FALSE;
static boolean pm_spmi_static_ch_init_done = FALSE;

/*===========================================================================

                        FUNCTION DEFINITIONS 

===========================================================================*/
pm_err_flag_type
pm_device_setup(void)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

    if(FALSE == pm_device_setup_done)
    {
       //SPMI init: Must be called before calling any SPMI R/W.
       err_flag |= pm_spmi_dynamic_chnl_init();

        err_flag |= pm_comm_channel_init_internal();
        err_flag |= pm_version_detect();

        pm_device_setup_done = TRUE;
    }
    return err_flag;
}


uint32 pm_get_img_type(void)
{
  return PM_IMG_LOADER;
}


pm_err_flag_type pm_driver_init( void )
{
    pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
    uint32 initial_num_spmi_transn = 0;

    if( (pm_is_target_pre_silicon() == TRUE) && (pm_is_pmic_present(PMIC_A) == FALSE) )
    {
       pm_log_message("Bootup: No PMIC on RUMI Target");
       return err_flag = PM_ERR_FLAG_SUCCESS;
    }

    if(!(pm_device_init_status()))
    {
	  return  PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;  
    }

    initial_num_spmi_transn = pm_get_num_spmi_transaction(0);

    err_flag |= pm_driver_pre_init ();
    pm_resource_manager_init();
    err_flag |= pm_driver_post_init ();

    if (err_flag == PM_ERR_FLAG_SUCCESS)
    {
       err_flag = pm_comm_write_byte_mask(0, PMIO_PON_PERPH_RB_SPARE_ADDR, PON_PERPH_RB_SPARE_DRIVER_INIT_MASK, PON_PERPH_RB_SPARE_DRIVER_INIT_MASK, 0); 
    }
    
    pm_log_message("Driver Init # SPMI Transn: %d", pm_get_num_spmi_transaction(initial_num_spmi_transn));
    return err_flag;
}





pm_err_flag_type
pm_aop_pre_init(void)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

    if( (pm_is_target_pre_silicon() == TRUE) && (pm_is_pmic_present(PMIC_A) == FALSE) )
    {
       pm_log_message("Bootup: No PMIC on RUMI Target");
       return err_flag = PM_ERR_FLAG_SUCCESS;
    }

    //configure lock by bit
    //err_flag |= pm_config_lock_by_bit();

    //spmi config init for peripheral ownership
    err_flag |= pm_spmi_static_chnl_init();
    err_flag |= pm_spmi_config_hw_interface_ports();

    pm_log_message("PM Total Mem Allocated: %d ", pm_get_mem_allocated());
    return err_flag;
}


/* =========================================================================
**  Function :  pm_target_information_spmi_chnl_cfg
** =========================================================================*/
/**
  Description: The function retrieves PMIC property handle.
               On success it queries the SPMI configurations.
               It configures SPMI channel and interrupt ownership for peripherals.
  @param [in] pmic_prop: property name
  @return
  PM_ERR_FLAG_SUCCESS on success otherwise PM_ERR_FLAG_BUS_ERR.
  @dependencies
  SPMI APIs.
  @sa None
*/
pm_err_flag_type
pm_spmi_dynamic_chnl_init(void)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  /* Initialize SPMI and enable SPMI global interrupt. */
  if (SpmiCfg_Init(TRUE) == SPMI_SUCCESS)
  {
    /* Auto configure SPMI channel and peripheral interrupt ownership. */
    if (SpmiCfg_SetDynamicChannelMode(TRUE) != SPMI_SUCCESS)
    {
      err_flag = PM_ERR_FLAG_BUS_ERR;
    }
  }
  else 
  {
     err_flag  = PM_ERR_FLAG_BUS_ERR;
  }

  return err_flag;
}





/**
 * @brief This function configures SPMI channel.
 * 
 * @details
 *    The function retrieves PMIC property handle for the DEVCFG SDM845 target.
 *    On success it calls SPMI API to configure SPMI channels.
 *   
 * @param[in] void No input needed.
 *
 * @return pm_err_flag_type PM_ERR_FLAG_INVALID = ERROR. 
 *         PM_ERR_FLAG_SUCCESS = SUCCESS.
 *
 */
pm_err_flag_type pm_spmi_static_chnl_init(void)
{
   pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

   SpmiCfg_ChannelCfg*  spmi_cfg_ptr      = NULL;
   uint32* spmi_cfg_size                  = NULL;


   if(pm_spmi_static_ch_init_done == TRUE)
   {
      return PM_ERR_FLAG_SUCCESS;
   }

   /* Initialize SPMI driver. */
   if (SpmiCfg_Init(FALSE) == SPMI_SUCCESS)
   {
     /* Auto configure SPMI channel and peripheral interrupt ownership. */
     if (SpmiCfg_SetDynamicChannelMode(FALSE) != SPMI_SUCCESS)
     {
       return err_flag = PM_ERR_FLAG_BUS_ERR;
     }
   }
   else 
   {
      return err_flag = PM_ERR_FLAG_BUS_ERR;
   }
  
   spmi_cfg_ptr = (SpmiCfg_ChannelCfg*)pm_target_information_get_specific_info(PM_PROP_SPMI_CHANNEL_CFG);
   CORE_VERIFY_PTR(spmi_cfg_ptr);

   spmi_cfg_size = (uint32*)pm_target_information_get_specific_info(PM_PROP_SPMI_CHANNEL_CFG_SIZE);
   CORE_VERIFY_PTR(spmi_cfg_size);
  
   /* Configure SPMI channels  */
   if ((NULL != spmi_cfg_size) && ( SpmiCfg_ConfigureChannels(spmi_cfg_ptr, spmi_cfg_size[0]) != SPMI_SUCCESS))
   {
      return err_flag = PM_ERR_FLAG_BUS_ERR;
   }
  
   // initialize the SPMI BUS
   if( SpmiBus_Init() != SPMI_SUCCESS )
   {
       err_flag |= PM_ERR_FLAG_BUS_ERR;
   }

  if (err_flag == PM_ERR_FLAG_SUCCESS)
  {
     pm_spmi_static_ch_init_done = TRUE;
  }

  return err_flag;
}



/**
 * @brief This function configures and enables HW interface 
 *        ports.
 * 
 * @details
 *    The function retrieves PMIC property handle for the DEVCFG SDM845 target.
 *    On success it calls SPMI API to configure PVC Ports, MGPI
 *    Ports.
 *   
 * @param[in] void No input needed.
 *
 * @return pm_err_flag_type PM_ERR_FLAG_INVALID = ERROR. 
 *         PM_ERR_FLAG_SUCCESS = SUCCESS.
 *
 */
static pm_err_flag_type pm_spmi_config_hw_interface_ports(void)
{
   pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
   uint32 index = 0;

   SpmiCfg_PvcPortCfg** pvc_port_cfg_ptr  = NULL;
   uint32* pvc_port_cfg_size              = NULL;

   SpmiBusCfg_MgpiPortCfg** mgpi_port_cfg_ptr = NULL;
   uint32* mgpi_port_cfg_size                 = NULL;


   /* Configure PVC Port */
   pvc_port_cfg_ptr = (SpmiCfg_PvcPortCfg**)pm_target_information_get_specific_info(PM_PROP_PVC_PORT_CFG);
   CORE_VERIFY_PTR(pvc_port_cfg_ptr);

   pvc_port_cfg_size = (uint32*)pm_target_information_get_specific_info(PM_PROP_PVC_PORT_CFG_SIZE);
   CORE_VERIFY_PTR(pvc_port_cfg_size);
   
   //err_flag = pm_tgt_pvc_cfg();
   //if(PM_ERR_FLAG_SUCCESS != err_flag)
   //{
   //   return err_flag;
   //}
   
   for(index = 0; index < pvc_port_cfg_size[0]; index++)
   {
     CORE_VERIFY_PTR(pvc_port_cfg_ptr[index]);

     if (SpmiCfg_ConfigurePvcPort(pvc_port_cfg_ptr[index]) != SPMI_SUCCESS)
     {
       return err_flag = PM_ERR_FLAG_BUS_ERR;
     }
   }
   
   
   
   /* Enable PVC Ports */
   if (SpmiCfg_SetPVCPortsEnabled(TRUE) != SPMI_SUCCESS)
   {
     return err_flag = PM_ERR_FLAG_BUS_ERR;
   }


   /* Configure MGPI PVC Port */
   mgpi_port_cfg_ptr = (SpmiBusCfg_MgpiPortCfg**)pm_target_information_get_specific_info(PM_PROP_MGPI_PORT_CFG);
   CORE_VERIFY_PTR(mgpi_port_cfg_ptr);

   mgpi_port_cfg_size = (uint32*)pm_target_information_get_specific_info(PM_PROP_MGPI_PORT_CFG_SIZE);
   CORE_VERIFY_PTR(mgpi_port_cfg_size);

   for(index = 0; index < mgpi_port_cfg_size[0]; index++)
   {
      CORE_VERIFY_PTR(mgpi_port_cfg_ptr[index]);
      if (SpmiCfg_ConfigureMgpiPort(mgpi_port_cfg_ptr[index]) != SPMI_SUCCESS)
      {
         return err_flag = PM_ERR_FLAG_BUS_ERR;
      }
   }

   err_flag = pm_tgt_mgpi_cfg(mgpi_port_cfg_ptr);
   if(PM_ERR_FLAG_SUCCESS != err_flag)
   {
      return err_flag;
   }

   /* Enable PVC Ports */
   if (SpmiCfg_SetMgpiPortsEnabled(TRUE) != SPMI_SUCCESS)
   {
     return err_flag = PM_ERR_FLAG_BUS_ERR;
   }

   return err_flag;
}

