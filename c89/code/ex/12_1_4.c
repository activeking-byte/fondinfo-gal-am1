#include <stdio.h>

/*@snip main*/
int Primo(int n)
{
   int d;

   if (n < 2)
      return 0;
   for (d = 2; d * d <= n; d++)
      if (n % d == 0)
         return 0;         /* trovato un divisore: la risposta e' gia' nota */
   return 1;
}
/*@end*/

int main()
{
   int n;

   scanf("%d", &n);
   if (Primo(n))
      printf("primo\n");
   else
      printf("non primo\n");
   return 0;
}
