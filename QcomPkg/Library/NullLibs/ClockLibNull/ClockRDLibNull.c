/** @file ClockLibNull.c
  
  Stub functions for ClockLib

  Copyright (c) 2014, Qualcomm Technologies, Inc. All rights reserved.
**/

/*=============================================================================
                              EDIT HISTORY


 when       who     what, where, why
 --------   ---     -----------------------------------------------------------
 05/06/15   plc     Add new clock stubs
 05/30/14   kedara  Initial revision

=============================================================================*/


/*==========================================================================

                               INCLUDE FILES

===========================================================================*/
#include "ClockBoot.h"
#include "DALSys.h"
#include "DDIChipInfo.h"
#ifdef CLOCK_ULOG_STUB
  #include "ClockULogStub.h"
#else
  #include "ULogFront.h"
#endif
//#include "ClockDefs.h"
#include "Include/api/systemdrivers/ClockDefs.h"
#include "HALclk.h"
#include "HALclkInternal.h"

#ifdef CLOCK_NPA_STUB
#include "ClockNPAStub.h"
#else
  #include "npa.h"
  #include "npa_resource.h"
#endif


/*==========================================================================

                                  DEFINES

===========================================================================*/
#define CLOCK_BSP_ENUM_32BITS(name) CLOCK_##name##_32BITS = 0x7FFFFFFF

/*
typedef enum
{
  CLOCK_VREG_LEVEL_OFF          = HAL_CLK_VREG_LEVEL_OFF,
  CLOCK_VREG_LEVEL_RETENTION    = HAL_CLK_VREG_LEVEL_RETENTION,
  CLOCK_VREG_LEVEL_LOW_MINUS    = HAL_CLK_VREG_LEVEL_LOW_MINUS,
  CLOCK_VREG_LEVEL_LOW          = HAL_CLK_VREG_LEVEL_LOW,
  CLOCK_VREG_LEVEL_NOMINAL      = HAL_CLK_VREG_LEVEL_NOMINAL,
  CLOCK_VREG_LEVEL_NOMINAL_PLUS = HAL_CLK_VREG_LEVEL_NOMINAL_PLUS,
  CLOCK_VREG_LEVEL_HIGH         = HAL_CLK_VREG_LEVEL_HIGH,
  CLOCK_VREG_LEVEL_HIGH_PLUS    = HAL_CLK_VREG_LEVEL_HIGH_PLUS,
  CLOCK_VREG_NUM_LEVELS         = HAL_CLK_VREG_NUM_LEVELS,
  CLOCK_BSP_ENUM_32BITS(VREG_LEVEL)
} ClockVRegLevelType;
*/

/*
 * Clock domain handle type
 * NOTE: this can also be typedef uint32 * HAL_clk_ClockDomainHandleType
 */
typedef void *HAL_clk_ClockDomainHandleType;

/*
 * Power domain handle type
 * NOTE: this can also be typedef uint32 * HAL_clk_PowerDomainHandleType
 */
typedef void *HAL_clk_PowerDomainHandleType;

/*
 * Clock handle type
 * NOTE: this can also be typedef uint32 * HAL_clk_ClockHandleType
 */
typedef void *HAL_clk_ClockHandleType;

typedef enum{
  CLK_TOGGLE_DISABLE    = 0,
  CLK_TOGGLE_ENABLE     = 1,
  NUM_CLK_TOGGLE_TYPES
} Clock_CBCRtoggleType;



typedef struct ClockConfigPLL
{
  size_t nPLLModeAddr;
  size_t nVoteAddr;
  size_t nVoteMask;
  uint8  nPreDiv;
  uint8  nPostDiv;
  uint16 nL;
  uint8  nM;
  uint8  nN;
  uint16 nAlpha;
  uint64 nConfigCtl;
  uint64 nTestCtl;
} ClockConfigPLLType;

