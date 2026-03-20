/*
===========================================================================

FILE:         hal_mdp_source.h

===========================================================================
  Copyright (c) 2010-2017, 2019 Qualcomm Technologies, Inc.  All Rights Reserved.
  Qualcomm Technologies Proprietary and Confidential.
===========================================================================
*/

/* -----------------------------------------------------------------------
 * Includes
 * ----------------------------------------------------------------------- */

#include "hal_mdp_i.h"
#include "hal_mdp.h"


#ifdef __cplusplus
extern "C" {
#endif

static uint32 aSep1DLUTs[10][33] = { // [10][33] - 32 bit uint
    /* upscale    */{ 0x0       , 0xFE000200, 0xFC000400, 0xFAFF0700, 0xF9FE0AFF, 0xF8FC0DFF, 0xF6FB10FF, 0xF6F913FE, 0xF4F717FE, 0xF2F51BFE, 0xF2F21FFD, 0xF1EF23FD, 0xF1EC27FC, 0xF0E92CFB, 0xEFE630FB, 0xEFE235FA, 0xEEDE3AFA, 0xEEDA3FF9, 0xEED644F8, 0xEDD249F8, 0xEECD4EF7, 0xEDC953F7, 0xEDC459F6, 0xEEBF5EF5, 0xEDBB64F4, 0xEDB56AF4, 0xEEB06FF3, 0xEEAB74F3, 0xEEA67AF2, 0xEEA180F1, 0xEF9B85F1, 0xEF968BF0, 0xF09090F0 },
    /* ds < 1.25  */{ 0x0       ,   0xFC0400,   0xF80800,   0xF40C00,  0xF01000,    0xEC1400,   0xE81800,   0xE41C00,   0xE02000,   0xDC2400,   0xD82800,   0xD42C00,   0xD03000,   0xCC3400,   0xC83800,   0xC43C00,   0xC04000,   0xBC4400,   0xB84800,   0xB44C00,   0xB05000,   0xAC5400,   0xA85800,   0xA45C00,   0xA06000,   0x9C6400,   0x986800,   0x946C00,   0x907000,   0x8C7400,   0x887800,   0x847C00,   0x808000 }, 
    /* ds < 1.50  */{ 0x1ACD1900, 0x19CA1D00, 0x18C82000, 0x17C62300, 0x17C32600, 0x16C12900, 0x15BE2D00, 0x14BC3000, 0x13BA3300, 0x13B73600, 0x12B53900, 0x11B23D00, 0x10B04000,  0xFAE4300,  0xFAB4600,  0xEA94900,  0xDA64D00,  0xCA45000,  0xBA25300,  0xB9F5600,  0xA9D5900,  0x99A5D00,  0x8986000,  0x7966300,  0x6936700,  0x5916A00,  0x58E6D00,  0x48C7000,  0x38A7300,  0x2877700,  0x1857A00,  0x1827D00,   0x808000 }, 
    /* ds < 1.75  */{ 0x2BAB2A00, 0x2AA92D00, 0x28A83000, 0x27A73200, 0x26A53500, 0x24A43800, 0x23A33A00, 0x22A13D00, 0x20A04000, 0x1F9F4200, 0x1E9D4500, 0x1C9C4800, 0x1B9B4A00, 0x1A994D00, 0x18985000, 0x17975200, 0x16955500, 0x14945800, 0x13935A00, 0x12915D00, 0x10906000,  0xF8F6200,  0xD8D6600,  0xC8C6800,  0xA8B6B00,  0x9896E00,  0x8887000,  0x6877300,  0x5857600,  0x4847800,  0x2837B00,  0x1817E00,   0x808000 }, 
    /* ds < 2.00  */{ 0x37923700, 0x35923900, 0x34913B00, 0x32913D00, 0x30904000, 0x2F8F4200, 0x2D8F4400, 0x2B8E4700, 0x298E4900, 0x288D4B00, 0x268D4D00, 0x248C5000, 0x238B5200, 0x218B5400, 0x1F8A5700, 0x1D8A5900, 0x1C895B00, 0x1A895D00, 0x18886000, 0x17876200, 0x14876500, 0x13866700, 0x11866900,  0xF856C00,  0xD856E00,  0xC847000,  0xA837300,  0x8837500,  0x7827700,  0x5827900,  0x3817C00,  0x1817E00,   0x808000 }, 
    /* ds < 2.50  */{ 0x40804000, 0x3E804200, 0x3C804400, 0x3A804600, 0x38804800, 0x36804A00, 0x34804C00, 0x32804E00, 0x30805000, 0x2E805200, 0x2C805400, 0x2A805600, 0x28805800, 0x26805A00, 0x24805C00, 0x22805E00, 0x20806000, 0x1E806200, 0x1C806400, 0x1A806600, 0x18806800, 0x16806A00, 0x14806C00, 0x12806E00, 0x10807000,  0xE807200,  0xC807400,  0xA807600,  0x8807800,  0x6807A00,  0x4807C00,  0x2807E00,   0x808000 }, 
    /* ds < 3.00  */{ 0x4D664D00, 0x4C664D01, 0x4B664E01, 0x49664F02, 0x47665003, 0x45665104, 0x44665105, 0x42665305, 0x41665306, 0x3F665407, 0x3D665508, 0x3C665509, 0x3A665709, 0x3966570A, 0x3766580B, 0x3566590C, 0x3466590D, 0x32675A0D, 0x30675B0E, 0x2E675C0F, 0x2D675C10, 0x2B675E10, 0x2A675E11, 0x28675F12, 0x26676013, 0x25676014, 0x23676214, 0x22676215, 0x20676316, 0x1E676417, 0x1C676518, 0x1B676618, 0x19676719 }, 
    /* ds < 3.50  */{ 0x56555500, 0x55555501, 0x53555503, 0x52555504, 0x51555505, 0x4F555507, 0x4E555508, 0x4D555509, 0x4B55550B, 0x4A55550C, 0x4955550D, 0x4755550F, 0x46555510, 0x45555511, 0x43555513, 0x42555514, 0x41555515, 0x3F555517, 0x3E555518, 0x3D555519, 0x3B55551B, 0x3A55551C, 0x3955551D, 0x3755551F, 0x36555520, 0x35555521, 0x33555523, 0x32555524, 0x31555525, 0x2F555527, 0x2E555528, 0x2D555529, 0x2B55552B }, 
    /* ds < 4.00  */{ 0x4A494924, 0x49494925, 0x49494925, 0x48494926, 0x47494927, 0x47494927, 0x46494928, 0x46494928, 0x45494929, 0x45494929, 0x4449492A, 0x4349492B, 0x4349492B, 0x4249492C, 0x4249492C, 0x4149492D, 0x4149492D, 0x4049492E, 0x3F49492F, 0x3F49492F, 0x3E494930, 0x3E494930, 0x3D494931, 0x3D494931, 0x3C494932, 0x3B494933, 0x3B494933, 0x3A494934, 0x3A494934, 0x39494935, 0x39494935, 0x38494936, 0x37494937 }, 
    /* ds = 4.00  */{ 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040, 0x40404040 }
};
/****************************************************************************
*
** FUNCTION: HAL_MDP_Get_DestScaler_BaseOffset()
*/
/*!
* \brief
*     Returns the offset of Destination scaler register block from first layer's SSPP address
*
* \param [in]   eDestPipe         - Destination pipe id
*
* \retval uint32
*
****************************************************************************/
static uintPtr HAL_MDP_Get_DestScaler_BaseOffset(HAL_MDP_DestinationPipeId   eDestPipe)
{
   uintPtr      uRegOffset        = 0;

   uRegOffset = uMDPDestScalerRegBaseOffset[eDestPipe];

   return uRegOffset;
}


/****************************************************************************
*
** FUNCTION: HAL_MDP_QSEED_LUTConfig()
*/
/*!
* \brief
*     Configures the QSEED LUT
*
* \param [in] uRegOffset            - Scalar register offset
* \param [in] psScalarConfig        - QSEED LUT configuration
*
* \retval NONE
*
****************************************************************************/
static void HAL_MDP_QSEED_LUTConfig(uintPtr                   uScalarRegOffset,
                                    HAL_MDP_ScalarConfigType  *psScalarConfig)
{
  uint32 COEF_SEP_INFO[2][2] = 
  {
    { 33,  0x000  },
    { 33,  0x200  },
  };

  bool32  enableWr[2] =
  {
    psScalarConfig->bYSepWriteEnable,
    psScalarConfig->bUVSepWriteEnable
  };

  uint32*  wrLut[2] = 
  {
    NULL, NULL
  };

  uint32  lutValue[2] = 
  {
    psScalarConfig->eYSepLutIndex,
    psScalarConfig->eUVSepLutIndex
  };

  uint32     uFilterId           = 0;
  uintPtr    uQseed3CoefBase     = 0;
  uint32     uRegIndex           = 0;
  uint32     uLutIndex           = 0;
  uint32     uCoefTabSize        = 0;
  uintPtr    uRegAddr            = 0;
  uint32     uLutCtrl            = 0;
  
  if ( psScalarConfig->bYSepWriteEnable ||
       psScalarConfig->bUVSepWriteEnable )
  {
    if((psScalarConfig->bYSepWriteEnable) &&
       (psScalarConfig->eYSepLutIndex >= HAL_MDP_QSEED_LUT_INDEX_0) &&
       (psScalarConfig->eYSepLutIndex <  HAL_MDP_QSEED_LUT_INDEX_MAX))
    {
      wrLut[0] = (uint32 *)&aSep1DLUTs[psScalarConfig->eYSepLutIndex - HAL_MDP_QSEED_LUT_INDEX_0];
    }

    if((psScalarConfig->bUVSepWriteEnable) && 
       (psScalarConfig->eUVSepLutIndex >= HAL_MDP_QSEED_LUT_INDEX_0) &&
       (psScalarConfig->eUVSepLutIndex < HAL_MDP_QSEED_LUT_INDEX_MAX))
    {
      wrLut[1] = (uint32 *)&aSep1DLUTs[psScalarConfig->eUVSepLutIndex - HAL_MDP_QSEED_LUT_INDEX_0];
    }

    for (uFilterId = 0; uFilterId < (sizeof(enableWr)/sizeof(enableWr[0])); uFilterId++)
    { 
      if ((enableWr[uFilterId] == 0) || (lutValue[uFilterId] < HAL_MDP_QSEED_LUT_INDEX_0))
      {
          continue;
      }
      uLutIndex = 0;

      uQseed3CoefBase  = HWIO_MDP_VP_0_VIG_0_QSEED3_COEF_LUT_COEF_Y_SEP_IDXi_DATA_ADDR(0) + uScalarRegOffset + COEF_SEP_INFO[uFilterId][1];
      uCoefTabSize     = COEF_SEP_INFO[uFilterId][0];
      uRegAddr         = uQseed3CoefBase;

      for (uRegIndex = 0; uRegIndex < uCoefTabSize; uRegIndex++, uRegAddr += 4, uLutIndex++)
      {
        out_dword(uRegAddr , wrLut[uFilterId][uLutIndex]);
      }
    } 
  } 

  // Enable SWAP
  if(psScalarConfig->bLutSwapEnable)
  {
    uLutCtrl   = in_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_COEF_LUT_CTRL_ADDR + uScalarRegOffset);
    uLutCtrl   = HWIO_OUT_FLD(uLutCtrl, MDP_VP_0_VIG_0_QSEED3_COEF_LUT_CTRL, SWAP, 1);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_COEF_LUT_CTRL_ADDR + uScalarRegOffset, uLutCtrl); 
  }
}


