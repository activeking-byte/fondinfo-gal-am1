/*@snip main*/
#include <stdio.h>

void Permuta(char P[], int n, int k, int usato[], char Out[], int *tot)
{
   int i;

   if (k == n)
   {
      Out[n] = '\0';
      printf("%s\n", Out);
      (*tot)++;
      return;
   }
   for (i = 0; i < n; i++)
   {
      if (!usato[i])
      {
         usato[i] = 1;
         Out[k] = P[i];
         Permuta(P, n, k + 1, usato, Out, tot);
         usato[i] = 0;
      }
   }
}

int main()
{
   char P[7], Out[7];
   int usato[6];
   int n, i, tot;

   scanf("%6s", P);
   n = 0;
   while (P[n] != '\0')
      n++;
   for (i = 0; i < n; i++)
      usato[i] = 0;
   tot = 0;
   Permuta(P, n, 0, usato, Out, &tot);
   printf("totale %d\n", tot);
   return 0;
}
/*@end*/
