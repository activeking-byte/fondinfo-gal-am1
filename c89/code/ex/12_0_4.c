#include <stdio.h>

/*@snip dato*/
void Incrementa(int x)
{
   x = x + 1;
}

int main()
{
   int a;

   scanf("%d", &a);
   Incrementa(a);
   printf("%d\n", a);
   return 0;
}
/*@end*/
