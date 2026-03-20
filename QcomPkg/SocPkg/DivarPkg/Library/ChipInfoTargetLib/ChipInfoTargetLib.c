/*==============================================================================
  @file ChipInfoTargetLib.c

  ChipInfo functions for the XBL Loader ChipInfo Driver.

================================================================================
        Copyright (c) 2017 Qualcomm Technologies, Inc.
               All Rights Reserved.
            QUALCOMM Proprietary/GTDR
================================================================================

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ChipInfoTargetLib/ChipInfoTargetLib.c#3 $
  $DateTime: 2022/08/30 02:23:50 $
  $Author: pwbldsvc $

==============================================================================*/

/*==============================================================================
      Include Files
==============================================================================*/
#include "ChipInfoHWIO.h"
#include "ChipInfoLocal.h"
#include "HALhwio.h"

/*==============================================================================
**  Macros
**============================================================================*/

/**
 * Chipset-specific numbers of cores and clusters.
 * CHIPINFO_PARTIALGOODS_NUM_CLUSTERS is different from ChipInfoDefs.h/CHIPINFO_MAX_CPU_CLUSTERS
 * since the latter is a global maximum across all supported chips,
 * while the former only applies to the current chip.
 */
#define CHIPINFO_PARTIALGOODS_NUM_CLUSTERS                    1

/**
 * The PARTIAL_GOOD fuses contain a bitmask of all the defective bins,
 * with bit0 = Bin A, bit1 = Bin B, etc. If Bins A and B are both defective,
 * the fuses would hold 0b00011. Bins A through E are supported.
 * This macro expects uppercase letters only.
 */
#define CHIPINFO_PARTIALGOODS_BIN(x)                          0x1 << ((char)(x) - 'A')

/*
 * Macro to check if sub-binning is enabled for the specified bin.
 *
 */
#define CHIPINFO_SUB_BINNING_ENABLED(val)                     ((val) & (0x1 << 4))

/**
 * Masks needed for reading from the fuses, since partialgoods information isn't
 * the only thing these fuses contain
 */
//#define HWIO_QFPROM_CORR_PTE_ROW1_MSB_PARTIAL_GOOD_BMSK       0x0F800000
//#define HWIO_QFPROM_CORR_PTE_ROW1_MSB_PARTIAL_GOOD_SHFT       23

/**
 * Statically allocate the CPU clusters array, so we don't need to do dynamic
 * allocation and have a dependency on heap.
 */
#define CHIPINFO_CLUSTER0_GOLD_PLUS_CORES_MASK   0x1
#define CHIPINFO_CLUSTER0_GOLD_PLUS_CORES_SHFT   7
#define CHIPINFO_CLUSTER0_GOLD_CORES_MASK        0x7
#define CHIPINFO_CLUSTER0_GOLD_CORES_SHFT        4
#define CHIPINFO_CLUSTER0_SILVER_CORES_MASK      0xE /* Silver-0 can't be defective. */
#define CHIPINFO_CLUSTER0_SILVER_CORES_SHFT      0
#define _CHIPINFO_MASK_CPU_CORES(c, x)    \
  CHIPINFO_CLUSTER##c##_##x##_CORES_MASK << CHIPINFO_CLUSTER##c##_##x##_CORES_SHFT
#define CHIPINFO_MASK_CLUSTER0(x) _CHIPINFO_MASK_CPU_CORES(0, x)


uint32 aCPUClusters[CHIPINFO_PARTIALGOODS_NUM_CLUSTERS] = { 0 };

/*==============================================================================
**  Functions
**============================================================================*/

