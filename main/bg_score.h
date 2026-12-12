/* Pure scoring logic (no ESP-IDF dependency) so it can be tested on the host. */
#pragma once
#include <stdbool.h>
#include <stdint.h>

#define BG_WEIGHT_RESET           40
#define BG_WEIGHT_TIMING          20
#define BG_WEIGHT_CONFIG          30
#define BG_WEIGHT_POLICY          30
#define BG_THRESHOLD_SHUDDHA      70  /* >= 70 full access */
#define BG_THRESHOLD_MISHRA       55  /* >= 55 restricted, below: halt */
#define BG_RESET_SOFT_THRESHOLD   3
#define BG_RESET_HARD_THRESHOLD   6

typedef enum { BG_STATE_SHUDDHA = 0, BG_STATE_MISHRA, BG_STATE_ASHUDDHA } bg_state_t;

typedef struct {
    int        score;
    bool       reset_flag, timing_flag, config_flag, policy_flag;
    uint32_t   reset_count;
    bg_state_t state;
} bg_result_t;

bg_result_t bg_score(uint32_t reset_count, bool timing, bool config, bool policy);
const char *bg_state_name(bg_state_t state);
