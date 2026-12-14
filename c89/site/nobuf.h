#include <stdio.h>
static void __attribute__((constructor)) nobuf_(void){ setvbuf(stdout, NULL, _IONBF, 0); }
