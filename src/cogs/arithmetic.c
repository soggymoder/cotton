#include "../cotton.h"
#include <stdio.h>

void cog_add
(Cotton *c)
{
	int b = pop(c);
    int a = pop(c);

    push(c, a + b);
}

void cog_sub
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    push(c, a - b);
}

void cog_mul
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    push(c, a * b);
}

void cog_div
(Cotton *c)
{
    int b = pop(c);
    int a = pop(c);

    if (b == 0) {

        fprintf(stderr, "cotton: you cant divide by zero, you dummy :P\n");
        return;
    }

    push(c, a / b);
}

void cog_mod
(Cotton *c)
{
	int b = pop(c);
	int a = pop(c);

	if (b == 0) {

		fprintf(stderr, "cotton: you cant modulo a number by zero, you dummy :P\n");
		return;
	}

	push(c, a % b);
}
