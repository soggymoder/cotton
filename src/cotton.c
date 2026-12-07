#include "cotton.h"
#include <stdio.h>

void cotton_init
(Cotton *c) 
{
	c->stack_ptr = 0;
	c->ctrl_stack_ptr = 0;
	c->jmp_stack_ptr = 0;
	
	c->comp_mem_ptr = 0;
	c->instruction_ptr = 0;

	c->data_mem_ptr = 0;

	for (int i = 0; i < DATA_MEM_SIZE; i++) {

		c->data_mem[i] = 0;
	}
}

void push
(Cotton *c, int16_t v) 
{
    if (c->stack_ptr >= STACK_SIZE) {
        
        fprintf(stderr, "cotton: stack overflow,., like the website,.., :<\n");
        return;
    }

    c->stack[c->stack_ptr++] = v;
}

int16_t pop
(Cotton *c) 
{
    if (c->stack_ptr <= 0) {

        fprintf(stderr, "cotton: stack underflow :<\n"); 
        return 0;
    }

    return c->stack[--c->stack_ptr];
}
