#ifndef COTTON_H
#define COTTON_H

#include <stdint.h>

#define OP_LIT    0
#define OP_COG    1
#define OP_JMP    2
#define OP_FJMP   3
#define OP_GET    4
#define OP_PUT    5
#define OP_ADD    6
#define OP_SUB    7
#define OP_MLT    8
#define OP_DIV    9
#define OP_MOD    10
#define OP_EQL    11
#define OP_NEQL   12
#define OP_LSS    13
#define OP_GRT    14
#define OP_DUP    15
#define OP_SWP    16
#define OP_DRP    17
#define OP_ROT    18
#define OP_OVR    19
#define OP_NIP    20
#define OP_AND    21
#define OP_OR     22
#define OP_NOT    23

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