typedef enum {
  MUX_GCC,
  MUX_MMSS,
  NUM_MUX_TYPES
} ClockSourceMuxType;

typedef struct ClockConfigMux
{
  uintnt nCMDRCGRAddr;
  ClockSourceMuxType eMux;
  uint32 nDiv2x;
  uint32 nM;
  uint32 nN;
  uint32 n2D;
} ClockConfigMuxType;

/*
 * ClockPropertyValueType
 *
 * Generic clock property data.  Actual data type will depend on the property
 * and will not even necessarily be a pointer (i.e. could be straight uint32).
 */
typedef const void *ClockPropertyValueType;


/**
 * Clock voltage regular configuration type.
 */
typedef struct ClockVRegConfigType
{
//  uint32                         nClientCount[CLOCK_VREG_NUM_LEVELS]; /**< Number of active clients */
//  ClockVRegLevelType             eMinLevel;                           /**< Minimum vreg level */
//  ClockVRegLevelType             eInitLevel;                          /**< Initial vreg level */
  npa_client_handle              NPAHandle;                           /**< NPA client handle */
} ClockVRegConfigType;


/**
 * Clock voltage request type.
 */
typedef struct ClockVRegRequestType
{
//  ClockVRegLevelType eVRegLevel;
  boolean            bSuppressible;
} ClockVRegRequestType;


/**
 * Clock source type.
 */
typedef struct ClockSourceNodeType ClockSourceNodeType;
struct ClockSourceNodeType
{
//  HAL_clk_SourceType             eSource;                     /**< Source enum value. */
//  const char                    *szName;                      /**< Source name string */
//  ClockSourceConfigType         *pBSPConfig;                  /**< Pointer to BSP data */
//  npa_client_handle              NPAHandle;                   /**< NPA client handle */
//  ClockSourceFreqConfigType     *pActiveFreqConfig;           /**< Pointer to active config */
//  uint32                         nReferenceCount;             /**< Number of active non-CPU domains */
//  uint32                         nReferenceCountSuppressible; /**< Number of active suppressible domains */
//  uint32                         nReferenceCountExternal;     /**< Number of active external enable requests */
//  ClockVRegRequestType           VRegRequest;                 /**< Voltage request */
//  uint32                         nFlags;                      /**< Flags for the source */
//  uint32                         nCalibration;                /**< Source calibration data */
//  ClockSourceNodeType           *pSource;                     /**< Pointer to source's source node */
};


/**
 * Clock domain type.
 */
typedef struct
{
//  ClockMuxConfigType            *pBSPConfig;                  /**< Pointer to BSP data */
//  HAL_clk_ClockDomainHandleType  HALHandle;                   /**< Handle to HAL data */
//  ClockMuxConfigType            *pActiveMuxConfig;            /**< Pointer to active config */
//  uint32                         nReferenceCount;             /**< Number of active clocks */
//  uint32                         nReferenceCountSuppressible; /**< Number of active suppressible domains */
//  ClockVRegRequestType           VRegRequest;                 /**< Voltage request */
//  uint32                         nFlags;                      /**< Flags for the domain */
//  ClockSourceNodeType           *pSource;                     /**< Pointer to source node */
} ClockDomainNodeType;


/**
 * Clock type.
 */
typedef struct
{
  const char                    *szName;              /**< Clock name string */
  HAL_clk_ClockHandleType        HALHandle;           /**< Handle to HAL data */
  uint32                         nReferenceCount;     /**< Number of active client requests */
  uint32                         nFlags;              /**< Flags for the clock */
  ClockDomainNodeType           *pDomain;             /**< Pointer to domain node */
} ClockNodeType;


/**
 * Power domain type.
 */
