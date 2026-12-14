/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char P[DIM], S[DIM];
   int k, max;

   max = 0;
   k = 0;                           /* lunghezza della corsa che finisce nella parola letta */
   scanf("%99s", S);
   while (strcmp(S, "fine") != 0)
   {
      if (k > 0 && strcmp(P, S) <= 0)
         k++;
      else
         k = 1;
      if (k > max)
         max = k;
      strcpy(P, S);                 /* la parola diventa la precedente */
      scanf("%99s", S);
   }
   printf("corsa: %d\n", max);
   return 0;
}
/*@end*/
