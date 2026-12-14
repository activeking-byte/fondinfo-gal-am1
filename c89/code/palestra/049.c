/*@snip main*/
#include <stdio.h>

int SommaDivisori(int n)
{
   int d, s;

   s = 0;
   for (d = 1; d < n; d++)
      if (n % d == 0)
         s = s + d;
   return s;
}

int main()
{
   int N, a, b, trovate;

   scanf("%d", &N);
   trovate = 0;
   for (a = 2; a <= N; a++)
   {
      b = SommaDivisori(a);
      if (b > a && b <= N && SommaDivisori(b) == a)
      {
         printf("%d %d\n", a, b);
         trovate++;
      }
   }
   if (trovate == 0)
      printf("nessuna\n");
   return 0;
}
/*@end*/
