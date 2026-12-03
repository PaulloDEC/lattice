/* limiter.c - see limiter.h */
#include "limiter.h"
#include <math.h>
#include <string.h>

#define LA_MAX 256                      /* look-ahead buffer (frames): 2 ms at up to 128 kHz */
static const float k_threshold = 0.966f;  /* -0.3 dBFS */
static int s_la = 88;                   /* look-ahead in frames */
static float s_delay[LA_MAX][2], s_need[LA_MAX];   /* delayed samples; the gain each one needs */
static int s_pos;
static float s_gain = 1.0f, s_att, s_rel;

void limiter_init(int rate)
{
    s_la = (int)(rate * 0.002); if (s_la < 8) s_la = 8; if (s_la > LA_MAX) s_la = LA_MAX;
    s_att = 1.0f - expf(-1.0f / (s_la / 5.0f));      /* reaches the needed gain within the look-ahead */
    s_rel = 1.0f - expf(-1.0f / (rate * 0.150f));    /* recovers over ~150 ms */
    memset(s_delay, 0, sizeof s_delay);
    for (int i = 0; i < LA_MAX; i++) s_need[i] = 1.0f;
    s_pos = 0; s_gain = 1.0f;
}
void limiter_process(float *lr, int frames)
{
    for (int i = 0; i < frames; i++) {
        float l = lr[2 * i], r = lr[2 * i + 1];
        float pk = fabsf(l) > fabsf(r) ? fabsf(l) : fabsf(r);
        s_need[s_pos] = pk > k_threshold ? k_threshold / pk : 1.0f;
        float target = 1.0f;                          /* the lowest gain any sample in the look-ahead window needs */
        for (int k = 0; k < s_la; k++) { float n = s_need[(s_pos - k + LA_MAX) % LA_MAX]; if (n < target) target = n; }
        s_gain += (target - s_gain) * (target < s_gain ? s_att : s_rel);
        int out = (s_pos - s_la + 1 + LA_MAX) % LA_MAX;   /* the sample leaving the delay line */
        float dl = s_delay[out][0], dr = s_delay[out][1];
        s_delay[s_pos][0] = l; s_delay[s_pos][1] = r;
        if (out == s_pos) { dl = l; dr = r; }
        float g = s_gain, need = s_need[out];
        if (g > need) g = need;                       /* never let the sample itself go over */
        lr[2 * i] = dl * g; lr[2 * i + 1] = dr * g;
        s_pos = (s_pos + 1) % LA_MAX;
    }
}
