#include "../cotton.h"
#include <stdio.h>

// im aware c goes unused here and hence this gives a warning, yes im lazy, might do smth about it another time
void cog_newline
(Cotton *c)
{
	printf("\n");
}

void cog_dotnum
(Cotton *c)
{
	printf("%d\n", pop(c));
}

void cog_dotstr
(Cotton *c)
{
    int ptr = pop(c);

    while (c->mem[ptr] != '\0') {

        printf("%c", c->mem[ptr]);
        ptr++;
    }
}


void cog_dotstack
(Cotton *c)
{
	printf("Stack status:\n");

	if (c->stack_ptr == 0) {

		fprintf(stderr, "cotton: the stack is empty so far,,\n");

		return;
	}

	for (int i = 0; i < c->stack_ptr; i++) {

		if (i == c->stack_ptr - 1) {

			printf("[%d] <- Top\n", c->stack[i]);
		}

		else {

			printf("[%d]\n", c->stack[i]);
		}
	}
}

void cog_dotvars
(Cotton *c)
{
	bool var_finder = false;

	printf("Vars status:\n");

	for (int i = 0; i < INT_VARS_SIZE; i++) {

		if (c->int_vars_assigned[i] == false) {

			continue;
		}

		else if (c->int_vars_assigned[i]) {

			printf("[%d]\n", c->int_vars[i]);

			var_finder = true;
		}

	}

	if ( var_finder == false) {

		fprintf(stderr, "cotton: no variables have been assigned yet,,\n");
	}
}
