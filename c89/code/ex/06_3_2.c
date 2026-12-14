/*@snip main*/
#include <stdio.h>
int main()
{
   int n, max, occ;

   scanf("%d", &n);
   if (n == 0)
      printf("nessun dato\n");
   else
   {
      max = n;
      occ = 1;
      scanf("%d", &n);
      while (n != 0)
      {
         if (n > max)
         {
            max = n;
            occ = 1;               /* nuovo massimo: il conteggio riparte */
         }
         else if (n == max)
            occ++;
         scanf("%d", &n);
      }
      printf("massimo %d occorrenze %d\n", max, occ);
   }
   return 0;
}
/*@end*/
