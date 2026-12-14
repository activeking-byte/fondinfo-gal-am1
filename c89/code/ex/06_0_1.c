/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   while (n >= 0)
   {
      printf("%d\n", n * 2);
      scanf("%d", &n);                /* il dato successivo, in fondo al corpo */
   }
   printf("fine\n");
   return 0;
}
/*@end*/
