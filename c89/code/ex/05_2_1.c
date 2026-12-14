/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i;

   do                              /* come in 1.4 */
      scanf("%d", &n);
   while (n < 1 || n > 10);
   for (i = 1; i <= 10; i++)       /* come in 1.1, con un altro corpo */
   {
      printf("%d", n * i);
      if (i < 10)                  /* lo spazio solo TRA due numeri */
         printf(" ");
   }
   printf("\n");
   return 0;
}
/*@end*/
