/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright 2026 NXP
 */

#include "fsl_wdog32.h"
#include "time.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* ROM WDOG */
#define SOC_WDOG_BASE_PTR         WDOG1
/* ROM WDOG service delay, 50ms */
#define SOC_WDOG_SVC_TOUT         50000U

/*******************************************************************************
 * Variables
 ******************************************************************************/
static uint32_t mark = 0U;

/*******************************************************************************
 * Code
 ******************************************************************************/

/*--------------------------------------------------------------------------*/
/* Kick the watchdog timer                                                  */
/*--------------------------------------------------------------------------*/
void SOC_WdogRefresh(void)
{
    uint32_t running = WDOG32_GetStatusFlags(SOC_WDOG_BASE_PTR) & kWDOG32_RunningFlag;

    if (running && time_after(mark, SOC_WDOG_SVC_TOUT))
    {
         WDOG32_Refresh(SOC_WDOG_BASE_PTR);
         mark = timer_get_us();
    }
}
