#include <assert.h>
#include <stdio.h>
#include "bg_score.h"

static void expect(uint32_t n, bool t, bool c, bool p, int score, bg_state_t st)
{
    bg_result_t r = bg_score(n, t, c, p);
    assert(r.score == score && r.state == st);
}

int main(void)
{
    expect(1, 0, 0, 0, 100, BG_STATE_SHUDDHA);   /* TC-03 */
    expect(1, 0, 1, 0, 70,  BG_STATE_ASHUDDHA);  /* TC-04 */
    expect(6, 0, 0, 0, 60,  BG_STATE_ASHUDDHA);  /* TC-05 */
    expect(1, 0, 0, 1, 70,  BG_STATE_SHUDDHA);   /* TC-06 boundary */
    expect(3, 0, 0, 1, 50,  BG_STATE_ASHUDDHA);  /* TC-07 */
    expect(3, 0, 0, 0, 80,  BG_STATE_SHUDDHA);
    expect(3, 1, 0, 0, 60,  BG_STATE_MISHRA);
    puts("all scoring tests passed");
    return 0;
}
