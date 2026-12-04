#ifndef _NETIF_WASM_ADD_H_
#define _NETIF_WASM_ADD_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int netif_wasm_add(const char* ipaddr, const char* netmask);

/* Re-probe the host-side local IPv4 address and update netif_default.
 * Returns 1 when the address changed, 0 when it stayed the same, and -1 on
 * failure. */
extern int netif_wasm_refresh(void);
extern int netif_wasm_take_ip_changed(void);
/* Returns 1 once after the chiwawa after-restore hook ran, otherwise 0. */
extern int netif_wasm_take_restore_refresh(void);
/* Wait until the chiwawa after-restore hook sets the refresh flag, or until
 * timeout_ms elapses. Returns immediately when the flag is already set;
 * returns the flag value (nonzero means a refresh is pending). */
extern int netif_wasm_wait_restore_refresh(uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* _NETIF_WASM_ADD_H_ */
