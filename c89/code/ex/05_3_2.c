/*@snip main*/
#include <stdio.h>
int main()
{
   int n, passi;

   scanf("%d", &n);                /* n >= 1 */
   passi = 0;
   printf("%d\n", n);
   while (n != 1)
   {
      if (n % 2 == 0)
         n = n / 2;
      else
         n = 3 * n + 1;
      passi++;
      printf("%d\n", n);
   }
   printf("passi: %d\n", passi);
   return 0;
}
/*@end*/
