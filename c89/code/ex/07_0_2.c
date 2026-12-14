/*@snip main*/
#include <stdio.h>
int main()
{
   int n, b;

   scanf("%d %d", &n, &b);
   printf("ultima cifra %d, restano %d\n", n % b, n / b);
   return 0;
}
/*@end*/
