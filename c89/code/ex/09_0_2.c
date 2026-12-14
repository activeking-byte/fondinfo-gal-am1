/*@snip main*/
#include <stdio.h>
int main()
{
   int V[7] = {2, 5, 8, 11, 14, 17, 20};
   int inf, sup, med, x;

   scanf("%d", &x);
   inf = 0;
   sup = 6;
   med = (inf + sup) / 2;
   if (V[med] == x)
      printf("trovato in posizione %d\n", med);
   else
   {
      if (V[med] < x)
         inf = med + 1;               /* x puo' stare solo a destra di med */
      else
         sup = med - 1;               /* x puo' stare solo a sinistra di med */
      printf("inf %d sup %d\n", inf, sup);
   }
   return 0;
}
/*@end*/
