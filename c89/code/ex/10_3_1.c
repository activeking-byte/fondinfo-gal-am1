/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char T[DIM], P[DIM];
   int i, k, trovate;

   scanf("%99s%99s", T, P);
   trovate = 0;
   for (i = 0; T[i] != '\0'; i++)   /* ogni tentativo parte da i */
   {
      k = 0;                        /* prefisso comune di P e T+i (2.3) */
      while (P[k] != '\0' && T[i + k] == P[k])
         k++;
      if (P[k] == '\0')             /* coincide tutta P */
      {
         if (trovate > 0)
            printf(" ");
         printf("%d", i);
         trovate++;
      }
   }
   if (trovate == 0)
      printf("assente");
   printf("\n");
   return 0;
}
/*@end*/
