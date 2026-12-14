/*@snip main*/
#include <stdio.h>

int Dispari(int n);

int Pari(int n)
{
   if (n == 0)
      return 1;
   return Dispari(n - 1);
}

int Dispari(int n)
{
   if (n == 0)
      return 0;
   return Pari(n - 1);
}

int main()
{
   int n;

   scanf("%d", &n);
   if (Pari(n))
      printf("pari\n");
   else
      printf("dispari\n");
   return 0;
}
/*@end*/