/****************************************************************************
*
** FUNCTION: HAL_MDP_QSEED_DE_Config()
*/
/*!
* \brief
*     Program  qseed DE registers
*
* \param [in]   uRegOffset              - Register offset
* \param [in]   psScalarConfig          - Scalar configuration
*
* \retval void
*
****************************************************************************/
void HAL_MDP_QSEED_DE_Config(uintPtr                          uRegOffset,
                             HAL_MDP_ScalarConfigType        *psScalarConfig)
{
  uint32        uDeSharpen          = 0;
  uint32        uDeSharpenCtl       = 0;
  uint32        uDeShapeCtl         = 0;
  uint32        uDeThreshold        = 0;
  uint32        uDeAdjustData0      = 0;
  uint32        uDeAdjustData1      = 0;
  uint32        uDeAdjustData2      = 0;

  if (TRUE == psScalarConfig->sDetailEnhancer.bDetailEnhancerEnable)
  {
    uDeSharpen   = HWIO_OUT_FLD(uDeSharpen,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN,
                     DE_SHARPEN_LEVEL1,
                     psScalarConfig->sDetailEnhancer.iDeSharpenLevel1);
    uDeSharpen   = HWIO_OUT_FLD(uDeSharpen,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN,
                     DE_SHARPEN_LEVEL2,
                     psScalarConfig->sDetailEnhancer.iDeSharpenLevel2);

    uDeSharpenCtl = HWIO_OUT_FLD(uDeSharpenCtl,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN_CTL,
                     DE_LIMIT,
                     psScalarConfig->sDetailEnhancer.uDeLimit);
    uDeSharpenCtl = HWIO_OUT_FLD(uDeSharpenCtl,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN_CTL,
                     DE_PREC,
                     psScalarConfig->sDetailEnhancer.uDePrecisionShift);
    uDeSharpenCtl = HWIO_OUT_FLD(uDeSharpenCtl,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN_CTL,
                     DE_CLIP,
                     psScalarConfig->sDetailEnhancer.uDeClipShift);

    uDeShapeCtl   = HWIO_OUT_FLD(uDeShapeCtl,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHAPE_CTL,
                     THR_QUIET,
                     psScalarConfig->sDetailEnhancer.uDeThresholdQuiet);
    uDeShapeCtl   = HWIO_OUT_FLD(uDeShapeCtl,
                     MDP_VP_0_VIG_0_QSEED3_DE_SHAPE_CTL,
                     THR_DIEOUT,
                     psScalarConfig->sDetailEnhancer.uDeThresholdDieout);

    uDeThreshold   = HWIO_OUT_FLD(uDeThreshold,
                     MDP_VP_0_VIG_0_QSEED3_DE_THRESHOLD,
                     THR_LOW,
                     psScalarConfig->sDetailEnhancer.uDeThresholdLow);
    uDeThreshold   = HWIO_OUT_FLD(uDeThreshold,
                     MDP_VP_0_VIG_0_QSEED3_DE_THRESHOLD,
                     THR_HIGH,
                     psScalarConfig->sDetailEnhancer.uDeThresholdHigh);

    uDeAdjustData0   = HWIO_OUT_FLD(uDeAdjustData0,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_0,
                     ADJUST_A0,
                     psScalarConfig->sDetailEnhancer.iDeAdjustA[0]);
    uDeAdjustData0   = HWIO_OUT_FLD(uDeAdjustData0,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_0,
                     ADJUST_A1,
                     psScalarConfig->sDetailEnhancer.iDeAdjustA[1]);
    uDeAdjustData0   = HWIO_OUT_FLD(uDeAdjustData0,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_0,
                     ADJUST_A2,
                     psScalarConfig->sDetailEnhancer.iDeAdjustA[2]);

    uDeAdjustData1   = HWIO_OUT_FLD(uDeAdjustData1,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_1,
                     ADJUST_B0,
                     psScalarConfig->sDetailEnhancer.iDeAdjustB[0]);
    uDeAdjustData1   = HWIO_OUT_FLD(uDeAdjustData1,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_1,
                     ADJUST_B1,
                     psScalarConfig->sDetailEnhancer.iDeAdjustB[1]);
    uDeAdjustData1   = HWIO_OUT_FLD(uDeAdjustData1,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_1,
                     ADJUST_B2,
                     psScalarConfig->sDetailEnhancer.iDeAdjustB[2]);

    uDeAdjustData2   = HWIO_OUT_FLD(uDeAdjustData2,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_2,
                     ADJUST_C0,
                     psScalarConfig->sDetailEnhancer.iDeAdjustC[0]);
    uDeAdjustData2   = HWIO_OUT_FLD(uDeAdjustData2,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_2,
                     ADJUST_C1,
                     psScalarConfig->sDetailEnhancer.iDeAdjustC[1]);
    uDeAdjustData2   = HWIO_OUT_FLD(uDeAdjustData2,
                     MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_2,
                     ADJUST_C2,
                     psScalarConfig->sDetailEnhancer.iDeAdjustC[2]);

    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN_ADDR       + uRegOffset, uDeSharpen);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_SHARPEN_CTL_ADDR   + uRegOffset, uDeSharpenCtl);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_SHAPE_CTL_ADDR     + uRegOffset, uDeShapeCtl);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_THRESHOLD_ADDR     + uRegOffset, uDeThreshold);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_0_ADDR + uRegOffset, uDeAdjustData0);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_1_ADDR + uRegOffset, uDeAdjustData1);
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DE_ADJUST_DATA_2_ADDR + uRegOffset, uDeAdjustData2);
  }
}


