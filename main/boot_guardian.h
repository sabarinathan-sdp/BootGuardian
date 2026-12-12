/* Boot Guardian: behavioural trust checks run at the start of app_main(). */
#pragma once
#include <stdint.h>
#include "bg_score.h"

/* app_main() entry -> checkpoint time. 0 = not calibrated, check is skipped.
 * Read the value from the serial log over ~20 clean boots, then set both. */
#define BG_BASELINE_US   0
#define BG_MARGIN_US     0

/* A boot that stays up this long is not part of a reset storm. */
#define BG_STABLE_UPTIME_MS  10000

/* Call once, after nvs_flash_init(). t0_us is esp_timer time at app_main entry. */
bg_result_t boot_guardian_run(int64_t t0_us);
void boot_guardian_apply(const bg_result_t *r);
