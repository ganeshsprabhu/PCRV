#include <stdio.h>
#include <stdbool.h>
#include "seu_support.h"


/* Define K via CBMC (-DK=value) */
#ifndef K
#define K 10
#endif

/* CBMC nondeterministic input */
int nondet_int();

int controller_step(int x, int y)
{
    int output = 4;
    bool alarm = false;
    int count = 0;

    while (count < 7) {

        if (x > 10) {

            if (y == 1) {
                output = 2;
            } else {
                output = 1;
            }
        } else {
            output = output + 1;
            alarm = true;
        }

        count++;
    }

    printf("%d\n", alarm);

    return output;
}

int controller_step_seu(int x, int y)
{
    int output = 4;
    bool alarm = false;
    int count = 0;

    //mimic_seu_effect_uint32((uint32_t *)&count);
    while (count < 7) {

        //mimic_seu_effect_uint32((uint32_t *)&x);
        if (x > 10) {

            /* inject SEU into investigated variable y */
            //mimic_seu_effect_uint32((uint32_t *)&y);

            if (y == 1) {
               // mimic_seu_effect_uint32((uint32_t *)&output);
                output = 2;
            } else {
                //mimic_seu_effect_uint32((uint32_t *)&output);
                output = 1;  
            }
        } else {
            mimic_seu_effect_uint32((uint32_t *)&output);
            output = output + 1;
            alarm = true;
        }

       // mimic_seu_effect_uint32((uint32_t *)&count);
        count++;
    }

    printf("%d\n", alarm);

    return output;
}

int main()
{
    for(int t = 0; t < 1; t++)
    {
        /* Sensor inputs (nondeterministic) */
        int x = nondet_int();
        int y = nondet_int();   

        /* Optional: constrain inputs (helps CBMC) */
        __CPROVER_assume(x >= -100 && x <= 100);
        __CPROVER_assume(y >= -100 && y <= 100);

        /* Choose your range for property constant : Use bash script */
        // int K = nondet_int();
        // __CPROVER_assume(K >= 0 && K <= 50); 

        /* Original execution */  
        int output = controller_step(x,y);
        int violation_original = (output <= K);

        /* SEU execution */   
        int seu_output = controller_step_seu(x,y);    
        int violation_seu = (seu_output <= K);

      /* CRV Check */
    __CPROVER_assert( violation_original == violation_seu, "CRV check: FAILURE => CRV, SUCCESS => not CRV");

        /* Command used:
        cbmc controller.c \
  --unwind 7 \
  --unwinding-assertions \
  --bounds-check \
  --pointer-check \
  --signed-overflow-check */

    }

    return 0;
}