/****************************************************************************
*
** FUNCTION: HAL_MDP_QSEED_Config()
*/
/*!
* \brief
*     Program  qseed registers
*
* \param [in]   uRegOffset              - Register offset
* \param [in]   psScalarConfig          - Scalar configuration
*
* \retval void
*
****************************************************************************/
static void HAL_MDP_QSEED_Config(uintPtr                          uRegOffset,
                                 HAL_MDP_ScalarConfigType        *psScalarConfig)
{
  uint32        uOpMode             = 0;
  uint32        uPreload            = 0;
  uint32        uSrcSizeY           = 0;
  uint32        uSrcSizeUV          = 0;
  uint32        uDstSize            = 0;
    
    /* Always enable scaler even in the unity scaling case*/
    uOpMode = HWIO_OUT_FLD(uOpMode,
                           MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                           EN,
                           psScalarConfig->bScalarEnable);
    if (TRUE == psScalarConfig->bScalarEnable)
    {
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             DIR_EN,
                             psScalarConfig->bDirectionDetectionEnable);
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             DE_EN,
                             psScalarConfig->sDetailEnhancer.bDetailEnhancerEnable);
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             ALPHA_EN,
                             psScalarConfig->bAlpha);
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             COLOR_SPACE,
                             psScalarConfig->bYuvColorSpace);
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             BIT_WIDTH,
                             psScalarConfig->bBitWidth);

      /* Scaling filter of component y/rgb */
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             Y_CFG,
                             psScalarConfig->uC0Filter);
      /* Scaling filter of component uv */
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             UV_CFG,
                             psScalarConfig->uC12Filter);
      
      /* Scaling filter of alpha component */
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_VP_0_VIG_0_QSEED3_OP_MODE,
                             A_CFG,
                             psScalarConfig->uC3Filter);
      
      uPreload = HWIO_OUT_FLD(uPreload,
                              MDP_VP_0_VIG_0_QSEED3_PRELOAD,
                              Y_PRELOAD_H,
                              psScalarConfig->iC03HorizontalPreload);
      uPreload = HWIO_OUT_FLD(uPreload,
                              MDP_VP_0_VIG_0_QSEED3_PRELOAD,
                              Y_PRELOAD_V,
                              psScalarConfig->iC03VerticalPreload);
      uPreload = HWIO_OUT_FLD(uPreload,
                              MDP_VP_0_VIG_0_QSEED3_PRELOAD,
                              UV_PRELOAD_H,
                              psScalarConfig->iC12HorizontalPreload);
      uPreload = HWIO_OUT_FLD(uPreload,
                              MDP_VP_0_VIG_0_QSEED3_PRELOAD,
                              UV_PRELOAD_V,
                              psScalarConfig->iC12VerticalPreload);

      uSrcSizeY = HWIO_OUT_FLD(uSrcSizeY,
                               MDP_VP_0_VIG_0_QSEED3_SRC_SIZE_Y_RGB_A,
                               Y_RGB_A_SRC_W,
                               psScalarConfig->uC03SrcWidth);
      uSrcSizeY = HWIO_OUT_FLD(uSrcSizeY,
                               MDP_VP_0_VIG_0_QSEED3_SRC_SIZE_Y_RGB_A,
                               Y_RGB_A_SRC_H,
                               psScalarConfig->uC03SrcHeight);
      uSrcSizeUV = HWIO_OUT_FLD(uSrcSizeUV,
                               MDP_VP_0_VIG_0_QSEED3_SRC_SIZE_UV,
                               UV_SRC_W,
                               psScalarConfig->uC12SrcWidth);
      uSrcSizeUV = HWIO_OUT_FLD(uSrcSizeUV,
                                MDP_VP_0_VIG_0_QSEED3_SRC_SIZE_UV,
                                UV_SRC_H,
                                psScalarConfig->uC12SrcHeight);

      uDstSize = HWIO_OUT_FLD(uDstSize,
                              MDP_VP_0_VIG_0_QSEED3_DST_SIZE,
                              DST_W,
                              psScalarConfig->uDstWidth);
      uDstSize = HWIO_OUT_FLD(uDstSize,
                              MDP_VP_0_VIG_0_QSEED3_DST_SIZE,
                              DST_H,
                              psScalarConfig->uDstHeight);
      
      HAL_MDP_QSEED_LUTConfig(uRegOffset, psScalarConfig);

      if(TRUE == psScalarConfig->sDetailEnhancer.bDetailEnhancerEnable)
      {
        HAL_MDP_QSEED_DE_Config(uRegOffset,psScalarConfig);
      }

      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_INIT_Y_H_ADDR   + uRegOffset, psScalarConfig->uC03HorizontalInitPhase);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_INIT_Y_V_ADDR   + uRegOffset, psScalarConfig->uC03VerticalInitPhase);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_INIT_UV_H_ADDR  + uRegOffset, psScalarConfig->uC12HorizontalInitPhase);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_INIT_UV_V_ADDR  + uRegOffset, psScalarConfig->uC12VerticalInitPhase);
      
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_STEP_Y_H_ADDR   + uRegOffset,psScalarConfig->uC03HorizontalPhaseStep);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_STEP_Y_V_ADDR   + uRegOffset,psScalarConfig->uC03VerticalPhaseStep);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_STEP_UV_H_ADDR  + uRegOffset,psScalarConfig->uC12HorizontalPhaseStep);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PHASE_STEP_UV_V_ADDR  + uRegOffset,psScalarConfig->uC12VerticalPhaseStep);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_PRELOAD_ADDR          + uRegOffset,uPreload);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_SRC_SIZE_Y_RGB_A_ADDR + uRegOffset,uSrcSizeY);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_SRC_SIZE_UV_ADDR      + uRegOffset,uSrcSizeUV);
      out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_DST_SIZE_ADDR         + uRegOffset,uDstSize);
    }
    out_dword(HWIO_MDP_VP_0_VIG_0_QSEED3_OP_MODE_ADDR          + uRegOffset, uOpMode);

}



