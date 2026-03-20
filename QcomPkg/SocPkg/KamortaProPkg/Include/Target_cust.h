
#ifndef _TARGET_CUST_H
#define _TARGET_CUST_H

/*===========================================================================

                                Target_cust
                                Header File

GENERAL DESCRIPTION
  This header file contains target specific declarations and definitions

INITIALIZATION AND SEQUENCING REQUIREMENTS
  None
  
Copyright (c) 2014 - 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
============================================================================*/

/*===========================================================================

                           EDIT HISTORY FOR FILE

This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when       who          what, where, why
--------   --------     ----------------------------------------------------------
09/24/2021 rakhi        Added DTTS memory region
09/03/2020 rakhi        Updated BOOT_ROM size to 100KB
12/02/19   rakhi        Updated DCC_SRAM size
10/16/19   rrawat       Added minidump MD_SHARED_IMEM
28/08/19   rakhi        updated XBL_SEC address
06/11/19   c_vkuppa   	Increase SCL_QSEE_TOTAL_SIZE size from 96KB to 100KB
03/27/19   c_vkuppa   	Align buffer to cache line length
08/29/18   c_vkuppa     Added SBL crash dump region
11/29/18   aus          Update DDR Base and Size
05/02/18   yps          Increased log buffer size
04/23/18   vk           update SEC.ELF range
04/18/18   yps          update serial number register
02/13/18   vk           update IPA regions
01/18/18   vk           Add FlexSku
06/21/17   yps          Added SBL_IMEM_RANGES_TABLE
05/23/17   vk           Move size macro to new file
03/06/17   kpa          Increase SCL_SBL1_DATA_ZI_SIZE
03/02/17   ds           shrm mem and ipa memory updates
03/01/17   kpa          Added SCL_SBL1_VECTOR_TABLE_SIZE
02/28/17   ds           update AOP ram sizes
02/22/17   ds           ddr apps region for abl loading
02/15/17   rp           Added a data buffer for XBL CFG inside DSF section and adjusted sizes
01/30/17   ds           unused region define for unmapping to avoid speculative access
09/19/16   kpa          Update OCIMEM buffer size
07/19/16   kpa          Initial version for SDM845 with memory map update
============================================================================*/

/*===========================================================================

                           INCLUDE FILES

===========================================================================*/

/*===========================================================================
              DEFINES FOR TARGET (equivalent to <target>.builds src)
===========================================================================*/

#include "../../../XBLLoader/Include/SizeInfo.h"

#define SCL_IMEM_BASE                    0x0C100000
#define SCL_IMEM_SIZE                    SIZE_168KB

#define EXCEPTION_HANDLER_SIZE            SIZE_128B
#define EXCEPTION_HANDLER_NUM             16
#define SCL_SBL1_VECTOR_TABLE_SIZE       (EXCEPTION_HANDLER_NUM * EXCEPTION_HANDLER_SIZE)

/* SBL crash dump region defines */
#define BOOT_CRASH_DUMP_DATA_SIZE        (sizeof(boot_crash_dump_type))
#define BOOT_CRASH_DUMP_DATA_DUMP_ADDR   DDR_MEM_BASE_1
#define SCL_SBL1_DDR_DUMP_ADDR           (BOOT_CRASH_DUMP_DATA_DUMP_ADDR + BOOT_CRASH_DUMP_DATA_SIZE)
#define SCL_BOOT_IMEM_DUMP_ADDR          (SCL_SBL1_DDR_DUMP_ADDR + SCL_SBL1_DDR_SIZE)
#define SHARED_IMEM_DUMP_ADDR            (SCL_BOOT_IMEM_DUMP_ADDR + SCL_BOOT_IMEM_BASE_SIZE - SCL_XBLSEC_TZSDI_REGION_SIZE)

/* RPM region defines */
#define SCL_RPM_CODE_RAM_BASE            0x04600000
#define SCL_RPM_CODE_RAM_SIZE            SIZE_160KB

#define SCL_RPM_DATA_RAM_BASE            0x04690000
#define SCL_RPM_DATA_RAM_SIZE            SIZE_80KB

