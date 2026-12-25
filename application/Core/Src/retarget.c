#include <stdio.h>

/* Disable semihosting */
__asm(".global __use_no_semihosting\n");

#ifndef __MICROLIB
__asm(".global __ARM_use_no_argv\n");


FILE __stdout;
FILE __stdin;
FILE __stderr;
#endif

/* Standard output */
int fputc(int ch, FILE *f)
{
    (void)f;

    return ch;
}

/* Standard input */
int fgetc(FILE *f)
{
    (void)f;

    return EOF;
}

/* File error */
int ferror(FILE *f)
{
    (void)f;

    return 0;
}

/* Program termination */
void _sys_exit(int return_code)
{
    (void)return_code;

    while (1)
    {
    }
}

/* Debug character output */
void _ttywrch(int ch)
{
    (void)ch;
}