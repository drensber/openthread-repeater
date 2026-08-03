/*
 * Copyright (c) 2026 Dave Rensberger
 *
 * Based on code from zephyr/samples/net/openthread/shell
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/net/openthread.h>
#include <openthread/thread.h>
#include <openthread/thread_ftd.h> /* Required for FTD routing APIs */

/* Fetch the hardware mappings from the devicetree aliases */
static const struct gpio_dt_spec rf_pwr = GPIO_DT_SPEC_GET(DT_ALIAS(rf_pwr), gpios);
static const struct gpio_dt_spec rf_sel = GPIO_DT_SPEC_GET(DT_ALIAS(rf_sel), gpios);


void enable_external_antenna(void)
{
    if (!gpio_is_ready_dt(&rf_pwr) || !gpio_is_ready_dt(&rf_sel)) {
        return;
    }

    /* * Configure pins as outputs and assert them. 
     * Because of our DT flags, ACTIVE here means:
     * GPIO 3  -> driven LOW  (Powers the switch)
     * GPIO 14 -> driven HIGH (Selects U.FL connector)
     */
    gpio_pin_configure_dt(&rf_pwr, GPIO_OUTPUT_ACTIVE);
    gpio_pin_configure_dt(&rf_sel, GPIO_OUTPUT_ACTIVE);
}

#if 0
void disable_external_antenna(void)
{
    /* * De-assert pins before entering deep sleep.
     * INACTIVE here means:
     * GPIO 3 -> driven HIGH (Cuts power to the switch, saving ~100 µA)
     */
    gpio_pin_configure_dt(&rf_pwr, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&rf_sel, GPIO_OUTPUT_INACTIVE);
}
#endif

int main(void)
{

        enable_external_antenna();
	
	/* Get the raw OpenThread instance (context is no longer needed) */
	otInstance *instance = openthread_get_default_instance();

	if (!instance) {
		return 0;
	}

	otLinkModeConfig mode = {0};
	mode.mRxOnWhenIdle = true;
	mode.mDeviceType = true;   /* Full Thread Device (FTD) */
	mode.mNetworkData = true;  /* Require full network data */

	/* Lock the mutex before calling OpenThread APIs (Zephyr 4.2+) */
	openthread_mutex_lock();

	/* Force the hardware into 'rdn' mode and enable routing */
	otThreadSetLinkMode(instance, mode);
	otThreadSetRouterEligible(instance, true);

        /* Rig the thresholds to aggressively force router promotion */
	/* Max out upgrade threshold: promote if active routers < 32 */
	otThreadSetRouterUpgradeThreshold(instance, 32);
	/* Max out downgrade threshold: don't demote unless active routers > 32 */
	otThreadSetRouterDowngradeThreshold(instance, 32);	

	// Set the jitter to 2 seconds for aggressive, fast promotion
	otThreadSetRouterSelectionJitter(instance, 2);

	/* Unlock the mutex */
	openthread_mutex_unlock();

	return 0;
}
