/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/bimc/mc230/header/bimc_data.h#2 $
$DateTime: 2021/05/06 03:48:51 $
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
extern uint16 lpddr_timing_table_lpddr4[][3];
// as trfc_pb_change  table is added extern uint16 lpddr_timing_table_lpddr4[][2];
extern uint16 lpddr_size_table_lpddr4[][2][2];
extern uint8 lpddr_byte_mode_timing_table[][2];
extern uint32 interface_width_lpddr4[];
#endif //defined(LPDDR3)
#endif
