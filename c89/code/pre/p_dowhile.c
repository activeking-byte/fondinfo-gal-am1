/*@snip main*/
#include <stdio.h>
int main()
{
   int v;
   do                      /* il corpo va eseguito almeno una volta */
   {
      printf("voto (18-30): ");
      scanf("%d", &v);
   } while (v < 18 || v > 30);
   printf("letto %d\n", v);
   return 0;
}
/*@end*/
