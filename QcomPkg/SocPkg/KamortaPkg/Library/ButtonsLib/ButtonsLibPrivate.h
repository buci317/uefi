#ifndef __BUTTONSLIBPRIVATE_H__
#define __BUTTONSLIBPRIVATE_H__

/** @file
ButtonsLibPrivate.h

  Buttons library internal defines

  Copyright (c) 2012-2018 Qualcomm Technologies, Inc. All rights reserved.
  Qualcomm Technologies Proprietary and Confidential.

**/

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
02/04/16   ma      Port to 8998
===========================================================================*/

#include <Protocol/EFIPlatformInfo.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/EFIPmicGpio.h>
#include <Protocol/EFIPmicPwrOn.h>
#include <Protocol/EFITlmm.h>
#include "odm_features.h"

//GPIO Numbers
#define NOT_SUPPORTED                    0
#define VOLUME_UP_BUTTON_GPIO            5 //PM6125 GPIO_05
#define HOME_BUTTON_GPIO                 NOT_SUPPORTED
#define CAMERA_SNAPSHOT_BUTTON_GPIO      NOT_SUPPORTED

#if defined(ODM_MEIG_ENABLE_GPIO_REPLACE_RESET_AS_VOLUME_DOWN)
   #if defined(ODM_PROJECT_HXB_SLM927_DingYuan) || defined(ODM_PROJECT_HXB_SLM927_JUNMENG) || defined(ODM_PROJECT_HXB_SLM927_JUNMENG_A8003T)
         #define VOLUME_DOWN_BUTTON_GPIO 85 //GPIO_85
   #else
         #define VOLUME_DOWN_BUTTON_GPIO 83 //GPIO_83
   #endif
#endif
#endif /* __BUTTONSLIBPRIVATE_H__ */
