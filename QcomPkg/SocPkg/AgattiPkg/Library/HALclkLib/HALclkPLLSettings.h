#ifndef __HALCLKPLLSETTINGS_H__
#define __HALCLKPLLSETTINGS_H__

/*
==============================================================================

FILE:         HALclkPLLSettings.h

DESCRIPTION:
  PLL CONFIG/TEST/USER_CTL settings auto-generated from PLL HSRs...
    QM2xxv1 (agatti_1.0): 3.0


==============================================================================

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/HALclkLib/HALclkPLLSettings.h#2 $

==============================================================================
            Copyright (c) 2019 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================

*/

/*=========================================================================
      Definitions
==========================================================================*/

#define HAL_CLK_DISP_CC_DISP_CC_PLL0_CONFIG_CTL                           0x4001055B
#define HAL_CLK_DISP_CC_DISP_CC_PLL0_TEST_CTL                             0x00000000
#define HAL_CLK_DISP_CC_DISP_CC_PLL0_TEST_CTL_U                           0x00000001
#define HAL_CLK_DISP_CC_DISP_CC_PLL0_USER_CTL                             0x00000000
#define HAL_CLK_DISP_CC_DISP_CC_PLL0_USER_CTL_U                           0x00000004
#define HAL_CLK_DISP_CC_DISP_CC_PLL0_L_VALUE                              0x00000028
#define HAL_CLK_DISP_CC_DISP_CC_PLL0_ALPHA_VALUE                          0x00000000
#define HAL_CLK_GCC_GPLL10_CONFIG_CTL                                     0x4001055B
#define HAL_CLK_GCC_GPLL10_TEST_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL10_TEST_CTL_U                                     0x00000001
#define HAL_CLK_GCC_GPLL10_USER_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL10_USER_CTL_U                                     0x00000004
#define HAL_CLK_GCC_GPLL11_CONFIG_CTL                                     0x4001055B
#define HAL_CLK_GCC_GPLL11_TEST_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL11_TEST_CTL_U                                     0x00000001
#define HAL_CLK_GCC_GPLL11_USER_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL11_USER_CTL_U                                     0x00000004
#define HAL_CLK_GCC_GPLL11_L_VALUE_SVS                                    0x0000001F
#define HAL_CLK_GCC_GPLL11_ALPHA_VALUE_SVS                                0x00000000
#define HAL_CLK_GCC_GPLL11_ALPHA_VALUE_SVS_U                              0x00000040
#define HAL_CLK_GCC_GPLL11_L_VALUE_NOMINAL                                0x00000028
#define HAL_CLK_GCC_GPLL11_ALPHA_VALUE_NOMINAL                            0x00000000
#define HAL_CLK_GCC_GPLL8_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL8_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL8_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL8_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL8_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL8_L_VALUE_SVS_L1                                  0x0000001B
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_SVS_L1                              0x55555555
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_SVS_L1_U                            0x000000C5
#define HAL_CLK_GCC_GPLL8_L_VALUE_TURBO                                   0x0000001E
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_TURBO                               0x55555555
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_TURBO_U                             0x00000035
#define HAL_CLK_GCC_GPLL8_L_VALUE_SVS                                     0x00000029
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_SVS                                 0xAAAAAAAA
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_SVS_U                               0x000000AA
#define HAL_CLK_GCC_GPLL8_L_VALUE_NOMINAL                                 0x00000030
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_NOMINAL                             0x00000000
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_NOMINAL_U                           0x00000070
#define HAL_CLK_GCC_GPLL9_CONFIG_CTL                                      0x00004289
#define HAL_CLK_GCC_GPLL9_TEST_CTL                                        0x08000000
#define HAL_CLK_GCC_GPLL9_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL9_L_VALUE                                         0x0000003C
#define HAL_CLK_GCC_GPLL9_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_CONFIG_CTL                             0x200D4828
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_CONFIG_CTL_U                           0x00000006
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_TEST_CTL                               0x1C000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_TEST_CTL_U                             0x00004000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_USER_CTL                               0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_LOWSVS                         0x00000021
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_LOWSVS                     0x00005555
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_SVS                            0x00000030
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_SVS                        0x00007000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_SVS_L1                         0x0000003F
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_SVS_L1                     0x00008000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_TURBO                          0x00000068
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_TURBO                      0x00002AAA
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_TURBO_L1                       0x00000078
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_TURBO_L1                   0x0000CAAA

#endif /* __HALCLKPLLSETTINGS_H__ */

