/**@file WatchDogLibHWIO.h

  Copyright (c) 2017, Qualcomm Technologies Inc. All rights reserved.<BR>

**/

/*=============================================================================
                              EDIT HISTORY


 when       who     what, where, why
 
 --------   ---     -----------------------------------------------------------
 07/31/16   c_mku   Added Watchdog pet Mechanism
=============================================================================*/
#ifndef __WATCHDOGLIBHWIO_H__
#define __WATCHDOGLIBHWIO_H__


#include <HALhwio.h>
#include <msmhwiobase.h>

#define APCS_WDT_TMR1_APSS_WDT_REG_BASE                                    (A53SS_BASE      + 0x00017000)
#define APCS_WDT_TMR1_APSS_WDT_REG_BASE_SIZE                               0x1000
#define APCS_WDT_TMR1_APSS_WDT_REG_BASE_USED                               0x20

#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_ADDR                                (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000000)
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_RMSK                                       0x1
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_IN          \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_SECURE_ADDR, HWIO_APCS_WDT_TMR1_WDOG_SECURE_RMSK)
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_INM(m)      \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_SECURE_ADDR, m)
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_SECURE_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_APCS_WDT_TMR1_WDOG_SECURE_ADDR,m,v,HWIO_APCS_WDT_TMR1_WDOG_SECURE_IN)
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_WDT_BMSK                                   0x1
#define HWIO_APCS_WDT_TMR1_WDOG_SECURE_WDT_SHFT                                   0x0

#define HWIO_APCS_WDT_TMR1_WDOG_RESET_ADDR                                 (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000004)
#define HWIO_APCS_WDT_TMR1_WDOG_RESET_RMSK                                        0x1
#define HWIO_APCS_WDT_TMR1_WDOG_RESET_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_RESET_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_RESET_RESET_BMSK                                  0x1
#define HWIO_APCS_WDT_TMR1_WDOG_RESET_RESET_SHFT                                  0x0

#define HWIO_APCS_WDT_TMR1_WDOG_CTL_ADDR                                   (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000008)
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_RMSK                                          0x3
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_CTL_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_UNMASKED_INT_ENABLE_BMSK                      0x2
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_UNMASKED_INT_ENABLE_SHFT                      0x1
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_UNMASKED_INT_ENABLE_DISABLE_FVAL              0x0
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_UNMASKED_INT_ENABLE_ENABLE_FVAL               0x1
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_ENABLE_BMSK                                   0x1
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_ENABLE_SHFT                                   0x0
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_ENABLE_DISABLE_FVAL                           0x0
#define HWIO_APCS_WDT_TMR1_WDOG_CTL_ENABLE_ENABLE_FVAL                            0x1

#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_ADDR                                (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x0000000c)
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_RMSK                                0x801fffff
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_IN          \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_STATUS_ADDR, HWIO_APCS_WDT_TMR1_WDOG_STATUS_RMSK)
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_INM(m)      \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_STATUS_ADDR, m)
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_FROZEN_BMSK                         0x80000000
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_FROZEN_SHFT                               0x1f
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_COUNT_BMSK                            0x1ffffe
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_COUNT_SHFT                                 0x1
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_EXPIRED_STATUS_BMSK                        0x1
#define HWIO_APCS_WDT_TMR1_WDOG_STATUS_EXPIRED_STATUS_SHFT                        0x0

#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_ADDR                             (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000010)
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_RMSK                                0xfffff
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_IN          \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_ADDR, HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_RMSK)
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_INM(m)      \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_ADDR, m)
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_OUTM(m,v) \
        out_dword_masked_ns(HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_ADDR,m,v,HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_IN)
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_DATA_BMSK                           0xfffff
#define HWIO_APCS_WDT_TMR1_WDOG_BARK_TIME_DATA_SHFT                               0x0

#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_ADDR                             (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000014)
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_RMSK                                0xfffff
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_IN          \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_ADDR, HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_RMSK)
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_INM(m)      \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_ADDR, m)
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_OUTM(m,v) \
        out_dword_masked_ns(HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_ADDR,m,v,HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_IN)
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_DATA_BMSK                           0xfffff
#define HWIO_APCS_WDT_TMR1_WDOG_BITE_TIME_DATA_SHFT                               0x0

#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_ADDR                      (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000018)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_RMSK                             0x1
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_IN          \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_ADDR, HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_RMSK)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_INM(m)      \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_ADDR, m)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_SYNC_STATUS_BMSK                 0x1
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_STATUS_SYNC_STATUS_SHFT                 0x0

#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_ADDR                             (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x0000001c)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_RMSK                                    0x1
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_LOAD_BMSK                               0x1
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_LOAD_SHFT                               0x0

#define HWIO_APCS_WDT_TMR1_WDOG_TEST_ADDR                                  (APCS_WDT_TMR1_APSS_WDT_REG_BASE      + 0x00000020)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_RMSK                                     0xfffff
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_IN          \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_TEST_ADDR, HWIO_APCS_WDT_TMR1_WDOG_TEST_RMSK)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_INM(m)      \
        in_dword_masked(HWIO_APCS_WDT_TMR1_WDOG_TEST_ADDR, m)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_OUT(v)      \
        out_dword(HWIO_APCS_WDT_TMR1_WDOG_TEST_ADDR,v)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_APCS_WDT_TMR1_WDOG_TEST_ADDR,m,v,HWIO_APCS_WDT_TMR1_WDOG_TEST_IN)
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_VALUE_BMSK                          0xfffff
#define HWIO_APCS_WDT_TMR1_WDOG_TEST_LOAD_VALUE_SHFT                              0x0

#endif /* __WATCHDOGLIBHWIO_H__ */