#include <stdlib.h>
#include <string.h>
#include "boot_guardian.h"
#include "board.h"
#include "cJSON.h"
#include "driver/gpio.h"
#include "esp_efuse.h"
#include "esp_efuse_table.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "mbedtls/pk.h"
#include "mbedtls/sha256.h"
#include "nvs.h"

#define CFG_MAX_BYTES 4000
#define SIG_MAX_BYTES 80   /* DER ECDSA P-256 */

static const char *TAG = "BOOT_GUARDIAN";

/* Public half of the config-signing key. It is part of the (signed) app image. */
extern const uint8_t cfg_pub_start[] asm("_binary_config_public_key_pem_start");
extern const uint8_t cfg_pub_end[]   asm("_binary_config_public_key_pem_end");

/* Counts boots in NVS. RTC memory is not used: it is re-initialised or lost on
 * most ESP32 resets, including the EN button. Fails closed. */
static uint32_t count_boot(void)
{
    nvs_handle_t h;
    uint32_t n = 0;
    if (nvs_open("bgstate", NVS_READWRITE, &h) != ESP_OK) return BG_RESET_HARD_THRESHOLD;
    esp_err_t err = nvs_get_u32(h, "boots", &n);
    if (err == ESP_OK || err == ESP_ERR_NVS_NOT_FOUND) {
        if (n < UINT32_MAX) n++;
        err = nvs_set_u32(h, "boots", n);
        if (err == ESP_OK) err = nvs_commit(h);
    }
    nvs_close(h);
    return err == ESP_OK ? n : BG_RESET_HARD_THRESHOLD;
}

static void clear_boot_count(void *arg)
{
    nvs_handle_t h;
    if (nvs_open("bgstate", NVS_READWRITE, &h) != ESP_OK) return;
    if (nvs_set_u32(h, "boots", 0) == ESP_OK) nvs_commit(h);
    nvs_close(h);
}

static void start_stable_timer(void)
{
    const esp_timer_create_args_t args = { .callback = clear_boot_count, .name = "bg_stable" };
    esp_timer_handle_t timer;
    ESP_ERROR_CHECK(esp_timer_create(&args, &timer));
    ESP_ERROR_CHECK(esp_timer_start_once(timer, BG_STABLE_UPTIME_MS * 1000ULL));
}

static bool timing_anomaly(int64_t t0_us)
{
    int64_t elapsed = esp_timer_get_time() - t0_us;
    ESP_LOGI(TAG, "checkpoint +%lld us", (long long)elapsed);
#if BG_BASELINE_US > 0
    return elapsed < BG_BASELINE_US - BG_MARGIN_US || elapsed > BG_BASELINE_US + BG_MARGIN_US;
#else
    ESP_LOGW(TAG, "timing baseline not calibrated, check skipped");
    return false;
#endif
}

static bool verify_signature(const uint8_t *data, size_t len, const uint8_t *sig, size_t sig_len)
{
    uint8_t hash[32];
    mbedtls_pk_context pk;
    mbedtls_pk_init(&pk);
    bool ok = mbedtls_sha256(data, len, hash, 0) == 0 &&
              mbedtls_pk_parse_public_key(&pk, cfg_pub_start, cfg_pub_end - cfg_pub_start) == 0 &&
              mbedtls_pk_verify(&pk, MBEDTLS_MD_SHA256, hash, sizeof(hash), sig, sig_len) == 0;
    mbedtls_pk_free(&pk);
    return ok;
}

/* Returns a NUL-terminated config only if its signature verifies; caller frees. */
static char *load_signed_config(void)
{
    nvs_handle_t h;
    if (nvs_open("bgcfg", NVS_READONLY, &h) != ESP_OK) return NULL;

    char *cfg = NULL;
    uint8_t sig[SIG_MAX_BYTES];
    size_t len = 0, sig_len = sizeof(sig);
    bool ok = false;

    if (nvs_get_blob(h, "policy", NULL, &len) == ESP_OK && len > 0 && len <= CFG_MAX_BYTES &&
        (cfg = calloc(1, len + 1)) != NULL &&
        nvs_get_blob(h, "policy", cfg, &len) == ESP_OK &&
        nvs_get_blob(h, "sig", sig, &sig_len) == ESP_OK) {
        ok = verify_signature((const uint8_t *)cfg, len, sig, sig_len);
    }
    nvs_close(h);
    if (!ok) { free(cfg); return NULL; }
    return cfg;
}

static bool jtag_disabled(void)
{
    uint8_t v = 0;
    return esp_efuse_read_field_blob(ESP_EFUSE_DISABLE_JTAG, &v, 1) == ESP_OK && v;
}

static bool uart_dl_disabled(void)
{
    uint8_t v = 0;
    return esp_efuse_read_field_blob(ESP_EFUSE_UART_DOWNLOAD_DIS, &v, 1) == ESP_OK && v;
}

/* True if the chip violates the signed policy. Unknown policy = strictest. */
static bool policy_violated(const char *json)
{
    bool jtag_allowed = false, uart_allowed = false;
    cJSON *root = json ? cJSON_Parse(json) : NULL;
    const cJSON *p = cJSON_GetObjectItemCaseSensitive(root, "security_policy");
    if (p) {
        jtag_allowed = cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p, "jtag_allowed"));
        uart_allowed = cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p, "uart_download_mode_allowed"));
    }
    cJSON_Delete(root);
    return (!jtag_allowed && !jtag_disabled()) || (!uart_allowed && !uart_dl_disabled());
}

bg_result_t boot_guardian_run(int64_t t0_us)
{
    uint32_t boots = count_boot();
    start_stable_timer();
    bool timing = timing_anomaly(t0_us);
    char *cfg = load_signed_config();
    bg_result_t r = bg_score(boots, timing, cfg == NULL, policy_violated(cfg));
    free(cfg);
    return r;
}

void boot_guardian_apply(const bg_result_t *r)
{
    gpio_set_level(PIN_GREEN_LED, r->state != BG_STATE_ASHUDDHA);
    gpio_set_level(PIN_RED_LED, r->state != BG_STATE_SHUDDHA);

    ESP_LOGI(TAG, "RESET:%s(%u) TIMING:%s CONFIG:%s POLICY:%s | SCORE:%d | %s",
             r->reset_flag ? "FAIL" : "ok", (unsigned)r->reset_count,
             r->timing_flag ? "FAIL" : "ok", r->config_flag ? "FAIL" : "ok",
             r->policy_flag ? "FAIL" : "ok", r->score, bg_state_name(r->state));
}
