#ifndef KRAKEN_MIC_DSP_H
#define KRAKEN_MIC_DSP_H
#include <stdint.h>
#include <stddef.h>
/* Experimental host-portable PCM stage; not connected to radio hardware. Gain Q16: 65536 = unity, 2072430 ~= +30 dB. Ceiling is PCM units, not RF deviation. */
static inline void kraken_mic_process(int16_t *pcm, size_t n, uint32_t gain_q16, int16_t ceiling) {
 if (!pcm || ceiling <= 0) return;
 if (gain_q16 < 65536u) gain_q16 = 65536u;
 if (gain_q16 > 2072430u) gain_q16 = 2072430u;
 for (size_t i=0;i<n;i++) {
  int64_t x = ((int64_t)pcm[i]*gain_q16)/65536;
  if (x > ceiling) x = ceiling;
  if (x < -(int64_t)ceiling) x = -(int64_t)ceiling;
  pcm[i]=(int16_t)x;
 }
}
#endif