/*==============================================================================
  FUNCTION      ChipInfo_ChipsetGetPartialGoods

  DESCRIPTION   Read PTE fuses to determine which parts are defective

==============================================================================*/
void ChipInfo_InitChipset(ChipInfoCtxtType *pChipInfoCtxt)
{
  uint32 DefectiveBins;
  uint32 SubBinValue;

  if (pChipInfoCtxt == NULL)
  {
    return;
  }


  pChipInfoCtxt->nNumClusters = CHIPINFO_PARTIALGOODS_NUM_CLUSTERS;
  pChipInfoCtxt->aCPUClusters = aCPUClusters;

  /* Check which bins have been marked "defective" */
  DefectiveBins = HWIO_INF(QFPROM_RAW_CALIB_ROW14_MSB, PARTIAL_BIN);

  /* Check the sub-bins of bins marked "defective" for more detailed information */
  /*
   * Group A: CPUSS
   *
   * SUB_BINA[0] - Gold+ SS defective
   * SUB_BINA[1] - Gold SS defective
   * SUB_BINA[2] - Any silver (other than silver0 defective)
   *                NOTE: Silver 0 is never defective since
   *                      it's the boot core. It can't be
   *                      defective given that the chip has
   *                      booted up to this point.
   * SUB_BINA[3] - Reserved
   * SUB_BINA[4] - sub-binning for bin A enabled. If sub-binning disabled, mark all
   *                gold cores as defective like with previous targets.
   */
  if (DefectiveBins & CHIPINFO_PARTIALGOODS_BIN('A') &&
      pChipInfoCtxt->nNumClusters > 0)
  {
    pChipInfoCtxt->aCPUClusters[0] = HWIO_INF(QFPROM_RAW_CALIB_ROW15_MSB ,SUBBINA_CORE);
    if(pChipInfoCtxt->aCPUClusters[0] == 0)
    {
      SubBinValue = HWIO_INF(QFPROM_RAW_CALIB_ROW14_MSB , SUBBINA);
      if (!CHIPINFO_SUB_BINNING_ENABLED(SubBinValue))
      {
        pChipInfoCtxt->aCPUClusters[0] = 0xF0;
      }
      else
      {
        if (SubBinValue & 0x1 << 0) pChipInfoCtxt->aCPUClusters[0] |= CHIPINFO_MASK_CLUSTER0(GOLD_PLUS);
        if (SubBinValue & 0x1 << 1) pChipInfoCtxt->aCPUClusters[0] |= CHIPINFO_MASK_CLUSTER0(GOLD);
        if (SubBinValue & 0x1 << 2) pChipInfoCtxt->aCPUClusters[0] |= CHIPINFO_MASK_CLUSTER0(SILVER);
      }
    }
  }


    /*
   * Group B: Multimedia
   *  SUB_BINB[0] - GPU defective
   *  SUB_BINB[1] - Video defective
   *  SUB_BINB[2] - Camera defective
   *  SUB_BINB[3] - Display defective
   *  SUB_BINB[4] - sub-binning for bin B enabled.
     */

  if (DefectiveBins & CHIPINFO_PARTIALGOODS_BIN('B'))
  {
    SubBinValue = HWIO_INF(QFPROM_RAW_CALIB_ROW14_MSB , SUBBINB); 
    if (!CHIPINFO_SUB_BINNING_ENABLED(SubBinValue))
    {
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_GPU] = 1;
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_VIDEO] = 1;
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_CAMERA] = 1;
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_DISPLAY] = 1;
    }
    else
    {
      if (SubBinValue & 0x1 << 0) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_GPU] = 1;
      if (SubBinValue & 0x1 << 1) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_VIDEO] = 1;
      if (SubBinValue & 0x1 << 2) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_CAMERA] = 1;
      if (SubBinValue & 0x1 << 3) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_DISPLAY] = 1;
    }
  }

  /*
   * Group C: Modem
   *
   * SUB_BINC[0] - Modem defective
   * SUB_BINC[1] - WLAN  defective 
   * SUB_BINC[2] - NAV   defective
   * SUB_BINC[3] - Reserved
   * SUB_BINC[4] - sub-binning for bin C enabled.
   * But currently in Divar using SUB_BINC[1] is  reserved. 
   * If SUB_BINC[4] = 0 or SUB_BINC[2]= 1 or SUB_BINC[0] = 1 then SW interprets 
   * MODEM is defective
   */
  if (DefectiveBins & CHIPINFO_PARTIALGOODS_BIN('C'))
  {
    SubBinValue = HWIO_INF(QFPROM_RAW_CALIB_ROW14_MSB , SUBBINC); 
    if (!CHIPINFO_SUB_BINNING_ENABLED(SubBinValue))
    {
      pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_MODEM] = 1;
    }
   else
    {
      if (SubBinValue & 0x1 << 0) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_MODEM] = 1;
      if (SubBinValue & 0x1 << 2) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_NAV]   = 1;
    }
  }


    /*
   * Group D: Others
   * SUB_BIND[0] - NSP defective (NSP == CDSP with an integrated NPU)
   * SUB_BIND[1] - Sensors defective
   * SUB_BIND[2] - Audio defective
   * SUB_BIND[3] - NPU defective
   * SUB_BIND[4] - sub-binning for bin D enabled.
     */

  if (DefectiveBins & CHIPINFO_PARTIALGOODS_BIN('D'))
  {
    SubBinValue = HWIO_INF(QFPROM_RAW_CALIB_ROW14_MSB , SUBBIND); 
    if (!CHIPINFO_SUB_BINNING_ENABLED(SubBinValue))
    {
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_COMP] = 1;
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_SENSORS] = 1;
      pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_AUDIO] = 1;
    pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_NPU] = 1;
  }
    else
    {
      if (SubBinValue & 0x1 << 0) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_COMP] = 1;
      if (SubBinValue & 0x1 << 1) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_SENSORS] = 1;
      if (SubBinValue & 0x1 << 2) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_AUDIO] = 1;
      if (SubBinValue & 0x1 << 3) pChipInfoCtxt->aDefectiveParts[CHIPINFO_PART_NPU] = 1;
    }
  }
}
