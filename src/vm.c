#include "cotton.h"
#include "vm.h"
#include "cogs.h"
#include <stdio.h>

void cotton_run
(Cotton *c)
{
    c->instruction_ptr = 0;

    while (c->instruction_ptr < c->comp_mem_ptr) {
        
        int op = c->comp_mem[c->instruction_ptr++];

        switch (op) {

            case OP_LIT: {

				push(c, c->comp_mem[c->instruction_ptr++]);
                break;
			}

            case OP_COG: {

                int id = c->comp_mem[c->instruction_ptr++];

				if (id < 0 || id >= builtins_count) {
				
					fprintf(stderr, "cotton: read an invalid cog id (%d)\n", id);
					return;
				}

				builtins[id].code(c);
                break;
			}

            case OP_JMP: {
				
				int target = c->comp_mem[c->instruction_ptr++];
				c->instruction_ptr = target;
                break;
            }

            case OP_FJMP: {

                int target = c->comp_mem[c->instruction_ptr++];

                if (pop(c) == 0) {
                    
                    c->instruction_ptr = target;
                }
                
                break;
            }

			case OP_GET: {
				
				int slot = pop(c);

				if (slot >= 0 && slot < DATA_MEM_SIZE - 1) {

					int num = c->data_mem[slot + 1] * 256 + c->data_mem[slot];

					// andd this too :P
					if (num >= 32768) {

						num -= 65536;
					}

					push(c, num);
				}

				else {

					fprintf(stderr, "cotton: tried to access an invalid memory address :(\n");
				}

				break;
			}

			case OP_PUT: {
				
				int num = pop(c);
				int slot = pop(c);

				if (num < 0) {

					//this is here so that there can be negative numbers
					num += 65536;
				}

				if (slot >= 0 && slot < DATA_MEM_SIZE - 1) {

					c->data_mem[slot] = num % 256;
					c->data_mem[slot + 1] = (num / 256) % 256;
				}

				else {

					fprintf(stderr, "cotton: tried to store somewhere that don't exist,, its in the void now :(\n");
				}

				break;
			}

			case OP_ADD: {

				int b = pop(c);
				int a = pop(c);

				push(c, a + b);
				break;
			}

			case OP_SUB: {

				int b = pop(c);
				int a = pop(c);

				push(c, a - b);
				break;
			}

			case OP_MLT: {

				int b = pop(c);
				int a = pop(c);

				push(c, a * b);
				break;
			}

			case OP_DIV: {

				int b = pop(c);
				int a = pop(c);

				if (b == 0) {

					fprintf(stderr, "cotton: you cant divide by zero, you dummy :P\n");
					return;
				}

				push(c, a / b);
				break;
			}

			case OP_MOD: {

				int b = pop(c);
				int a = pop(c);

				if (b == 0) {

					fprintf(stderr, "cotton: you cant modulo by zero, you dummy :P\n");
					return;
				}

				push(c, a % b);
				break;
			}

			case OP_EQL: {

				int b = pop(c);
				int a = pop(c);

				push(c, a == b ? 1 : 0);
				break;
			}

			case OP_NEQL: {

				int b = pop(c);
				int a = pop(c);

				push(c, a != b ? 1 : 0);
				break;
			}

			case OP_LSS: {

				int b = pop(c);
				int a = pop(c);

				push(c, a < b ? 1 : 0);
				break;
			}

			case OP_GRT: {
				
				int b = pop(c);
				int a = pop(c);

				push(c, a > b ? 1 : 0);
				break;
			}
			
			case OP_DUP: {
			
				int a = pop(c);

				push(c, a);
				push(c, a);
				break;
			}

			case OP_SWP: {
				
				int b = pop(c);
				int a = pop(c);

				push(c, b);
				push(c, a);
				break;
			}

			case OP_DRP: {
				
				pop(c);
				break;
			}

			case OP_ROT: {

				int a = pop(c);
				int b = pop(c);
				int c_ = pop(c);

				push(c, b);
				push(c, c_);
				push(c, a);
				break;
			}

			case OP_OVR: {

				int b = pop(c);
				int a = pop(c);

				push(c, a);
				push(c, b);
				push(c, a);
				break;
			}

			case OP_NIP: {

				int b = pop(c);

				pop(c);
				push(c, b);
				break;
			}

			case OP_AND: {
				
				int b = pop(c);
				int a = pop(c);

				push(c, (a != 0 && b != 0) ? 1 : 0);
				break;
			}

			case OP_OR: {

				int b = pop(c);
				int a = pop(c);

				push(c, (a != 0 || b != 0) ? 1 : 0);
				break;
			}

			case OP_NOT: {

				int a = pop(c);
				
				push(c, !a);
				break;
			}

			default: {
				
				fprintf(stderr, "cotton: read an invalid opcode (%d)\n", op);
				return;
			}
		}
    }
}