typedef struct
{
  const char                    *szName;              /**< Power domain name string */
  HAL_clk_PowerDomainHandleType  HALHandle;           /**< Handle to HAL data */
  uint32                         nReferenceCount;     /**< Number of active client requests */
  boolean                        bEnabled;            /**< Enabled flag */
  uint32                         nReferenceCountHW;   /**< Number of active client requests */
  boolean                        bEnabledHW;          /**< Enabled HW Control flag */
  uint32                         nFlags;              /**< Flags for the power domain */
} ClockPowerDomainNodeType;


/**
 * Clock driver context.
 */
typedef struct
{
  DALSYSSyncObj                  LockObj;                               /**< Sync object storage */
  DALSYSSyncHandle               hLock;                                 /**< Handle to our mutex */

  ULogHandle                     hClockLog;                             /**< Handle to our ULOG log */
  uint32                         nGlobalFlags;                          /**< Global flags for the driver */

  ULogHandle                     hClockBISTLog;                         /**< Handle to our BIST ULOG log */
  boolean                        bBISTEnabled;                          /**< Flag used to enable the BIST */
  uint32                         nBISTLogSize;                          /**< Size of the BIST ULOG log */
//  ClockNameListType             *pBISTExceptions;                       /**< Pointer to the BIST Exceptions List */

  ULogHandle                     hClockDebugLog;                        /**< Handle to our Debug ULOG log */

  boolean                        bDCVSEnabled;                          /**< DCVS state */
  boolean                        bCPREnabled;                           /**< CPR state */
  void                          *pImageCtxt;                            /**< Image context */

//  uint8                          anSourceIndex[HAL_CLK_NUM_OF_SOURCES]; /**< Array of source indices */
  uint32                         nNumSources;                           /**< Number of supported sources */
  ClockSourceNodeType           *aSources;                              /**< Array of supported sources */
  uint32                         nNumClockDomains;                      /**< Number of supported clock domains */
  ClockDomainNodeType           *aClockDomains;                         /**< Array of supported clock domains */
  uint32                         nNumClocks;                            /**< Number of supported clocks */
  ClockNodeType                 *aClocks;                               /**< Array of supported clocks */
  uint32                         nNumPowerDomains;                      /**< Number of supported power domains */
  ClockPowerDomainNodeType      *aPowerDomains;                         /**< Array of supported power domains */
  ClockVRegConfigType            VRegConfig;                            /**< Voltage configuration */
  ClockVRegConfigType            VRegConfigSuppressible;                /**< Suppressible voltage configuration */
  boolean                        bSuspendVoltageRequest;                /**< Voltage suspension state */
  boolean                        bQdssEnabled;                          /**< QDSS enabled status */

  LM_CpuUpdateFuncPtr            fpCpuUpdate;                           /**< LM CPU CX Voltage Corner Update callback function */
  LM_GpuUpdateFuncPtr            fpGpuUpdate;                           /**< LM GPU CX Voltage Corner Update callback function */
} ClockDrvCtxt;




/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/ 


/* ============================================================================
**  Function : Clock_Init
** ============================================================================
*/
/*!

    This function turns on the required clocks and configures
    Fabric and Krait speeds depending on the System Fabric and
    CPU boot performance level.

    @param eSysPerfLevel   -  [in] Fabric and DDR performance level to initialize.
    @param eCPUPerfLevel   -  [in] Scropion CPU performance level to initialize.

    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

   @dependencies
    None.

*/

boolean Clock_Init(ClockBootPerfLevelType eSysPerfLevel,
                    ClockBootPerfLevelType eCPUPerfLevel)
{
  return TRUE;
}