#define SCL_RPM_MSG_RAM_BASE             0x045F0000
#define SCL_RPM_MSG_RAM_SIZE             SIZE_28KB

#define DDR_GLOBAL_STRUCT_DATARAM_ADDR   (SCL_RPM_DATA_RAM_BASE + SCL_RPM_DATA_RAM_SIZE - DDR_GLOBAL_STRUCT_DATARAM_SIZE)
#define DDR_GLOBAL_STRUCT_DATARAM_SIZE   SIZE_8KB

#define SCL_SBL1_DDR_STRUCT_BASE         DDR_GLOBAL_STRUCT_DATARAM_ADDR
#define SCL_SBL1_DDR_STRUCT_SIZE         DDR_GLOBAL_STRUCT_DATARAM_SIZE

/* BOOT IMEM region defines */
#define SCL_BOOT_IMEM_BASE_ADDR          0x0C200000
#define SCL_BOOT_IMEM_BASE_SIZE          (SIZE_1MB + SIZE_512KB)
#define SCL_BOOTROM_MEMORY_REGION        SIZE_100KB
#define SCL_PRE_DDR_PAGE_TABLE_SIZE      SIZE_48KB

/* XBL_SEC and TZ SDI region combined for unmapping */
#define SCL_XBLSEC_TZSDI_REGION_BASE     (SCL_BOOT_IMEM_BASE_ADDR + SCL_BOOT_IMEM_BASE_SIZE - SCL_XBLSEC_TZSDI_REGION_SIZE)
#define SCL_XBLSEC_TZSDI_REGION_SIZE     SIZE_192KB

#define SCL_SBL1_IMAGE_BASE              (SCL_BOOT_IMEM_BASE_ADDR + SCL_BOOTROM_MEMORY_REGION + SCL_PRE_DDR_PAGE_TABLE_SIZE)
#define SCL_SBL1_IMAGE_SIZE              SIZE_472KB
#define SCL_SBL1_TOTAL_SIZE              SCL_SBL1_IMAGE_SIZE
                                         
/* XBL Loader DDR DSF Driver memory map defines */
#define SCL_SBL1_DDR_DSF_ROM_BASE     (SCL_SBL1_IMAGE_BASE + SCL_SBL1_IMAGE_SIZE )
//#define SCL_SBL1_DSF_ROM_SIZE         SIZE_80KB
#define SCL_SBL1_DSF_ROM_SIZE         SIZE_84KB
#define SCL_SBL1_DDR_DSF_DATA_BASE    (SCL_SBL1_DDR_DSF_ROM_BASE + SCL_SBL1_DSF_ROM_SIZE)
#define SCL_SBL1_DSF_DATA_SIZE        SIZE_16KB
//#define SCL_SBL1_DDR_DSF_SEGMENT_SIZE  SIZE_96KB
#define SCL_SBL1_DDR_DSF_SEGMENT_SIZE  SIZE_100KB
#define SCL_SBL1_DDI_DATA_BASE        (SCL_SBL1_DDR_DSF_DATA_BASE + SCL_SBL1_DSF_DATA_SIZE)
#define SCL_SBL1_DDI_DATA_SIZE         SIZE_2KB


#define SCL_SBL1_CODE_BASE               SCL_SBL1_IMAGE_BASE
#define SCL_SBL1_CODE_SIZE               SIZE_328KB
                                         
#define SCL_SBL1_VECTOR_BASE             SCL_SBL1_CODE_BASE
#define SCL_SBL1_VECTOR_SIZE             0x00000020
                                         
#define SCL_SBL1_STACK_BASE              (SCL_SBL1_CODE_BASE + SCL_SBL1_CODE_SIZE)
#define SCL_SBL1_STACK_SIZE              SIZE_12KB
#define SBL1_STACK_BASE                  (SCL_SBL1_STACK_BASE + SCL_SBL1_STACK_SIZE)

#define SCL_SBL1_DATA_BASE               (SCL_SBL1_STACK_BASE + SCL_SBL1_STACK_SIZE)
#define SCL_SBL1_DATA_SIZE               SIZE_48KB + DEVCFG_DATA_SECTION_SIZE

