#ifndef IRIDIUM_GMRS_H
#define IRIDIUM_GMRS_H
#include <stdint.h>
#define IRIDIUM_NAME "WRCX212 IRIDIUM PRO"
#define IRIDIUM_VERSION "1.0-dev"
/* Frequencies in Hz. Channel 1..22 simplex; 23..30 repeater pairs. */
static inline uint32_t iridium_rx_hz(unsigned ch){if(ch>=1&&ch<=7)return 462562500u+(ch-1)*25000u;if(ch>=8&&ch<=14)return 467562500u+(ch-8)*25000u;if(ch>=15&&ch<=30)return 462550000u+((ch-15)%8)*25000u;return 0;}
static inline uint32_t iridium_tx_hz(unsigned ch){uint32_t f=iridium_rx_hz(ch);return ch>=23&&ch<=30?f+5000000u:f;}
/* 8..14 require handheld integral antenna and 0.5 W ERP; disabled here. 1..7 require <=5 W ERP. Power verification is external. */
static inline int iridium_tx_allowed(unsigned ch,int equipment_authorized,int channel_power_bandwidth_verified,int stock_allowed){return iridium_rx_hz(ch)!=0 && !(ch>=8&&ch<=14) && equipment_authorized==1 && channel_power_bandwidth_verified==1 && stock_allowed==1;}
#endif
