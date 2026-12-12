#include "bg_score.h"

bg_result_t bg_score(uint32_t reset_count, bool timing, bool config, bool policy)
{
    bg_result_t r = {
        .score = 100, .reset_count = reset_count,
        .reset_flag = reset_count >= BG_RESET_SOFT_THRESHOLD,
        .timing_flag = timing, .config_flag = config, .policy_flag = policy,
    };
    bool storm = reset_count >= BG_RESET_HARD_THRESHOLD;

    if (storm)               r.score -= BG_WEIGHT_RESET;
    else if (r.reset_flag)   r.score -= BG_WEIGHT_RESET / 2;
    if (timing)              r.score -= BG_WEIGHT_TIMING;
    if (config)              r.score -= BG_WEIGHT_CONFIG;
    if (policy)              r.score -= BG_WEIGHT_POLICY;
    if (r.score < 0)         r.score = 0;

    /* Hard fails: untrusted config or a reset storm halt whatever the score. */
    if (config || storm || r.score < BG_THRESHOLD_MISHRA) r.state = BG_STATE_ASHUDDHA;
    else if (r.score < BG_THRESHOLD_SHUDDHA)              r.state = BG_STATE_MISHRA;
    else                                                  r.state = BG_STATE_SHUDDHA;
    return r;
}

const char *bg_state_name(bg_state_t state)
{
    switch (state) {
    case BG_STATE_SHUDDHA: return "SHUDDHA";
    case BG_STATE_MISHRA:  return "MISHRA";
    default:               return "ASHUDDHA";
    }
}
