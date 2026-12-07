#ifndef COTTON_H
#define COTTON_H

#include <stdint.h>

#define OP_PUSH_INT    0
#define OP_PUSH_STR    1
#define OP_CALL        2
#define OP_JMP         3
#define OP_FJMP        4

#define STACK_SIZE      256
#define CTRL_STACK_SIZE 64
#define JMP_STACK_SIZE	64
#define COMP_MEM_SIZE   4096
#define DATA_MEM_SIZE	32768

typedef struct Cotton Cotton;

typedef struct {
    
    char *name;
    void (*code)(Cotton *c);

} Cog;

struct Cotton {

	int16_t stack[STACK_SIZE];
	int stack_ptr;

	int ctrl_stack[CTRL_STACK_SIZE];
	int ctrl_stack_ptr;

	int jmp_stack[JMP_STACK_SIZE];
	int jmp_stack_ptr;

	int16_t comp_mem[COMP_MEM_SIZE];
	int comp_mem_ptr;
	int instruction_ptr;
	
	unsigned char data_mem[DATA_MEM_SIZE];
	int data_mem_ptr;
};

void cotton_init
(Cotton *c);

void push
(Cotton *c, int16_t v);

int16_t pop
(Cotton *c);

#endif
