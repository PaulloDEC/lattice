/*
 * limiter.h - a look-ahead peak limiter on the final mix (music + sound effects), so loud passages never clip.
 * Below the threshold (-0.3 dBFS) the signal passes through unchanged, only delayed by the 2 ms look-ahead; a peak
 * that would cross it is met by a smooth gain reduction that starts before it and recovers over ~150 ms.
 */
#ifndef HOCUS_LIMITER_H
#define HOCUS_LIMITER_H
void limiter_init(int rate);
void limiter_process(float *lr, int frames);   /* interleaved stereo, 1.0 = full scale, in place; out <= threshold */
#endif
