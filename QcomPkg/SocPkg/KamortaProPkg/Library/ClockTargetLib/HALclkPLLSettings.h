#ifndef __HALCLKPLLSETTINGS_H__
#define __HALCLKPLLSETTINGS_H__

/*
==============================================================================

FILE:         HALclkPLLSettings.h

DESCRIPTION:
  PLL CONFIG/TEST/USER_CTL settings auto-generated from PLL HSRs...
    SM4250v1 (kamorta_1.0): 3.0


==============================================================================

$Header: //components/dev/boot.xf/4.1/apyata.boot.xf.4.1.kmf/QcomPkg/SocPkg/KamortaPkg/Library/ClockTargetLib/HALclkPLLSettings.h#1 $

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
#define HAL_CLK_GCC_GPLL0_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL0_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL0_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL0_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL0_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL0_L_VALUE                                         0x0000001F
#define HAL_CLK_GCC_GPLL0_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GCC_GPLL0_ALPHA_VALUE_U                                   0x00000040
#define HAL_CLK_GCC_GPLL1_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL1_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL1_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL1_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL1_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL1_L_VALUE_LOWSVS                                  0x0000001C
#define HAL_CLK_GCC_GPLL1_ALPHA_VALUE_LOWSVS                              0x00000000
#define HAL_CLK_GCC_GPLL1_ALPHA_VALUE_LOWSVS_U                            0x00000080
#define HAL_CLK_GCC_GPLL10_CONFIG_CTL                                     0x4001055B
#define HAL_CLK_GCC_GPLL10_TEST_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL10_TEST_CTL_U                                     0x00000001
#define HAL_CLK_GCC_GPLL10_USER_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL10_USER_CTL_U                                     0x00000004
#define HAL_CLK_GCC_GPLL10_L_VALUE_NOMINAL                                0x0000003C
#define HAL_CLK_GCC_GPLL10_ALPHA_VALUE_NOMINAL                            0x00000000
#define HAL_CLK_GCC_GPLL11_CONFIG_CTL                                     0x4001055B
#define HAL_CLK_GCC_GPLL11_TEST_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL11_TEST_CTL_U                                     0x00000001
#define HAL_CLK_GCC_GPLL11_USER_CTL                                       0x00000000
#define HAL_CLK_GCC_GPLL11_USER_CTL_U                                     0x00000004
#define HAL_CLK_GCC_GPLL11_L_VALUE_NOMINAL                                0x00000028
#define HAL_CLK_GCC_GPLL11_ALPHA_VALUE_NOMINAL                            0x00000000
#define HAL_CLK_GCC_GPLL2_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL2_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL2_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL2_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL2_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL2_L_VALUE                                         0x00000024
#define HAL_CLK_GCC_GPLL2_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GCC_GPLL3_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL3_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL3_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL3_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL3_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL3_L_VALUE                                         0x00000037
#define HAL_CLK_GCC_GPLL3_ALPHA_VALUE                                     0x55555555
#define HAL_CLK_GCC_GPLL3_ALPHA_VALUE_U                                   0x00000085
#define HAL_CLK_GCC_GPLL4_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL4_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL4_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL4_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL4_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL4_L_VALUE                                         0x0000002A
#define HAL_CLK_GCC_GPLL4_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GCC_GPLL5_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL5_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL5_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL5_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL5_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL5_L_VALUE                                         0x00000030
#define HAL_CLK_GCC_GPLL5_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GCC_GPLL5_ALPHA_VALUE_U                                   0x00000098
#define HAL_CLK_GCC_GPLL6_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL6_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL6_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL6_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL6_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL6_L_VALUE                                         0x00000028
#define HAL_CLK_GCC_GPLL6_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GCC_GPLL7_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL7_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL7_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL7_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL7_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL7_L_VALUE                                         0x0000002A
#define HAL_CLK_GCC_GPLL7_ALPHA_VALUE                                     0x55555555
#define HAL_CLK_GCC_GPLL7_ALPHA_VALUE_U                                   0x00000015
#define HAL_CLK_GCC_GPLL8_CONFIG_CTL                                      0x4001055B
#define HAL_CLK_GCC_GPLL8_TEST_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL8_TEST_CTL_U                                      0x00000001
#define HAL_CLK_GCC_GPLL8_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL8_USER_CTL_U                                      0x00000004
#define HAL_CLK_GCC_GPLL8_L_VALUE_NOMINAL                                 0x00000030
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_NOMINAL                             0x00000000
#define HAL_CLK_GCC_GPLL8_ALPHA_VALUE_NOMINAL_U                           0x00000070
#define HAL_CLK_GCC_GPLL9_CONFIG_CTL                                      0x00004289
#define HAL_CLK_GCC_GPLL9_TEST_CTL                                        0x08000000
#define HAL_CLK_GCC_GPLL9_USER_CTL                                        0x00000000
#define HAL_CLK_GCC_GPLL9_L_VALUE                                         0x0000003C
#define HAL_CLK_GCC_GPLL9_ALPHA_VALUE                                     0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_CONFIG_CTL                             0x4001055B
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_TEST_CTL                               0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_TEST_CTL_U                             0x00000001
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_USER_CTL                               0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_USER_CTL_U                             0x00000004
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_SVS_L1                         0x0000003E
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_SVS_L1                     0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_SVS_L1_U                   0x00000080
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_TURBO                          0x0000005D
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_TURBO                      0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_TURBO_U                    0x000000C0
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_L_VALUE_TURBO_L1                       0x00000066
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_TURBO_L1                   0x55555555
#define HAL_CLK_GPU_CC_GPU_CC_PLL0_ALPHA_VALUE_TURBO_L1_U                 0x00000015
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_CONFIG_CTL                             0x4001055B
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_TEST_CTL                               0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_TEST_CTL_U                             0x00000001
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_USER_CTL                               0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_USER_CTL_U                             0x00000004
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_L_VALUE_LOWSVS                         0x00000021
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_ALPHA_VALUE_LOWSVS                     0x55555555
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_ALPHA_VALUE_LOWSVS_U                   0x00000055
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_L_VALUE_SVS                            0x00000030
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_ALPHA_VALUE_SVS                        0x00000000
#define HAL_CLK_GPU_CC_GPU_CC_PLL1_ALPHA_VALUE_SVS_U                      0x00000070
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_CONFIG_CTL                  0x4001055B
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_TEST_CTL                    0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_TEST_CTL_U                  0x00000001
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_USER_CTL                    0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_USER_CTL_U                  0x00000004
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_L_VALUE                     0x00000020
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_PLL_ALPHA_VALUE                 0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_CONFIG_CTL               0x00F55785
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_CONFIG_CTL_U             0x52018000
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_TEST_CTL                 0x08E09400
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_TEST_CTL_U               0x001E0080
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_USER_CTL                 0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_USER_CTL_U               0x01E4E082
#define HAL_CLK_LPASS_AON_CC_LPASS_AON_CC_RO_PLL_L_VALUE                  0x00000493
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_CONFIG_CTL                 0x4001055B
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_TEST_CTL                   0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_TEST_CTL_U                 0x00000001
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_USER_CTL                   0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_USER_CTL_U                 0x00000004
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_L_VALUE_LOWSVS             0x00000015
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_ALPHA_VALUE_LOWSVS         0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_L_VALUE_SVS                0x0000001F
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_ALPHA_VALUE_SVS            0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_L_VALUE_SVS_L1             0x00000026
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_ALPHA_VALUE_SVS_L1         0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_L_VALUE_NOMINAL            0x0000002D
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_ALPHA_VALUE_NOMINAL        0x00000000
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_L_VALUE_TURBO              0x00000034
#define HAL_CLK_LPASS_AON_CC_LPASS_QDSP6SS_PLL_ALPHA_VALUE_TURBO          0x00000000
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_CONFIG_CTL          0x4001055B
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_TEST_CTL            0x00000000
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_TEST_CTL_U          0x00000001
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_USER_CTL            0x00000000
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_USER_CTL_U          0x00000004
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_L_VALUE             0x00000020
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_DIG_PLL_ALPHA_VALUE         0x00000000
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_PLL_CONFIG_CTL              0x00004289
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_PLL_TEST_CTL                0x08000000
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_PLL_USER_CTL                0x00000000
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_PLL_L_VALUE                 0x0000003A
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_PLL_ALPHA_VALUE             0xCCCCCCCC
#define HAL_CLK_LPASS_AUDIO_CC_LPASS_AUDIO_CC_PLL_ALPHA_VALUE_U           0x000000CC
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_CONFIG_CTL                          0x00E3D586
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_CONFIG_CTL_U                        0x40073000
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_TEST_CTL                            0x00400000
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_TEST_CTL_U                          0x001E0000
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_USER_CTL                            0x00000000
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_USER_CTL_U                          0x00250022
#define HAL_CLK_MAPSS_CC_MAPSS_CC_PLL_L_VALUE                             0x00000001
#define HAL_CLK_MSS_CC_MPLL0_CONFIG_CTL                                   0x4001055B
#define HAL_CLK_MSS_CC_MPLL0_TEST_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL0_TEST_CTL_U                                   0x00000001
#define HAL_CLK_MSS_CC_MPLL0_USER_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL0_USER_CTL_U                                   0x00000004
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_SVS_L1                               0x00000021
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_SVS_L1                           0x00000000
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_LOWSVS                               0x00000023
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_LOWSVS                           0x00000000
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_NOMINAL                              0x00000028
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_NOMINAL                          0x00000000
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_NOMINAL_L1                           0x0000002B
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_NOMINAL_L1                       0x00000000
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_TURBO                                0x00000030
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_TURBO                            0x00000000
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_SVS                                  0x00000031
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_SVS                              0x00000000
#define HAL_CLK_MSS_CC_MPLL0_L_VALUE_TURBO_L1                             0x00000034
#define HAL_CLK_MSS_CC_MPLL0_ALPHA_VALUE_TURBO_L1                         0x00000000
#define HAL_CLK_MSS_CC_MPLL1_CONFIG_CTL                                   0x00004289
#define HAL_CLK_MSS_CC_MPLL1_TEST_CTL                                     0x08000000
#define HAL_CLK_MSS_CC_MPLL1_USER_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL1_L_VALUE                                      0x0000003C
#define HAL_CLK_MSS_CC_MPLL1_ALPHA_VALUE                                  0x00000000
#define HAL_CLK_MSS_CC_MPLL2_CONFIG_CTL                                   0x4001055B
#define HAL_CLK_MSS_CC_MPLL2_TEST_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL2_TEST_CTL_U                                   0x00000001
#define HAL_CLK_MSS_CC_MPLL2_USER_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL2_USER_CTL_U                                   0x00000004
#define HAL_CLK_MSS_CC_MPLL2_L_VALUE_LOWSVS                               0x0000002A
#define HAL_CLK_MSS_CC_MPLL2_ALPHA_VALUE_LOWSVS                           0x00000000
#define HAL_CLK_MSS_CC_MPLL2_L_VALUE_NOMINAL                              0x0000002D
#define HAL_CLK_MSS_CC_MPLL2_ALPHA_VALUE_NOMINAL                          0x00000000
#define HAL_CLK_MSS_CC_MPLL2_L_VALUE_NOMINAL_L1                           0x00000032
#define HAL_CLK_MSS_CC_MPLL2_ALPHA_VALUE_NOMINAL_L1                       0x00000000
#define HAL_CLK_MSS_CC_MPLL2_L_VALUE_TURBO                                0x00000037
#define HAL_CLK_MSS_CC_MPLL2_ALPHA_VALUE_TURBO                            0x00000000
#define HAL_CLK_MSS_CC_MPLL2_L_VALUE_SVS                                  0x0000003E
#define HAL_CLK_MSS_CC_MPLL2_ALPHA_VALUE_SVS                              0x00000000
#define HAL_CLK_MSS_CC_MPLL2_L_VALUE_SVS_L1                               0x0000004C
#define HAL_CLK_MSS_CC_MPLL2_ALPHA_VALUE_SVS_L1                           0x00000000
#define HAL_CLK_MSS_CC_MPLL3_CONFIG_CTL                                   0x4001055B
#define HAL_CLK_MSS_CC_MPLL3_TEST_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL3_TEST_CTL_U                                   0x00000001
#define HAL_CLK_MSS_CC_MPLL3_USER_CTL                                     0x00000000
#define HAL_CLK_MSS_CC_MPLL3_USER_CTL_U                                   0x00000004
#define HAL_CLK_MSS_CC_MPLL3_L_VALUE_SVS                                  0x0000001F
#define HAL_CLK_MSS_CC_MPLL3_ALPHA_VALUE_SVS                              0x00000000
#define HAL_CLK_MSS_CC_MPLL3_L_VALUE_SVS_L1                               0x00000026
#define HAL_CLK_MSS_CC_MPLL3_ALPHA_VALUE_SVS_L1                           0x00000000
#define HAL_CLK_MSS_CC_MPLL3_L_VALUE_LOWSVS                               0x0000002A
#define HAL_CLK_MSS_CC_MPLL3_ALPHA_VALUE_LOWSVS                           0x00000000
#define HAL_CLK_MSS_CC_MPLL3_L_VALUE_NOMINAL                              0x0000002D
#define HAL_CLK_MSS_CC_MPLL3_ALPHA_VALUE_NOMINAL                          0x00000000
#define HAL_CLK_MSS_CC_MPLL3_L_VALUE_NOMINAL_L1                           0x00000030
#define HAL_CLK_MSS_CC_MPLL3_ALPHA_VALUE_NOMINAL_L1                       0x00000000
#define HAL_CLK_MSS_CC_MPLL3_L_VALUE_TURBO                                0x00000034
#define HAL_CLK_MSS_CC_MPLL3_ALPHA_VALUE_TURBO                            0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_CONFIG_CTL                   0x4001055B
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_TEST_CTL                     0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_TEST_CTL_U                   0x00000001
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_USER_CTL                     0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_USER_CTL_U                   0x00000004
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_L_VALUE_SVS                  0x0000001D
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_ALPHA_VALUE_SVS              0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_L_VALUE_SVS_L1               0x00000023
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_ALPHA_VALUE_SVS_L1           0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_L_VALUE_LOWSVS               0x00000026
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_ALPHA_VALUE_LOWSVS           0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_L_VALUE_NOMINAL              0x0000002B
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_ALPHA_VALUE_NOMINAL          0x00000000
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_L_VALUE_TURBO                0x00000034
#define HAL_CLK_TURING_CC_TURING_QDSP6SS_PLL_ALPHA_VALUE_TURBO            0x00000000
#define HAL_CLK_WCSS_CC_WPLL0_CONFIG_CTL                                  0x00004289
#define HAL_CLK_WCSS_CC_WPLL0_TEST_CTL                                    0x08000000
#define HAL_CLK_WCSS_CC_WPLL0_USER_CTL                                    0x00000000

#endif /* __HALCLKPLLSETTINGS_H__ */

