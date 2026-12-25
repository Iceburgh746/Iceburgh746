#ifndef KRK_ANALOG_ONLY_H
#define KRK_ANALOG_ONLY_H
/* Policy only: callers must supply verified selected AND loaded channel modes.
 * No hardware hooks yet. Never reinterpret a DMR codeplug entry as analog. */
static inline int krk_analog_only_allow(int selected_analog, int loaded_analog, int tx_inhibited, int stock_tx_allowed) {
 return selected_analog == 1 && loaded_analog == 1 && tx_inhibited == 0 && stock_tx_allowed == 1;
}
static inline int krk_analog_only_channel(int known_analog) { return known_analog == 1; }
#endif
