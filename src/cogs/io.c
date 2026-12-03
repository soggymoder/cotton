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

void cog_dotchar
(Cotton *c)
{
	putchar(pop(c));
}

void cog_dotstr
(Cotton *c)
{
    int ptr = pop(c);

    while (c->comp_mem[ptr] != '\0') {

        printf("%c", c->comp_mem[ptr]);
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

void cog_read
(Cotton *c)
{
	if (fgets((char *)c->data_mem, 256, stdin) == NULL) {
		
		return;
	}

	push(c, 0);
}
