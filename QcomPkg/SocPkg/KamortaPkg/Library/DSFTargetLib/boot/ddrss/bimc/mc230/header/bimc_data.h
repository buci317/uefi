/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/bimc/mc230/header/bimc_data.h#1 $
$DateTime: 2019/05/02 05:29:44 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#ifndef __BIMC_DATA_H__
#define __BIMC_DATA_H__


// lpddrx_geometry_table[][2]:
//  Rows:       DRAM device density
//  Columns:    [Number of rows, Number of columns] for the DRAM density.
#if defined(DSF_LPDDR3)
extern uint8 lpddr_geometry_table_lpddr3[][2][2];
extern uint16 lpddr_timing_table_lpddr3[][2];
extern uint16 lpddr_size_table_lpddr3[][2];
extern uint32 interface_width_lpddr3[];
#else
extern uint8 lpddr_geometry_table_lpddr4[][2][2];
extern uint16 lpddr_timing_table_lpddr4[][2];
extern uint16 lpddr_size_table_lpddr4[][2][2];
extern uint8 lpddr_byte_mode_timing_table[][2];
extern uint32 interface_width_lpddr4[];
#endif //defined(LPDDR3)
#endif