/****************************************************************************
*
** FUNCTION: HAL_MDP_SSPP_ScalerLUTConfig()
*/
/*!
* \brief
*     Configures the SSPP scaler LUT
*
* \param [in] eSourcePipe           - Source Pipe ID
* \param [in] psScalarConfig        - QSEED LUT configuration
*
* \retval NONE
*
****************************************************************************/
void HAL_MDP_SSPP_ScalerLUTConfig(HAL_MDP_SourcePipeId      eSourcePipe, 
                                  HAL_MDP_ScalarConfigType *psScalarConfig)
{
  uintPtr uLayerRegOffset = HAL_MDP_Get_Layer_BaseOffset(eSourcePipe);

  HAL_MDP_QSEED_LUTConfig(uLayerRegOffset,psScalarConfig);
}


/****************************************************************************
*
** FUNCTION: HAL_MDP_SSPP_ScalerDEConfig()
*/
/*!
* \brief
*     Program  scaler DE registers
*
* \param [in]   eSourcePipe             - Source pipe id
* \param [in]   eLayerType              - Layer Type, Only RGB, VG and DMA are supported
* \param [in]   psScalarConfig          - Scalar configuration
*
* \retval void
*
****************************************************************************/
void HAL_MDP_SSPP_ScalerDEConfig(HAL_MDP_SourcePipeId             eSourcePipe,
                                 HAL_MDP_LayerType                eLayerType,
                                 HAL_MDP_ScalarConfigType        *psScalarConfig)
{
  uintPtr       uLayerRegOffset     = 0;

  if(HAL_MDP_LAYER_TYPE_VIG == eLayerType)
  {
    uLayerRegOffset   = HAL_MDP_Get_Layer_BaseOffset(eSourcePipe);
    HAL_MDP_QSEED_DE_Config(uLayerRegOffset,psScalarConfig);
  }
}

