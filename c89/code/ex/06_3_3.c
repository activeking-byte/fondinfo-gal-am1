/*@snip main*/
#include <stdio.h>
int main()
{
   int n, a, b, k, picchi;

   a = 0;                          /* penultimo dato letto */
   b = 0;                          /* ultimo dato letto: il candidato */
   k = 0;                          /* quanti dati validi sono gia' in a e b */
   picchi = 0;
   scanf("%d", &n);
   while (n > 0)
   {
      if (k >= 2 && b > a && b > n)   /* b ha entrambi i vicini: a e n */
         picchi++;
      a = b;                       /* la finestra scorre di una posizione */
      b = n;
      k++;
      scanf("%d", &n);
   }
   printf("picchi: %d\n", picchi);
   return 0;
}
/*@end*/