/* ========================================================================
**  Function : Clock_PreDDRInit
** ======================================================================*/
/*
    Description: Clock_PreDDRInitEx() was added in 8974 to provide a separate API
    for emergency download (EDL) without including Mxdroop work around. Adding wrapper 
    function to avoid compilation erros in 8x26 and 8x10.

    @param None
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_PreDDRInit( uint32 ddr_type )
{
  return TRUE;
}


/* ========================================================================
**  Function : Clock_I2CInit
** ======================================================================*/
/*
    Description: Configure all clocks needed for EEPROM to be used Pre DDR.

    @param None
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_I2CInit( void )
{
  return TRUE;
}

/* ============================================================================
**  Function : Clock_InitForDownloadMode
** ============================================================================
*/
/*!
    Configure clocks for download.  Enable every RAM we want to dump.

    @param None.
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
void Clock_InitForDownloadMode(void)
{
}


/* ============================================================================
**  Function : Clock_ExitBoot
** ============================================================================
*/
/*!

    This function turns off clocks that were used during boot, but are not
    needed after boot.  This should be called at the end of boot.

    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

   @dependencies
    None.

*/
boolean Clock_ExitBoot(void)
{
  return TRUE;
}


/* ============================================================================
**  Function : Clock_DebugInit
** ============================================================================
*/
/*!

    This function is called very early in boot.  It is used for work-arounds that
    need to be done before JTAG attaches at the SBL "hold focus button" spin loop.

    @return
    TRUE -- Clean up was successful.
    FALSE -- Clean up failed.

   @dependencies
    You cannot use busywait in this function.

*/
boolean Clock_DebugInit(void)
{
  return TRUE;
}

/* ============================================================================
**  Function : Clock_SetSysPerfLevel
** ============================================================================
*/
/**
  Configure System and Application Fabric to a perf level.

  @param eSysPerfLevel [in]  -  System NOC and DDR performance level to configure.

  @return
  TRUE -- Fabric was configured to perf level successful.
  FALSE -- Configuration failed.

  @dependencies
  None.

  @sa
  Clock_Init.
*/

boolean Clock_SetSysPerfLevel
(
  ClockBootPerfLevelType eSysPerfLevel
)
{
  return TRUE;
}

/* ============================================================================
**  Function : Clock_SetL2PerfLevel
** ============================================================================
*/
/*!
    Configure L2 cache to a specific perf level.

    @param eL2PerfLevel   -  [IN] CPU performance level

    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_SetL2PerfLevel(ClockBootPerfLevelType eL2PerfLevel)
{
  return TRUE;
}


/* ============================================================================
**  Function : Clock_SetCPUPerfLevel
** ============================================================================
*/
/**
  Configure Krait CPU to a specific perf level.

  @param eCPUPerfLevel [in] - CPU performance level.

  @return
  TRUE -- CPU was configured to perf level successful.
  FALSE -- Configuration failed.

  @dependencies
  None.

  @sa
  Clock_Init.
*/

boolean Clock_SetCPUPerfLevel(ClockBootPerfLevelType eCPUPerfLevel)
{
  return TRUE;
}


/* ============================================================================
**  Function : Clock_DDRSpeed
** ============================================================================
*/
/*!
    Return the DDR clock rate in kilohertz.  This clock rate is the bus speed.
    It is not the controller clock (2X) clock for targets that use Legacy mode.

    @param None.
    @return
      The speed configured in Clock_PreDDRInit() of the BIMC/DDR clock.

    @dependencies
    None.

    @sa None
*/
uint32 Clock_DDRSpeed()
{
  return 0x0;
}

/* =========================================================================
**  Function : Clock_EnterLowPowerMode
** =========================================================================*/
/*
  See DDIClock.h
*/

DALResult Clock_EnterLowPowerMode
(
  ClockDrvCtxt *pDrvCtxt
)
{
  DALResult           eReturnedResult = DAL_SUCCESS;
  return(eReturnedResult);
}

/* =========================================================================
**  Function : Clock_ExitLowPowerMode
** =========================================================================*/
/*
  See DDIClock.h
*/

DALResult Clock_ExitLowPowerMode
(
  ClockDrvCtxt *pDrvCtxt
)
{
  DALResult           eReturnedResult = DAL_SUCCESS;
  return(eReturnedResult);
}

/*=========================================================================
**  Function : Clock_NormalizeChipInfo
** =========================================================================*/
/*
  See ClockDriver.h
*/

