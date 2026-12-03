#include "cotton.h"
#include <stdio.h>
#include "cogs/arithmetic.h"
#include "cogs/comparison.h"
#include "cogs/logic.h"
#include "cogs/stack.h"
#include "cogs/memory.h"
#include "cogs/io.h"
#include "cogs/immediate.h"

Cog builtins[] = {
	{"+", cog_add},
	{"-", cog_sub},
	{"*", cog_mul},
	{"/", cog_div},
	{"%", cog_mod},
	{"=", cog_equal},
	{"!=", cog_unequal},
	{"<", cog_lssr},
	{">", cog_grtr},
	{"!", cog_not},
	{"&&", cog_and},
	{"||", cog_or},
	{"T", cog_true},
	{"F", cog_false},
	{"dup", cog_dup},
	{"swap", cog_swap},
	{"drop", cog_drop},
	{"rot", cog_rotate},
	{"->", cog_store},
	{"@", cog_fetch},
	{"nl", cog_newline},
	{".n", cog_dotnum},
	{".c", cog_dotchar},
	{".s", cog_dotstr},
	{".stk", cog_dotstack},
	{".read", cog_read},
	{NULL, NULL}
};

Cog immediates[] = {
	{"if", cog_if},
	{"else", cog_else},
	{"end", cog_end},
	{"loop", cog_loop},
	{"until", cog_until},
	{"stop", cog_stop},
	{"cont", cog_continue},
	{NULL, NULL}
};
