#ifndef PL_ENTRY_H_3A19F736
#define PL_ENTRY_H_3A19F736

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "swe-agent-2026-380afcfa"
#define PL_VER "1.1.0"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
