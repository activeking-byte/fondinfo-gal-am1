/*@snip main*/
#include <stdio.h>
int main()
{
   int n, max, k, pos;

   scanf("%d", &n);
   if (n == 0)
      printf("nessun dato\n");
   else
   {
      max = n;
      k = 1;                       /* posizione del dato appena letto */
      pos = 1;                     /* posizione del massimo */
      scanf("%d", &n);
      while (n != 0)
      {
         k++;
         if (n > max)              /* > e non >=: resta la prima occorrenza */
         {
            max = n;
            pos = k;
         }
         scanf("%d", &n);
      }
      printf("massimo %d in posizione %d\n", max, pos);
   }
   return 0;
}
/*@end*/
