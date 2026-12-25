#ifndef KRK_METER_H
#define KRK_METER_H
#include <stdint.h>
typedef struct { uint32_t peak_pcm, deviation_hz; uint8_t calibrated; } krk_meter;
/* Coefficient: measured Hz per PCM count in Q16. Zero means uncalibrated. */
static inline krk_meter krk_measure_peak(const int16_t *p, unsigned n, uint32_t hz_per_count_q16) {
 krk_meter r={0,0,0}; if(!p || !n) return r;
 for(unsigned i=0;i<n;i++){int32_t x=p[i]; uint32_t a=x<0?-x:x; if(a>r.peak_pcm)r.peak_pcm=a;}
 if(hz_per_count_q16){r.calibrated=1; r.deviation_hz=(uint32_t)(((uint64_t)r.peak_pcm*hz_per_count_q16+32768)>>16);}
 return r;
}
#endif