#define DEVCFG_DATA_SECTION_BASE         (SCL_SBL1_DATA_BASE + (SCL_SBL1_DATA_SIZE - DEVCFG_DATA_SECTION_SIZE))
#define DEVCFG_DATA_SECTION_SIZE         SIZE_4KB

#define SCL_SBL1_DATA_ZI_BASE            (SCL_SBL1_DATA_BASE + SCL_SBL1_DATA_SIZE)
#define SCL_SBL1_DATA_ZI_SIZE            SIZE_68KB
                                         
#define SCL_SBL1_PAGE_TABLE_BASE         (SCL_BOOT_IMEM_BASE_ADDR + SCL_BOOTROM_MEMORY_REGION)
#define SCL_SBL1_PAGE_TABLE_SIZE         SIZE_36KB

#define SCL_SBL1_SHARED_FUNCTIONS_TABLE_BASE (SCL_SBL1_PAGE_TABLE_BASE + SCL_SBL1_PAGE_TABLE_SIZE)
#define SCL_SBL1_SHARED_FUNCTIONS_TABLE_SIZE  SIZE_4KB

/* RPM Code RAM is used as scratch buffer during DDR Training and released once training is complete */
#define SCL_DDR_TRAINING_DATA_BUF_BASE   (SCL_RPM_CODE_RAM_BASE)
#define SCL_DDR_TRAINING_DATA_BUF_SIZE   SIZE_12KB

/* OCIMEM region defines */                                         
#define SCL_TZ_OCIMEM_BUFFER             SIZE_100KB
#define SCL_XBL_OCIMEM_BUFFER            SIZE_32KB

#define SCL_SYSTEM_DEBUG_BASE            (SCL_IMEM_BASE + SCL_TZ_OCIMEM_BUFFER)
#define SCL_SYSTEM_DEBUG_SIZE            SIZE_20KB
#define SCL_SYSTEM_DEBUG_CO_RO_BASE      (SCL_SYSTEM_DEBUG_BASE)
#define SCL_SYSTEM_DEBUG_CO_RO_SIZE      SIZE_12KB
#define SCL_SYSTEM_DEBUG_DATA_BASE       (SCL_SYSTEM_DEBUG_BASE + SCL_SYSTEM_DEBUG_CO_RO_SIZE)
#define SCL_SYSTEM_DEBUG_QSEE_INFO_SIZE  SIZE_1KB
#define SCL_SYSTEM_DEBUG_DATA_SIZE       (SCL_SYSTEM_DEBUG_SIZE - SCL_SYSTEM_DEBUG_CO_RO_SIZE - SCL_SYSTEM_DEBUG_QSEE_INFO_SIZE )
#define SCL_SYSTEM_DEBUG_QSEE_INFO_BASE  (SCL_SYSTEM_DEBUG_DATA_BASE + SCL_SYSTEM_DEBUG_DATA_SIZE)
                                         
#define SCL_SBL1_OCIMEM_DATA_BASE        (SCL_IMEM_BASE + SCL_TZ_OCIMEM_BUFFER + SCL_SYSTEM_DEBUG_SIZE)
#define SCL_SBL1_OCIMEM_DATA_SIZE        (SCL_XBL_OCIMEM_BUFFER - SCL_SYSTEM_DEBUG_SIZE)