void Clock_NormalizeChipInfo
(
  HAL_clk_ContextType *HALClkCtxt
)
{
}

/* =========================================================================
**  Function : Clock_InitImage
** =========================================================================*/
/*
  See DalClock.h
*/

DALResult Clock_InitImage
(
  ClockDrvCtxt *pDrvCtxt
)
{
  return DAL_SUCCESS;
}

/* =========================================================================
**  Function : Clock_InitVoltage
** =========================================================================*/
/*
  See ClockDriver.h
*/

DALResult Clock_InitVoltage
(
  ClockDrvCtxt *pDrvCtxt
)
{
  return DAL_SUCCESS;
} /* END Clock_InitVoltage */

/* =========================================================================
**  Function : Clock_VoltageRequest
** =========================================================================*/
/*
  See ClockDriver.h
*/

DALResult Clock_VoltageRequest
(
  ClockDrvCtxt          *pDrvCtxt,
  ClockVRegRequestType  *pCurrentRequest,
  ClockVRegRequestType  *pNewRequest
)
{
  return DAL_SUCCESS;
} /* END Clock_VoltageRequest */

/* ============================================================================
**  Function : Clock_InitRPM()
** ============================================================================
*/
/**
  Perform any initialization needed just before RPM starts.  SMEM is available
  at this time.

  @param 
  @return
  TRUE -- Initialization succeeded.
  FALSE -- Initialization failed.

  @dependencies
  None.

  @sa
  Clock_Init.
  boot_smem_init
*/
boolean Clock_InitRPM( void )
{
  return TRUE;
}

/* ============================================================================
**  Function : Clock_GetClockFrequency
** ============================================================================
*/
/*!
    Get the requested clock frequency in hertz.

    @param
      eBootLogClock [in]  - targeted clock
      pnFrequencyHz [out] - frequency of clock in hertz

    @return
      True iff the requested clock frequency is placed in pnFrequencyHz.

    @dependencies
    None.

    @sa None
*/

boolean Clock_GetClockFrequency(ClockBootLogQueryType eBootLogClock,
                                uint32 *pnFrequencyHz)
{
  boolean ret = TRUE;
  return ret;
}


/* ============================================================================
**  Function : Clock_InitVSense
** ============================================================================
*/
/*!
    This function enables the Voltage Sensor clocks, and configure them run
    at max frequency level at NOMINAL voltage.

    @return
      TRUE -- Initialization was successful.
      FALSE -- Initialization failed.

   @dependencies
     None.

*/
boolean Clock_InitVSense( void )
{
  return TRUE;
}

/* ============================================================================
**  Function : Clock_ShutdownVSense
** ============================================================================
*/
/*!
    This function disables the voltage sensor clocks.

    @return
      TRUE -- Initialization was successful.
      FALSE -- Initialization failed.

   @dependencies
      None.

*/
boolean Clock_ShutdownVSense( void )
{
  return TRUE;
}

/* =========================================================================
**  Function : Clock_EnableAVS
** =========================================================================*/
/*
  See DDIClock.h
*/

DALResult Clock_EnableAVS
(
  ClockDrvCtxt *pDrvCtxt
)
{
  return DAL_SUCCESS;
}

/* ========================================================================
**  Function : Clock_UFSInit
** ======================================================================*/
/*!
    Get the requested clock frequency in hertz.

    @param
      ePerfLevel [in]  - Performance level

    @return
      True - Success init UFS clocks

    @dependencies
    None.

    @sa None
*/

boolean Clock_UFSInit( ClockBootPerfLevelType ePerfLevel )
{
  return TRUE;
}

boolean Clock_ToggleClock(uintnt CBCR_addr, Clock_CBCRtoggleType toggle_clk)
{
  return TRUE;
}

boolean Clock_EnablePLL(const ClockConfigPLLType *pConfig)
{
  return TRUE;
}

