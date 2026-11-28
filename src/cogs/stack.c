#include "../cotton.h"

void cog_dup
(Cotton *c)
{
    int a = pop(c);

    push(c, a);
    push(c, a);
}

void cog_swap
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    push(c, b);
    push(c, a);
}

void cog_drop
(Cotton *c)
{
    pop(c);
}

void cog_rotate
(Cotton *c)
{
	int a = pop(c);
	int b = pop(c);
	int c_ = pop(c);

	push(c, b);
	push(c, c_);
	push(c, a);
}
