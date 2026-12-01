#include "../cotton.h"
#include <stdio.h>

void cog_if
(Cotton *c)
{
    if (c->ctrl_stack_ptr >= CTRL_STACK_SIZE) {

        fprintf(stderr, "cotton: there are too many nested ifs, calm down!! D:\n"); 
        return;
    }

    c->comp_mem[c->comp_mem_len++] = OP_FJMP;
    c->ctrl_stack[c->ctrl_stack_ptr++] = c->comp_mem_len;
    c->comp_mem[c->comp_mem_len++] = 0;
}

void cog_else
(Cotton *c)
{
    if (c->ctrl_stack_ptr <= 0) {

        fprintf(stderr, "cotton: i found an else without an if.. where'd that come from??\n"); 
        return;
    }

    int if_placeholder = c->ctrl_stack[--c->ctrl_stack_ptr];

    c->comp_mem[c->comp_mem_len++] = OP_JMP;
    c->ctrl_stack[c->ctrl_stack_ptr++] = c->comp_mem_len;
    c->comp_mem[c->comp_mem_len++] = 0;

    c->comp_mem[if_placeholder] = c->comp_mem_len;
}

void cog_end
(Cotton *c)
{
    if (c->ctrl_stack_ptr <= 0) {

        fprintf(stderr, "cotton: i found an end without an if.. where'd that come from??\n"); 
        return;
    }

    int target = c->ctrl_stack[--c->ctrl_stack_ptr];
    c->comp_mem[target] = c->comp_mem_len;
}

void cog_loop
(Cotton *c)
{
	if (c->ctrl_stack_ptr + 2 > CTRL_STACK_SIZE) {

		fprintf(stderr, "cotton: (control) stack overflow,., like the website,.., :<\n");
		return;
	}

	c->ctrl_stack[c->ctrl_stack_ptr++] = c->comp_mem_len;

	// this way i can keep track of how many stops are pending
	c->ctrl_stack[c->ctrl_stack_ptr++] = c->jmp_stack_ptr;
}

void cog_until
(Cotton *c)
{
	if (c->ctrl_stack_ptr < 2) {

		fprintf(stderr, "cotton: i found an until without a matching loop to go with it.. u lost smth??\n");
		return;
	}

	int jmp_start = c->ctrl_stack[--c->ctrl_stack_ptr];
	int loop_start = c->ctrl_stack[--c->ctrl_stack_ptr];	
	int until_address = c->comp_mem_len;

	c->comp_mem[c->comp_mem_len++] = OP_FJMP;
	c->comp_mem[c->comp_mem_len++] = loop_start;

	while (c->jmp_stack_ptr > jmp_start) {
		
		int jmp_placeholder = c->jmp_stack[c->jmp_stack_ptr - 1];

		if (jmp_placeholder < 0) {
			
			// doing this so i can flip the value of the address around so i can index the memory array with it
			int address = -jmp_placeholder;
			c->comp_mem[address] = c->comp_mem_len;
		}

		else {
			
			c->comp_mem[jmp_placeholder] = until_address;
		}

		--c->jmp_stack_ptr;
	}
}

// i wanted to call this cog "leave" like in forth, but, i think stop is also good and its more original for cot me thinks :o
void cog_stop
(Cotton *c)
{
	if (c->jmp_stack_ptr >= JMP_STACK_SIZE) {

		fprintf(stderr, "cotton: jump stack overflow :<\n");
		return;
	}

	c->comp_mem[c->comp_mem_len++] = OP_JMP;
	// since stop and continue use the jump stack, i've decided that to differentiate them on until's logic, stop gets a negative value and continue gets a positive value xP
	c->jmp_stack[c->jmp_stack_ptr++] = -c->comp_mem_len;
	
	c->comp_mem[c->comp_mem_len++] = 0;
}

void cog_continue
(Cotton *c)
{
	if (c->jmp_stack_ptr >= JMP_STACK_SIZE) {

		fprintf(stderr, "cotton: jump stack overflow :<\n");
		return;
	}

	c->comp_mem[c->comp_mem_len++] = OP_JMP;
	c->jmp_stack[c->jmp_stack_ptr++] = c->comp_mem_len;

	c->comp_mem[c->comp_mem_len++] = 0;
}
