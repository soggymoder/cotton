#include "../cotton.h"
#include <stdio.h>

void cog_if
(Cotton *c)
{
    if (c->ctrl_stack_ptr >= CTRL_STACK_SIZE) {

        fprintf(stderr, "cotton: there are too many nested ifs, calm down!! D:\n"); 
        return;
    }

    c->mem[c->mem_len++] = OP_FJMP;
    c->ctrl_stack[c->ctrl_stack_ptr++] = c->mem_len;
    c->mem[c->mem_len++] = 0;
}

void cog_else
(Cotton *c)
{
    if (c->ctrl_stack_ptr <= 0) {

        fprintf(stderr, "cotton: i found an else without an if.. where'd that come from??\n"); 
        return;
    }

    int if_target = c->ctrl_stack[--c->ctrl_stack_ptr];

    c->mem[c->mem_len++] = OP_JMP;
    c->ctrl_stack[c->ctrl_stack_ptr++] = c->mem_len;
    c->mem[c->mem_len++] = 0;

    c->mem[if_target] = c->mem_len;
}

void cog_end
(Cotton *c)
{
    if (c->ctrl_stack_ptr <= 0) {

        fprintf(stderr, "cotton: i found an end without an if.. where'd that come from??\n"); 
        return;
    }

    int target = c->ctrl_stack[--c->ctrl_stack_ptr];
    c->mem[target] = c->mem_len;
}

void cog_loop
(Cotton *c)
{
	c->ctrl_stack[c->ctrl_stack_ptr++] = c->mem_len;
}

void cog_until
(Cotton *c)
{
	int loop_back = c->ctrl_stack[--c->ctrl_stack_ptr];

	c->mem[c->mem_len++] = OP_FJMP;
	c->mem[c->mem_len++] = loop_back;
}
