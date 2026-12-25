#ifndef KRK_PROFILES_H
#define KRK_PROFILES_H
#include <stdint.h>
typedef struct {uint16_t target, threshold, ceiling; uint8_t ratio, gate;} krk_profile;
static const krk_profile krk_profiles[]={{3500,9000,16000,2,0},{5500,6000,16000,4,1},{4500,5000,16000,5,1},{7000,4000,16000,8,1}};
typedef struct {int32_t env; uint32_t agc;} krk_level;
static inline int16_t krk_level_sample(krk_level *s,int16_t in,unsigned profile,uint32_t maxgain){
 const krk_profile *p=&krk_profiles[profile<4?profile:0];
 int32_t a=in<0?-(int32_t)in:in;
 if(maxgain<65536)maxgain=65536;
 if(maxgain>2072430)maxgain=2072430;
 if(s->agc<65536)s->agc=65536;
 if(s->agc>maxgain)s->agc=maxgain;
 s->env+=(a-s->env)/(a>s->env?64:1600);
 uint32_t desired=(uint32_t)(((uint64_t)p->target*65536)/(s->env>128?s->env:128));
 if(desired<65536)desired=65536;
 if(desired>maxgain)desired=maxgain;
 if(p->gate && s->env<64)desired=65536;
 s->agc=(uint32_t)((int32_t)s->agc+((int32_t)desired-(int32_t)s->agc)/(desired<s->agc?64:1600));
 int32_t x=(int32_t)(((int64_t)in*s->agc)/65536), m=x<0?-x:x;
 if(p->gate && s->env<64)m/=8;
 if(m>p->threshold)m=p->threshold+(m-p->threshold)/p->ratio;
 if(m>p->ceiling)m=p->ceiling;
 return (int16_t)(x<0?-m:m);
}
#endif
