#include "../cotton.h"
#include "stdio.h"

// while forth does use ! and @, im quirky and #notlikeothergirls so im changing ! to -> bc i think it makes more sense :P
void cog_store
(Cotton *c)
{
    int num = pop(c);
    int slot = pop(c);

	if (num < 0) {
		
		// this is here so that there can be negative numbers
		num += 65536;
	}

    if (slot >= 0 && slot < DATA_MEM_SIZE - 1) {

        c->data_mem[slot] = num % 256;
		c->data_mem[slot + 1] = (num / 256) % 256;
   }

    else {

        fprintf(stderr, "cotton: tried to store somewhere that don't exist,, its in the void now :(\n");
    }
}

void cog_fetch
(Cotton *c)
{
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

        fprintf(stderr, "cotton: i tried to fetch from somewhere that seemingly don't exist,, erm...\n");
    }
}
