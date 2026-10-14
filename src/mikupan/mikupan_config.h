#ifndef MIKUPAN_MIKUPAN_CONFIG_H
#define MIKUPAN_MIKUPAN_CONFIG_H

#include "mikupan_basictypes.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

extern MikuPan_Config mikupan_configuration;

void MikuPan_ConfigurationValidate(void);
void MikuPan_LoadConfiguration(const char *filename);
int MikuPan_SaveConfiguration(const char *filename);
int MikuPan_ResolveUserPath(const char *path, char *buffer,
                            size_t buffer_size);
/* original_menus as it was at startup. Switching menu systems while one is
 * open would leave it half drawn, so a change applies on the next launch. */
int MikuPan_UseOriginalMenus(void);

#ifdef __cplusplus
}
#endif

#endif//MIKUPAN_MIKUPAN_CONFIG_H
