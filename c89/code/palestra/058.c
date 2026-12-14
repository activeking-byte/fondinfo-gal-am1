/*@snip main*/
#include <stdio.h>

int SommaMassima(int V[], int n, int *pi, int *pj)
{
   int i, j, s, migliore;

   migliore = V[0];
   *pi = 0;
   *pj = 0;
   for (i = 0; i < n; i++)
   {
      s = 0;
      for (j = i; j < n; j++)
      {
         s = s + V[j];           /* s = somma di V[i] .. V[j] */
         if (s > migliore)
         {
            migliore = s;
            *pi = i;
            *pj = j;
         }
      }
   }
   return migliore;
}

int main()
{
   int V[100], n, i, ini, fin, somma;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   somma = SommaMassima(V, n, &ini, &fin);
   printf("somma %d, da %d a %d\n", somma, ini, fin);
   return 0;
}
/*@end*/
