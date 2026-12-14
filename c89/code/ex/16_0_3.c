#include <stdio.h>

/*@snip main*/
void Scendi(int n)
{
   if (n > 0)
   {
      printf("%d ", n);
      Scendi(n - 1);
   }
}
/*@end*/

/*@snip dato*/
int main()
{
   int n;

   scanf("%d", &n);
   Scendi(n);
   printf("fine\n");
   return 0;
}
/*@end*/
