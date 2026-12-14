/*@snip main*/
#include <stdio.h>
int main()
{
   int n, d;

   scanf("%d", &n);                /* n >= 2 */
   d = 2;
   while (n % d != 0)              /* si ferma al piu' tardi con d == n */
      d++;
   if (d == n)
      printf("primo\n");
   else
      printf("non primo: divisibile per %d\n", d);
   return 0;
}
/*@end*/
