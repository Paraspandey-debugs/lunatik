/*
 * SPDX-FileCopyrightText: (c) 2026 Ring Zero Desenvolvimento de Software LTDA
 * SPDX-License-Identifier: MIT OR GPL-2.0-only
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#include <linux/vt_kern.h>
#include <linux/console_struct.h>

#include <lunatik.h>
#include "luavc.h"

#ifdef CONFIG_VT

LUNATIK_PRIVATECHECKER(luavc_check, luavc_t *,
	luaL_argcheck(L, private->vc != NULL, ix, "vc is not set");
);

static int luavc_char(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->c);
	return 1;
}

static int luavc_num(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->vc->vc_num);
	return 1;
}

static int luavc_x(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->vc->state.x);
	return 1;
}

static int luavc_y(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->vc->state.y);
	return 1;
}

static int luavc_cols(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->vc->vc_cols);
	return 1;
}

static int luavc_rows(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->vc->vc_rows);
	return 1;
}

static int luavc_color(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushinteger(L, (lua_Integer)lvc->vc->state.color);
	return 1;
}

static int luavc_attrs(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	struct vc_state *state = &lvc->vc->state;
	unsigned int attrs = 0;

	if (state->intensity == VCI_BOLD)
		attrs |= 1;
	else if (state->intensity == VCI_HALF_BRIGHT)
		attrs |= 2;
	if (state->italic)
		attrs |= 4;
	if (state->underline)
		attrs |= 8;
	if (state->blink)
		attrs |= 16;
	if (state->reverse)
		attrs |= 32;

	lua_pushinteger(L, (lua_Integer)attrs);
	return 1;
}

static int luavc_italic(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushboolean(L, lvc->vc->state.italic);
	return 1;
}

static int luavc_underline(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushboolean(L, lvc->vc->state.underline);
	return 1;
}

static int luavc_blink(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushboolean(L, lvc->vc->state.blink);
	return 1;
}

static int luavc_reverse(lua_State *L)
{
	luavc_t *lvc = luavc_check(L, 1);
	lua_pushboolean(L, lvc->vc->state.reverse);
	return 1;
}

static const luaL_Reg luavc_lib[] = {
	{NULL, NULL}
};

static const luaL_Reg luavc_mt[] = {
	{"__gc", lunatik_deleteobject},
	{"char", luavc_char},
	{"num", luavc_num},
	{"x", luavc_x},
	{"y", luavc_y},
	{"cols", luavc_cols},
	{"rows", luavc_rows},
	{"color", luavc_color},
	{"attrs", luavc_attrs},
	{"italic", luavc_italic},
	{"underline", luavc_underline},
	{"blink", luavc_blink},
	{"reverse", luavc_reverse},
	{NULL, NULL}
};

LUNATIK_OPENER(vc);
static const lunatik_class_t luavc_class = {
	.name = "vc",
	.methods = luavc_mt,
	.release = NULL,
	.opener = luaopen_vc,
	.opt = LUNATIK_OPT_HARDIRQ | LUNATIK_OPT_SINGLE,
};

lunatik_object_t *luavc_new(lua_State *L)
{
	lunatik_require(L, &luavc_class);
	lunatik_object_t *object = lunatik_newobject(L, &luavc_class, sizeof(luavc_t), LUNATIK_OPT_NONE);
	return object;
}
EXPORT_SYMBOL(luavc_new);

LUNATIK_CLASSES(vc, &luavc_class);
LUNATIK_NEWLIB(vc, luavc_lib, luavc_classes);

static int __init luavc_init(void)
{
	return 0;
}

static void __exit luavc_exit(void)
{
}

module_init(luavc_init);
module_exit(luavc_exit);
MODULE_LICENSE("Dual MIT/GPL");
MODULE_AUTHOR("Antigravity");

#endif /* CONFIG_VT */
