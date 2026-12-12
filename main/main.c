/*
 * BootGuardian application entry. Secure Boot (when enabled) has already
 * verified this image before app_main() runs.
 */
#include <stdio.h>
#include "board.h"
#include "boot_guardian.h"
#include "oled.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_partition.h"
#include "esp_secure_boot.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"

static const char *TAG = "SECURE_BOOT";

static void leds_init(void)
{
    const gpio_config_t io = {
        .pin_bit_mask = (1ULL << PIN_GREEN_LED) | (1ULL << PIN_RED_LED),
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&io));
}

/* Informational only: identifies the running image, nothing is compared. */
static void show_image_hash(void)
{
    uint8_t h[32];
    char line[22];
    const esp_partition_t *app = esp_ota_get_running_partition();
    if (app && esp_partition_get_sha256(app, h) == ESP_OK) {
        snprintf(line, sizeof(line), "FW %02X%02X%02X%02X", h[0], h[1], h[2], h[3]);
    } else {
        snprintf(line, sizeof(line), "FW HASH ERROR");
    }
    ESP_LOGI(TAG, "%s", line);
    oled_print(1, line);
}

static void show_result(const bg_result_t *r, bool secure_boot)
{
    char line[22];
    oled_clear();
    oled_print(0, secure_boot ? "SECURE BOOT: ON" : "SECURE BOOT: OFF");
    show_image_hash();
    snprintf(line, sizeof(line), "RESET:%s TIME:%s",
             r->reset_flag ? "FAIL" : "OK", r->timing_flag ? "FAIL" : "OK");
    oled_print(3, line);
    snprintf(line, sizeof(line), "CFG:%s POLICY:%s",
             r->config_flag ? "FAIL" : "OK", r->policy_flag ? "FAIL" : "OK");
    oled_print(4, line);
    snprintf(line, sizeof(line), "SCORE:%d %s", r->score, bg_state_name(r->state));
    oled_print(6, line);
}

void app_main(void)
{
    int64_t t0 = esp_timer_get_time();

    /* Never auto-erase NVS: it holds the signed policy. On failure the
     * guardian cannot read it and halts (fail closed). */
    esp_err_t err = nvs_flash_init();
    if (err != ESP_OK) ESP_LOGE(TAG, "NVS init failed: %s", esp_err_to_name(err));

    leds_init();
    bg_result_t r = boot_guardian_run(t0);
    boot_guardian_apply(&r);

    bool secure_boot = esp_secure_boot_enabled();
    if (!secure_boot) ESP_LOGW(TAG, "Secure Boot OFF: image NOT verified (development mode)");

    oled_init();
    oled_clear();
    show_result(&r, secure_boot);

    if (r.state == BG_STATE_ASHUDDHA) {
        oled_print(7, "HALTED");
        ESP_LOGE(TAG, "ASHUDDHA: halting, application not launched");
        while (1) vTaskDelay(pdMS_TO_TICKS(1000));
    }

    /* Demo application. Privileged work belongs only in the SHUDDHA branch. */
    for (unsigned cycle = 1; ; cycle++) {
        if (r.state == BG_STATE_SHUDDHA) {
            oled_print(7, "FULL ACCESS");
            ESP_LOGI(TAG, "cycle %u: sensor task running", cycle);
        } else {
            oled_print(7, "RESTRICTED");
            ESP_LOGW(TAG, "cycle %u: restricted, sensor task blocked", cycle);
        }
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