/****************************************************************************
*
** FUNCTION: HAL_MDP_SSPP_ScalerConfig()
*/
/*!
* \brief
*     Program  scaler registers
*
* \param [in]   eSourcePipe             - Source pipe id
* \param [in]   eLayerType              - Layer Type, Only RGB, VG and DMA are supported
* \param [in]   psScalarConfig          - Scalar configuration
*
* \retval void
*
****************************************************************************/
void HAL_MDP_SSPP_ScalerConfig(HAL_MDP_SourcePipeId             eSourcePipe,
                               HAL_MDP_LayerType                eLayerType,
                               HAL_MDP_ScalarConfigType        *psScalarConfig)
{
  uintPtr       uLayerRegOffset     = 0;

  if(HAL_MDP_LAYER_TYPE_VIG == eLayerType)
  {
    uLayerRegOffset   = HAL_MDP_Get_Layer_BaseOffset(eSourcePipe);
    HAL_MDP_QSEED_Config(uLayerRegOffset,psScalarConfig);
  }
}

/****************************************************************************
*
** FUNCTION: HAL_MDP_SSPP_ScalerLUTConfig()
*/
/*!
* \brief
*     Configures the DSPP scaler LUT
*
* \param [in] eDestPipe             - Destination Pipe ID
* \param [in] psScalarConfig        - QSEED LUT configuration
*
* \retval NONE
*
****************************************************************************/
void HAL_MDP_DSPP_ScalerLUTConfig(HAL_MDP_DestinationPipeId   eDestPipe, 
                                  HAL_MDP_ScalarConfigType   *psScalarConfig)
{
  uintPtr uRegOffset = HAL_MDP_Get_DestScaler_BaseOffset(eDestPipe);

  HAL_MDP_QSEED_LUTConfig(uRegOffset,psScalarConfig);
}

