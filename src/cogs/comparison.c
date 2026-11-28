#include "../cotton.h"

void cog_equal
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    push(c, a == b ? 1 : 0);
}

void cog_unequal
(Cotton *c)
{
	int b = pop(c);
	int a = pop(c);

	push(c, a != b ? 1 : 0);
}

void cog_lssr
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    push(c, a < b ? 1 : 0);
}

void cog_grtr
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    push(c, a > b ? 1 : 0);
}
