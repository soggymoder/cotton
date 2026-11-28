#include "../cotton.h"

void cog_not
(Cotton *c)
{
	int a = pop(c);

	push(c, !a);
}


void cog_and
(Cotton *c)
{
	int b = pop(c);
	int a = pop(c);

	push(c, (a != 0 && b != 0) ? 1 : 0);
}

void cog_or
(Cotton *c)
{
	int b = pop(c);
	int a = pop(c);

	push(c, (a != 0 || b != 0) ? 1 : 0);
}

void cog_true
(Cotton *c)
{
	push(c, 1);
}

void cog_false
(Cotton *c)
{
	push(c, 0);
}