boolean Clock_DisablePLL(const ClockConfigPLLType *pConfig)
{
  return TRUE;
}

boolean Clock_ConfigMux (const ClockConfigMuxType *pConfig)
{
  return TRUE;
}

boolean Clock_ConfigureDDR( void )
{
  return TRUE;
}

void Clock_BIMCQuery(ClockQueryType nQuery, void* pResource)
{  
}

boolean Clock_SetDDRMinMax( uint8 nDDRMin, uint8 nDDRMax )
{
  return TRUE;
}

void HAL_clk_SetExternalSourceDiv
(
  const char   *szClock,
  uint32        nExtDivider
)
{
  return;
}/* END HAL_clk_SetExternalSourceDiv */


/* =========================================================================
**  Function : Clock_GetCpuFrequencyHz
** =========================================================================*/
DALResult Clock_GetCpuFrequencyHz
(
  ClockDrvCtxt *pDrvCtxt,
  uint32 *pnFrequencyHz
)
{
	return DAL_SUCCESS;
}

/* FUNCTION: Clock_RD_GetClockID
 *   Input Parameter: char *sClockName -- clock name to return the ID
 *   Return Value : 
 *     Success : A clock ID in the range 0 .. number_of_clocks
 *     Failure : -1
 */
int     Clock_RD_GetClockID( const char *sClockName)
{  
   return -1;
}

/* FUNCTION: Clock_RD_EnableClock
 *   Input Parameter: int nClockID -- Use GetClockID() to return this for the clock in question 
 *   Return Value : TRUE=Success, FALSE=Failure or bad parameter
 * 
 * This assumes a standard CBCR (non-votable) with CLK_EN in bit 0 */
boolean Clock_RD_EnableClock( int nClockID )
{
   return TRUE;
}

/* FUNCTION: Clock_RD_SetClockFreqKHz
 *   Input Parameter: nClockID -- Use GetClockID() to return this for the clock in question 
 *   Input Parameter: nFreqKHz -- The frequency to use.  If this frequency is either
 *     0 or 19200, CXO will be used.  Otherwise, the one frequency in the table is used.
 *   Return Value : TRUE=Success, FALSE=Failed
 *
 * This assumes a standard CBCR (non-votable) with CLK_OFF in bit 31 */
boolean Clock_RD_SetClockFreqKHz( int nClockID, uint32 nFreqKHz )
{
   return TRUE;
}

/* FUNCTION: Clock_RD_SelectExternalSource
 *   Input Parameter: nClockID -- Use GetClockID() to return this for the clock in question 
 *   Input Parameter: nSource, nDivider, nM, nN, nD : This gives the client the ability 
 *    to choose their external source with a divider, similar to the DDIClock function.
 *
 *   Return Value : TRUE=Success, FALSE=Failed
 */
boolean Clock_RD_SelectExternalSource( int nClockID, uint32 nFreqHz, uint32 nSource, uint32  nDivider,
                                       uint32  nM,  uint32  nN,  uint32  n2D)
{
   return TRUE;
}

/* FUNCTION: Clock_RD_GetClockPowerDomainID
 *   Input Parameter: char *sClockName -- clock domain to return the ID
 *   Return Value : 
 *     Success : A clock ID in the range 0x1000 .. 0x1000+number_of_domains
 *     Failure : -1
 *   The Domain IDs are offset by DOMAIN_OFFSET (0x1000) to keep these distinct
 *   from the clock IDs which start at 0.
 */
int     Clock_RD_GetClockPowerDomainID( const char *sClockDomain )
{
  return -1;
}

/* FUNCTION: Clock_RD_EnableClockPowerDomain
 *   Input Parameter: int nClockDomainID -- Use GetClockPowerDomainID() to get a valid ID
 *   Return Value : TRUE=Success, FALSE=Failed
 */
boolean Clock_RD_EnableClockPowerDomain( int nClockDomainID )
{
   return TRUE;
}
