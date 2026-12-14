#include <stdio.h>

/*@snip main*/
void Sali(int n)
{
   if (n > 0)
   {
      Sali(n - 1);
      printf("%d ", n);
   }
}
/*@end*/

/*@snip dato*/
int main()
{
   int n;

   scanf("%d", &n);
   Sali(n);
   printf("fine\n");
   return 0;
}
/*@end*/
