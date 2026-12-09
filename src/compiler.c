#include "cotton.h"
#include "compiler.h"
#include "cogs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
	char *name;
	int opcode;
} Opcode;

Opcode opcodes[] = {
	{"@", OP_GET},
	{"->", OP_PUT},
	{"+", OP_ADD},
	{"-", OP_SUB},
	{"*", OP_MLT},
	{"/", OP_DIV},
	{"%", OP_MOD},
	{"=", OP_EQL},
	{"!=", OP_NEQL},
	{"<", OP_LSS},
	{">", OP_GRT},
	{"dup", OP_DUP},
	{"swap", OP_SWP},
	{"drop", OP_DRP},
	{"rot", OP_ROT},
	{"over", OP_OVR},
	{"nip", OP_NIP},
	{"&&", OP_AND},
	{"||", OP_OR},
	{"!", OP_NOT},
};

const int opcodes_count = (sizeof(opcodes) / sizeof(opcodes[0]));

int find_opcode
(char *id)
{
	for (int i = 0; i < opcodes_count; i++) {

		if (strcmp(id, opcodes[i].name) == 0) {

			return opcodes[i].opcode;
		}
	}

	return -1;
}

void cotton_compile
(Cotton *c, char *line)
{
	line[strcspn(line, "\r\n")] = 0;
	if (line[0] == '\0' || (line[0] == '-' && line[1] == '-')) return; // i like lua's comments, i think they'd fit cot better than C's

	// this part of the compiling process is just for cotton to find strings 

	int i = 0;

	while (line[i] != '\0') {

		if (c->comp_mem_ptr >= COMP_MEM_SIZE - 2) {

			fprintf(stderr, "cotton: i have ran out of memory.. can't compile anymore :<\n");			
			return;
		}

		if (line[i] == ' ') {

			i++;
		}

		else if (line[i] == '"') {
			
			int string_start = i + 1;
			int string_address = c->data_mem_ptr;

			for (i = string_start; line[i] != '\0'; i++) {

				if (line[i] == '"') {

					line[i] = '\0';
					break;
				}

			}

			c->comp_mem[c->comp_mem_ptr++] = OP_LIT;
			c->comp_mem[c->comp_mem_ptr++] = string_address;

			for (int j = string_start; line[j] != '\0'; j++) {

				c->data_mem[c->data_mem_ptr++] = line[j];
			}

			c->data_mem[c->data_mem_ptr++] = '\0';

			i++;
		}

		else if (line[i] == '\'') {
			
			int character = line[i + 1];

			if (line[i + 2] != '\'') {
				
				fprintf(stderr, "cotton: you seem to have forgotten to close the quotes for a character :P\n");
				return;
			}

			c->comp_mem[c->comp_mem_ptr++] = OP_LIT;
			c->comp_mem[c->comp_mem_ptr++] = character;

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

					c->comp_mem[c->comp_mem_ptr++] = OP_LIT;
					c->comp_mem[c->comp_mem_ptr++] = atoi(tok);
				} 

				else if (strcmp(tok, "T") == 0) {
					
					c->comp_mem[c->comp_mem_ptr++] = OP_LIT;
					c->comp_mem[c->comp_mem_ptr++] = 1;
				}

				else if (strcmp(tok, "F") == 0) {
					
					c->comp_mem[c->comp_mem_ptr++] = OP_LIT;
					c->comp_mem[c->comp_mem_ptr++] = 0;
				}

				else {

					int opcode = find_opcode(tok);

					if (opcode != -1) {

						c->comp_mem[c->comp_mem_ptr++] = opcode;
					}

					else {
					 
						int found_builtin = 0;

						for (int j = 0; builtins[j].name != NULL; j++) {
							
							if (strcmp(tok, builtins[j].name) == 0) {

								c->comp_mem[c->comp_mem_ptr++] = OP_COG;
								c->comp_mem[c->comp_mem_ptr++] = j;

								found_builtin = 1;
								break;
							}
					}

					if (!found_builtin) {

						fprintf(stderr, "cotton: sorry, i don't know what \"%s\" means :(\n", tok);
					}
				}
			}
		}

			// now i just add this back so that the outer loop doesn't get kirkified broken heart emoji
			line[i] = temp;
		}
	}
}
