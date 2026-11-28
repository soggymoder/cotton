#include "../cotton.h"
#include "stdio.h"

// while forth does use ! and @, im quirky and #notlikeothergirls so im changing ! to -> bc i think it makes more sense :P
void cog_store
(Cotton *c)
{
    int num = pop(c);
    int slot = pop(c);

    if (slot >= 0 && slot < INT_VARS_SIZE) {

        c->int_vars[slot] = num;
		c->int_vars_assigned[slot] = true;
   }

    else {

        fprintf(stderr, "cotton: tried to store somewhere that don't exist,, its in the void now :(\n");
    }
}

void cog_fetch
(Cotton *c)
{
    int slot = pop(c);

    if (slot >= 0 && slot < INT_VARS_SIZE) {

 		push(c, c->int_vars[slot]);
    }

    else {

        fprintf(stderr, "cotton: i tried to fetch from somewhere that seemingly don't exist,, erm...\n");
    }
}