#define SHARED_IMEM_SIZE                 SIZE_4KB
#define SHARED_IMEM_BASE                 (SCL_IMEM_BASE + SCL_IMEM_SIZE - SHARED_IMEM_SIZE - SIZE_16KB)
#define SHARED_IMEM_BOOT_BASE            SHARED_IMEM_BASE
#define SHARED_IMEM_BOOT_SIZE            200
#define SHARED_IMEM_USB_BASE             (SHARED_IMEM_BOOT_BASE + SHARED_IMEM_BOOT_SIZE)
#define SHARED_IMEM_USB_SIZE             200
#define SHARED_IMEM_BOOT_CDT_BASE        (SHARED_IMEM_USB_BASE + SHARED_IMEM_USB_SIZE)
#define SHARED_IMEM_BOOT_CDT_SIZE        0x0000400
#define SHARED_IMEM_DDR_BASE             (SHARED_IMEM_BOOT_CDT_BASE + SHARED_IMEM_BOOT_CDT_SIZE)
#define SHARED_IMEM_DDR_SIZE             200
#define SHARED_IMEM_HLOS_BASE            (SHARED_IMEM_DDR_BASE + SHARED_IMEM_DDR_SIZE)
#define SHARED_IMEM_HLOS_SIZE            200
#define SHARED_IMEM_RPM_BASE             (SHARED_IMEM_HLOS_BASE + SHARED_IMEM_HLOS_SIZE)
#define SHARED_IMEM_RPM_SIZE             8
#define SHARED_IMEM_QDSS_BASE            (SHARED_IMEM_RPM_BASE + SHARED_IMEM_RPM_SIZE)
#define SHARED_IMEM_QDSS_SIZE            12
#define SHARED_IMEM_SECUREMSM_BASE       (SHARED_IMEM_QDSS_BASE + SHARED_IMEM_QDSS_SIZE)
#define SHARED_IMEM_SECUREMSM_SIZE       512
#define SHARED_IMEM_PERIPHERAL_DEBUG_BASE (SHARED_IMEM_SECUREMSM_BASE + SHARED_IMEM_SECUREMSM_SIZE)
#define SHARED_IMEM_PERIPHERAL_DEBUG_SIZE 24
#define SHARED_IMEM_PIL_BASE             (SHARED_IMEM_PERIPHERAL_DEBUG_BASE + SHARED_IMEM_PERIPHERAL_DEBUG_SIZE)
#define SHARED_IMEM_PIL_SIZE             200
#define SHARED_IMEM_TZ_BASE              (SHARED_IMEM_PIL_BASE + SHARED_IMEM_PIL_SIZE)
#define SHARED_IMEM_TZ_SIZE              128
#define SHARED_IMEM_OEM_BASE             (SHARED_IMEM_TZ_BASE + SHARED_IMEM_TZ_SIZE)
#define SHARED_IMEM_OEM_SIZE             100
#define SHARED_IMEM_SDI_BASE             (SHARED_IMEM_OEM_BASE + SHARED_IMEM_OEM_SIZE)
#define SHARED_IMEM_SDI_SIZE             32
#define SHARED_IMEM_MODEM_BASE           (SHARED_IMEM_SDI_BASE + SHARED_IMEM_SDI_SIZE)
#define SHARED_IMEM_MODEM_SIZE           4
#define SHARED_IMEM_UNUSED_SPACE_BASE    (SHARED_IMEM_MODEM_BASE + SHARED_IMEM_MODEM_SIZE)
#define SHARED_IMEM_UNUSED_SPACE_SIZE    1152
#define SHARED_IMEM_BOOTROM_BASE         (SHARED_IMEM_UNUSED_SPACE_BASE + SHARED_IMEM_UNUSED_SPACE_SIZE)
#define SHARED_IMEM_BOOTROM_SIZE         100

/*Mini dump TOC (populating base SMEM address) (28 Bytes)*/
#define SHARED_IMEM_MD_BASE               (SHARED_IMEM_BASE + 0xB88)
#define SHARED_IMEM_MD_SIZE               28

#define SBL1_DEBUG_COOKIE_ADDR           (SHARED_IMEM_PERIPHERAL_DEBUG_BASE + 0x10)
#define SBL1_DEBUG_COOKIE_VAL            0x53444247


/* SBL's DDR section is shared by Loader DDR Data and Ramdump */
#define SCL_SBL1_DDR_BASE                0x45E00000
#define SCL_SBL1_DDR_SIZE                SIZE_1MB

