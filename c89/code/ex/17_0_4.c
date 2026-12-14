/*@snip dato*/
#include <stdio.h>

void Inverti(void)
{
   int n;

   scanf("%d", &n);
   if (n != -1)
   {
      Inverti();
      printf("%d\n", n);
   }
}

int main()
{
   Inverti();
   printf("fine\n");
   return 0;
}
/*@end*/
