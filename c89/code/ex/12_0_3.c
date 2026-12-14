#include <stdio.h>

/*@snip main*/
void StampaSegno(int x)
{
   if (x > 0)
      printf("positivo\n");
   else if (x < 0)
      printf("negativo\n");
   else
      printf("zero\n");
}
/*@end*/

/*@snip dato*/
int main()
{
   int n;

   scanf("%d", &n);
   StampaSegno(n);
   return 0;
}
/*@end*/
