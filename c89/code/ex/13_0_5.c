#include <stdio.h>

/*@snip main*/
void Incrementa(int *p)
{
   *p = *p + 1;
}
/*@end*/

/*@snip dato*/
int main()
{
   int a;

   scanf("%d", &a);
   Incrementa(&a);
   printf("%d\n", a);
   return 0;
}
/*@end*/
