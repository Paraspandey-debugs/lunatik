/*
 * SPDX-FileCopyrightText: (c) 2026 Ring Zero Desenvolvimento de Software LTDA
 * SPDX-License-Identifier: MIT OR GPL-2.0-only
 */

#ifndef luavc_h
#define luavc_h

#include <lunatik.h>

#ifdef CONFIG_VT
#include <linux/vt_kern.h>

typedef struct {
	struct vc_data *vc;
	unsigned int c;
} luavc_t;

#define luavc_reset(object, vc_ptr, character)	\
do { \
	luavc_t *lvc = (luavc_t *)(object)->private; \
	lvc->vc = (vc_ptr); \
	lvc->c = (character); \
} while (0)

static inline void luavc_clear(lunatik_object_t *object)
{
	luavc_t *lvc = (luavc_t *)object->private;
	lvc->vc = NULL;
	lvc->c = 0;
}

lunatik_object_t *luavc_new(lua_State *L);

#define luavc_attach(L, obj, field)	lunatik_attach(L, obj, field, luavc_new)

#endif /* CONFIG_VT */
#endif /* luavc_h */
