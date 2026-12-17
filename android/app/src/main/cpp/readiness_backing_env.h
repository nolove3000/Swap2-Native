#pragma once

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/* The four environment controls read by the non-placed memory probes. Keep the
 * Java readiness filter in sync. Changes to these keys are temporary: passing no
 * override on a later readiness check must not inherit a previous game's choice. */
static const char *const nx_readiness_backing_keys[] = {
    "DM_VK_PLACED_PROBE", "DM_VK_FD_ALIAS", "DM_VK_AHB_ALIAS", "DM_VK_AHB_CPU",
};
#define NX_READINESS_BACKING_N (sizeof nx_readiness_backing_keys / sizeof nx_readiness_backing_keys[0])

typedef struct {
    char *previous[NX_READINESS_BACKING_N];
    unsigned changed;
} nx_readiness_backing_env;

/* 1 if this assignment belongs to the probe (even when allocation fails). */
static int nx_readiness_backing_set(nx_readiness_backing_env *e, const char *kv, const char *eq) {
    if (!eq || eq == kv) return 0;
    size_t k = (size_t)(eq - kv);
    for (size_t i = 0; i < NX_READINESS_BACKING_N; ++i) {
        const char *name = nx_readiness_backing_keys[i];
        if (k != strlen(name) || strncmp(kv, name, k)) continue;
        if (e->changed & (1u << i)) {
            setenv(name, eq + 1, 1);
            return 1;
        }
        const char *p = getenv(name);
        char *before = p ? strdup(p) : NULL;
        if (p && !before) return 1;
        if (setenv(name, eq + 1, 1)) {
            free(before);
            return 1;
        }
        e->previous[i] = before;
        e->changed |= 1u << i;
        return 1;
    }
    return 0;
}

static void nx_readiness_backing_restore(nx_readiness_backing_env *e) {
    for (size_t i = 0; i < NX_READINESS_BACKING_N; ++i) {
        if (!(e->changed & (1u << i))) continue;
        const char *name = nx_readiness_backing_keys[i];
        if (e->previous[i]) setenv(name, e->previous[i], 1);
        else unsetenv(name);
        free(e->previous[i]);
        e->previous[i] = NULL;
    }
    e->changed = 0;
}