#define SCL_SBL1_DDR_DATA_BASE           SCL_SBL1_DDR_BASE
#define SCL_SBL1_DDR_DATA_SIZE           SIZE_212KB
#define SCL_SBL1_DDR_PAGE_TABLE_BASE     SCL_SBL1_DDR_DATA_BASE
#define SCL_SBL1_DDR_PAGE_TABLE_SIZE     SIZE_64KB
#define SCL_SBL1_DDR_UNCACHED_ZI_BASE    (SCL_SBL1_DDR_PAGE_TABLE_BASE + SCL_SBL1_DDR_PAGE_TABLE_SIZE)
#define SCL_SBL1_DDR_UNCACHED_ZI_SIZE    SIZE_4KB
#define SCL_SBL1_DDR_ZI_BASE             (SCL_SBL1_DDR_UNCACHED_ZI_BASE + SCL_SBL1_DDR_UNCACHED_ZI_SIZE)  
#define SCL_SBL1_DDR_ZI_SIZE  (SCL_SBL1_DDR_DATA_SIZE - SCL_SBL1_DDR_PAGE_TABLE_SIZE - SCL_SBL1_DDR_UNCACHED_ZI_SIZE)

#define SCL_RAMDUMP_TOTAL_SIZE           (SCL_SBL1_DDR_SIZE - SCL_SBL1_DDR_DATA_SIZE)
#define SCL_RAMDUMP_CODE_BASE            (SCL_SBL1_DDR_BASE + SCL_SBL1_DDR_DATA_SIZE)
#define SCL_RAMDUMP_CODE_SIZE            SIZE_392KB
#define SCL_RAMDUMP_DLOAD_BUFFERS_BASE   (SCL_RAMDUMP_CODE_BASE + SCL_RAMDUMP_CODE_SIZE)
#define SCL_RAMDUMP_DLOAD_BUFFERS_SIZE   SIZE_64KB
#define SCL_RAMDUMP_DATA_BASE            (SCL_RAMDUMP_DLOAD_BUFFERS_BASE + SCL_RAMDUMP_DLOAD_BUFFERS_SIZE)
#define SCL_RAMDUMP_DATA_SIZE  (SCL_RAMDUMP_TOTAL_SIZE - SCL_RAMDUMP_CODE_SIZE - SCL_RAMDUMP_DLOAD_BUFFERS_SIZE)

#define SCL_LOADERTEST_TOTAL_SIZE        (SCL_LOADERTEST_CODE_SIZE + SCL_LOADERTEST_DATA_SIZE)
#define SCL_LOADERTEST_CODE_BASE         SCL_XBL_CORE_CODE_BASE
#define SCL_LOADERTEST_CODE_SIZE         SIZE_2MB
#define SCL_LOADERTEST_DATA_BASE         (SCL_XBL_CORE_CODE_BASE + SCL_LOADERTEST_CODE_SIZE)
#define SCL_LOADERTEST_DATA_SIZE         SIZE_2MB

#define SCL_SBL1_DDR_BOOT_LOG_META_INFO_SIZE    SCL_SBL1_BOOT_LOG_META_INFO_SIZE
#define SCL_SBL1_DDR_BOOT_LOG_BUF_SIZE          SIZE_6KB
#define SCL_SBL1_DDR_BOOT_TIME_MARKER_BUF_SIZE  SIZE_256B
#define SCL_SBL1_BOOT_LOG_META_INFO_SIZE    64
#define SCL_SBL1_BOOT_TIME_MARKER_BUF_SIZE  64
#define SCL_SBL1_BOOT_LOG_BUF_SIZE          SIZE_4KB

#define SIZE_15GB                          0x3C0000000
#define DDR_MEM_BASE_1                     0x40000000
#define DDR_MEM_SIZE_1                     SIZE_15GB
#define DDR_MEM_BASE_2                     0x800000000
#define DDR_MEM_SIZE_2                     SIZE_32GB

#define SCL_DDR_pIMEM_BASE               0x60100000
#define SCL_DDR_pIMEM_SIZE               SIZE_72MB

#define SCL_pIMEM_BASE                   0x10000000
#define SCL_pIMEM_SIZE                   SIZE_64MB
#define SCL_pIMEM_MINIMUM_SIZE           SIZE_2MB

#define SCL_SHARED_RAM_BASE              0x46000000
#define SCL_SHARED_RAM_SIZE              SIZE_2MB

#define SCL_QSEE_CODE_BASE               SCL_IMEM_BASE
#define SCL_QSEE_TOTAL_SIZE              SIZE_100KB

#define SCL_TZ_STAT_BASE                 0x60000000
#define SCL_TZ_STAT_BASE_SIZE            SIZE_1MB

