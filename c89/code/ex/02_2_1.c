/*@snip main*/
#include <stdio.h>
#define SEC_MIN 60
#define SEC_ORA 3600
int main()
{
   int s, ore, minuti, secondi;

   scanf("%d", &s);                /* s >= 0 */
   ore = s / SEC_ORA;
   minuti = s % SEC_ORA / SEC_MIN; /* secondi avanzati dalle ore, in minuti */
   secondi = s % SEC_MIN;
   printf("%d h %d min %d s\n", ore, minuti, secondi);
   return 0;
}
/*@end*/
