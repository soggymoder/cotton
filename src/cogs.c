#include "cotton.h"
#include <stdio.h>
#include "cogs/io.h"
#include "cogs/immediate.h"

Cog builtins[] = {
	{".nl", cog_newline},
	{".n", cog_dotnum},
	{".c", cog_dotchar},
	{".s", cog_dotstr},
	{".stk", cog_dotstack},
	{".read", cog_read},
	{NULL, NULL}
};

const int builtins_count = (sizeof(builtins) / sizeof(builtins[0])) - 1;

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
