#include "cotton.h"
#include "interpreter.h"
#include "cogs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void cotton_compile
(Cotton *c, char *line)
{
    line[strcspn(line, "\r\n")] = 0;
    if (line[0] == '\0' || (line[0] == '-' && line[1] == '-')) return; // i like lua's comments, i think they'd fit cot better than C's

	// this part of the compiling process is just for cotton to find strings 

    int i = 0;

    while (line[i] != '\0') {

        if (c->comp_mem_len >= COMP_MEM_SIZE - 2) {

        	fprintf(stderr, "cotton: i have ran out of memory.. can't compile anymore :<\n");        	
            return;
        }

        if (line[i] == ' ') {

            i++;
        }

        else if (line[i] == '"') {
            
            int string_start = i + 1;

            for (i = string_start; line[i] != '\0'; i++) {

                if (line[i] == '"') {

                    line[i] = '\0';
                    break;
                }

            }

            c->comp_mem[c->comp_mem_len++] = OP_PUSH_STR;

            for (int j = string_start; line[j] != '\0'; j++) {

                c->comp_mem[c->comp_mem_len++] = line[j];
            }

			c->comp_mem[c->comp_mem_len++] = '\0';
                        
            i++;
        }

		else if (line[i] == '\'') {
			
			int character = line[i + 1];

			if (line[i + 2] != '\'') {
				
				fprintf(stderr, "cotton: you seem to have forgotten to close the quotes for a character :P\n");
				return;
			}

			// this may be a character but PUSH_INT still does the job so blehh too lazy to make a PUSH_CHAR
			c->comp_mem[c->comp_mem_len++] = OP_PUSH_INT;
			c->comp_mem[c->comp_mem_len++] = character;

			// this skips over the rest of the character so that cotton doesnt get stuck !! wowza !!
			i += 3;
		}

		// now it resumes to it's usual "reading words character by character" behaviour :P

        else {
            
            int tok_start = i;
            
            while (line[i] != ' ' && line[i] != '\0') {

				i++;
            }
            
            // Here i just terminate the token temporarily
			char temp = line[i];
            line[i] = '\0';
            
            char *tok = line + tok_start;

            int found_immediate = 0;

            for (int j = 0; immediates[j].name != NULL; j++) {

                if (strcmp(tok, immediates[j].name) == 0) {

                    immediates[j].code(c);

                    found_immediate = 1;
                    break;
                }
            }

            if (!found_immediate) {
                    
                int is_int = 1;
                    
                for (int j = 0; tok[j]; j++) {
                        
                    if (!isdigit(tok[j]) && !(j == 0 && tok[j] == '-' && tok[1] != '\0')) {

                        is_int = 0;
                        break;
                    }
                }

                if (is_int) {

                    c->comp_mem[c->comp_mem_len++] = OP_PUSH_INT;
                    c->comp_mem[c->comp_mem_len++] = atoi(tok);
                } 

                else {
                        
                    int found_builtin = 0;

                    for (int j = 0; builtins[j].name != NULL; j++) {
                            
                        if (strcmp(tok, builtins[j].name) == 0) {

                            c->comp_mem[c->comp_mem_len++] = OP_CALL;
                            c->comp_mem[c->comp_mem_len++] = j;

                            found_builtin = 1;
                            break;
                        }
                    }

                    if (!found_builtin) {

                        fprintf(stderr, "cotton: sorry, i don't know what \"%s\" means :(\n", tok);
                    }
                }
            }

			// now i just add this back so that the outer loop doesn't get kirkified broken heart emoji 
			line[i] = temp;
		}
    }
}

void cotton_run
(Cotton *c)
{
    c->instruction_ptr = 0;

    while (c->instruction_ptr < c->comp_mem_len) {
        
        int op = c->comp_mem[c->instruction_ptr++];

        switch (op) {

            case OP_PUSH_INT:
            
                push(c, c->comp_mem[c->instruction_ptr++]);
                break;

			case OP_PUSH_STR:

				push(c, c->instruction_ptr);

				while (c->comp_mem[c->instruction_ptr] != '\0') {

					c->instruction_ptr++;
				}

				c->instruction_ptr++;
				break;

            case OP_CALL: {
                
                int id = c->comp_mem[c->instruction_ptr++];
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

		}
    }
}