#define SCL_MULTI_IMAGE_CODE_BASE        0x45F41000
#define SCL_MULTI_IMAGE_TOTAL_SIZE       SIZE_12KB

#define SCL_MULTI_IMAGE_QTI_CODE_BASE    0x45F40000
#define SCL_MULTI_IMAGE_QTI_TOTAL_SIZE   SIZE_12KB

#define SCL_SECDATA_BASE                 0x45FFF000
#define SCL_SECDATA_TOTAL_SIZE           SIZE_4KB

#define SCL_DEVICEPROG_ZI_BASE           SCL_QSEE_CODE_BASE
#define SCL_DEVICEPROG_ZI_SIZE           SCL_QSEE_TOTAL_SIZE

#define SCL_DDI_ZI_BASE 				 SCL_QSEE_CODE_BASE
#define SCL_DDI_ZI_SIZE 				 SCL_QSEE_TOTAL_SIZE
#define SCL_QHEE_CODE_BASE                  0x45700000
#define SCL_QHEE_TOTAL_SIZE                 SIZE_6MB

#define SCL_XBL_CORE_CODE_BASE              0x5FC00000
#define SCL_XBL_CORE_TOTAL_SIZE             0x00800000

#define PBL_APPS_ROM_BASE                   0x00100000
#define PBL_APPS_ROM_SIZE                   SIZE_144KB

#define SCL_IRAM_BASE  SCL_BOOT_IMEM_BASE_ADDR
#define SCL_IRAM_SIZE  SCL_BOOT_IMEM_BASE_SIZE

/* IPA Ramdump memory regions */
#define SCL_IPA_IU_BASE    0x05860000
#define SCL_IPA_IU_SIZE    0x1F00
#define SCL_IPA_SRAM_BASE  0x05847000
#define SCL_IPA_SRAM_SIZE  0x3000 
#define SCL_IPA_MBOX_BASE  0x05872000
#define SCL_IPA_MBOX_SIZE  0x100
#define SCL_IPA_HRAM_BASE  0x0584A000
#define SCL_IPA_HRAM_SIZE  0x1C54
#define SCL_IPA_SEQ_BASE   0x0585E000
#define SCL_IPA_SEQ_SIZE   0x1FC
#define SCL_IPA_GSI_BASE   0x05806000 
#define SCL_IPA_GSI_SIZE   0x1000

/* DCC regions */
#define SCL_DCC_SRAM_BASE 0x01BED000
#define SCL_DCC_SRAM_SIZE SIZE_12KB
#define SCL_DCC_CFG       0x01BE2000
#define SCL_DCC_CFG_SIZE  0x1000

/*DTTS regions*/
/*DTTS regions*/
#define SCL_DDR0_DTTS_REGION0_BASE 0x44B9000
#define SCL_DDR0_DTTS_REGION0_SIZE 0x0

#define SCL_DDR0_DTTS_REGION1_BASE 0x44B7000
#define SCL_DDR0_DTTS_REGION1_SIZE 0x0

#define CACHE_LINE_LENGTH_BYTES (64)

/*===========================================================================
                Defines to support PMIC image loading 
===========================================================================*/

/* PMIC config base in RPM Code RAM and size  */
#define SCL_PMIC_CONFIG_BUF_BASE  (SCL_RPM_CODE_RAM_BASE + SIZE_28KB)
#define SCL_PMIC_CONFIG_BUF_SIZE  SIZE_64KB

/* Below is temp buffer base for hash segment used by ELF loader in loading images before DDR init */
#define HASH_SEGMENT_TEMP_BASE (SCL_PMIC_CONFIG_BUF_BASE + SCL_PMIC_CONFIG_BUF_SIZE)
#define HASH_SEGMENT_SIZE SIZE_24KB

/* reuse PMIC buffer for devcfg prior to loading pmic */
#define DEVCFG_META_SECTION_BASE (SCL_PMIC_CONFIG_BUF_BASE)
#define DEVCFG_DATA_BUFFER_BASE (DEVCFG_META_SECTION_BASE+0x14)