/****************************************************************************
*
** FUNCTION: HAL_MDP_DSPP_ScalerDEConfig()
*/
/*!
* \brief
*     Program  destination scaler DE registers
*     populated from HAL_MDP_UTILITY_CalcDisplayConfig()
*
* \param [in]   eDestPipe               - Destination pipe id
* \param [in]   psScalarConfig          - Values populated from 
*                                         HAL_MDP_UTILITY_CalcDisplayConfig()
*
* \retval void
*
****************************************************************************/
void HAL_MDP_DSPP_ScalerDEConfig(HAL_MDP_DestinationPipeId        eDestPipe,
                                 HAL_MDP_ScalarConfigType        *psScalarConfig)
{
  uintPtr uDestScalarRegOffset = HAL_MDP_Get_DestScaler_BaseOffset(eDestPipe);

  HAL_MDP_QSEED_DE_Config(uDestScalarRegOffset,psScalarConfig);
}

/****************************************************************************
*
** FUNCTION: HAL_MDP_DSPP_ScalerConfig()
*/
/*!
* \brief
*     Program  scaler registers
*
* \param [in]   eDestPipe               - Destination pipe id
* \param [in]   psScalarConfig          - Scalar configuration
*
* \retval void
*
****************************************************************************/
void HAL_MDP_DSPP_ScalerConfig(HAL_MDP_DestinationPipeId        eDestPipe,
                               HAL_MDP_ScalarConfigType        *psScalarConfig)
{
  uintPtr uRegOffset      = HAL_MDP_Get_DestScaler_BaseOffset(eDestPipe);
  static uint32  uOpMode  = 0;

  if( (HAL_MDP_DESTINATION_PIPE_0 == eDestPipe) || (HAL_MDP_DESTINATION_PIPE_1 == eDestPipe))
  {
    HAL_MDP_QSEED_Config(uRegOffset,psScalarConfig);

    //uOpMode  = in_dword(HWIO_MDP_DEST_SCALER_0_OP_MODE_ADDR);
    if(HAL_MDP_DESTINATION_PIPE_0 == eDestPipe)
    {
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_DEST_SCALER_0_OP_MODE,
                             SCALER_0_EN,
                             psScalarConfig->bScalarEnable);
    }
    else
    {
      uOpMode = HWIO_OUT_FLD(uOpMode,
                             MDP_DEST_SCALER_0_OP_MODE,
                             SCALER_1_EN,
                             psScalarConfig->bScalarEnable);
    }
    uOpMode = HWIO_OUT_FLD(uOpMode,
                           MDP_DEST_SCALER_0_OP_MODE,
                           SCALER_01_DUAL_MODE,
                           psScalarConfig->bDualScalarMode);
    out_dword(HWIO_MDP_DEST_SCALER_0_OP_MODE_ADDR, uOpMode);
  }

}




#ifdef __cplusplus
}
#endif
