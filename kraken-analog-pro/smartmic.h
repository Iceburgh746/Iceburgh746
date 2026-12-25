#ifndef KRAKEN_SMARTMIC_H
#define KRAKEN_SMARTMIC_H
#include <stdint.h>
typedef struct { int32_t prev, hp, lp, env; } krk_mic_state;
/* 8 kHz prototype. Explicitly zero state at PTT start. */
static inline int16_t krk_mic_sample(krk_mic_state *s, int16_t in, uint32_t gain, int gate) {
 if(gain<65536) gain=65536;
 if(gain>2072430) gain=2072430;
 s->hp=(int32_t)in-s->prev+(s->hp*52)/64; s->prev=in;
 s->lp+=(s->hp-s->lp)*7/8;
 int32_t a=s->lp<0?-s->lp:s->lp;
 s->env+=(a-s->env)/(a>s->env?16:256);
 int32_t x=(int32_t)(((int64_t)s->lp*gain)/65536);
 if(gate && s->env<64) x=x/8;
 int32_t m=x<0?-x:x;
 if(m>6000) m=6000+(m-6000)/4;
 if(m>12000) m=12000+(m-12000)/16;
 if(m>16000) m=16000;
 return (int16_t)(x<0?-m:m);
}
#endif