/*===========================================================================
                 Defines to support enhanced boot logging
============================================================================*/
#define BOOT_LOGGER_BOOT_CONFIG_FUSE_ADDRESS           HWIO_BOOT_CONFIG_ADDR
#define BOOT_LOGGER_JTAG_ID_FUSE_ADDRESS               HWIO_JTAG_ID_ADDR
#define BOOT_LOGGER_OEM_ID_FUSE_ADDRESS                HWIO_OEM_ID_ADDR
#define BOOT_LOGGER_SERIAL_NUM_FUSE_ADDRESS            HWIO_SERIAL_NUM_ADDR
#define BOOT_LOGGER_OEM_CONFIG_ROW_0_FUSE_ADDRESS      HWIO_QFPROM_CORR_OEM_CONFIG_ROW0_LSB_ADDR
#define BOOT_LOGGER_OEM_CONFIG_ROW_1_FUSE_ADDRESS      HWIO_QFPROM_CORR_OEM_CONFIG_ROW1_LSB_ADDR 
#define BOOT_LOGGER_FEATURE_CONFIG_ROW_0_FUSE_ADDRESS  HWIO_QFPROM_CORR_FEAT_CONFIG_ROW0_LSB_ADDR
#define BOOT_LOGGER_FEATURE_CONFIG_ROW_1_FUSE_ADDRESS  HWIO_QFPROM_CORR_FEAT_CONFIG_ROW1_LSB_ADDR


/*===========================================================================
                      FEATURE DEFINES USED ACROSS DRIVERS
===========================================================================*/

#define PBL_PATCH_VERSION ((HWIO_FEATURE_CONFIG8_INM(HWIO_FEATURE_CONFIG8_APPS_PBL_PATCH_VERSION_BMSK))>>(HWIO_FEATURE_CONFIG8_APPS_PBL_PATCH_VERSION_SHFT));
#define DDR_XO_SPEED_IN_KHZ 19200
#define BOOT_TEMP_CHECK_THRESHOLD_DEGC
#undef  FEATURE_USE_PBL_SECBOOT_API
#define FEATURE_EMPTY_L1_PAGE_TABLE

/* Enablement flag for asynchronous uart output */
#define BOOT_ASYNC_UART_FEATURE

/* Enablement flags for boot profiler feature below */
#define BOOT_PROFILER_FEATURE  /* Enable boot profiler overall feature can
                                  remove/comment out to completely disable */

/* Set current profiler level
   0 - Profiling messges only
   1 - High level debug messages and level 0
   2 - Low level debug messages and levels 1 and 0 */
#define BOOT_PROFILER_LEVEL 0

/* Enable boot profiler for boot code
   Uncomment the following to enable */
//#define SBL_PROFILER_FEATURE

/* Driver team must define macros which map to boot_profiler* macros. 
   These driver-defined macros to be defined in "[driver]_profile.h".
   After driver has defined and placed these, uncomment the following
   lines to enable for any particular driver(commented out by default) */
//#define EFS_PROFILER_FEATURE

//#define DAL_PROFILER_FEATURE

//#define TLMM_PROFILER_FEATURE

//#define APT_PROFILER_FEATURE

//#define HOTPLUG_PROFILER_FEATURE

//#define SMEM_PROFILER_FEATURE

//#define PLATFORMINFO_PROFILER_FEATURE

//#define PMIC_PROFILER_FEATURE

//#define CLK_PROFILER_FEATURE

//#define VSENSE_PROFILER_FEATURE

//#define HSUSB_PROFILER_FEATURE

//#define BUSYWAIT_PROFILER_FEATURE

//#define BUS_PROFILER_FEATURE

//#define DDR_PROFILER_FEATURE

//#define FLASH_PROFILER_FEATURE

//#define CRYPTO_PROFILER_FEATURE

//#define SECBOOT_PROFILER_FEATURE

//#define UART_PROFILER_FEATURE

//#define POWER_PROFILER_FEATURE

//#define LIMITS_PROFILER_FEATURE

//#define SECIMG_AUTH_PROFILER_FEATURE

//#define BOOT_CRASHDUMP_FEATURE
#endif  /* _TARGET_CUST_H */
