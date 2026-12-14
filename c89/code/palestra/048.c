/*@snip main*/
#include <stdio.h>

int SommaCifre(int n)
{
   int s;

   s = 0;
   while (n > 0)
   {
      s = s + n % 10;
      n = n / 10;
   }
   return s;
}

int main()
{
   int n, passi;

   scanf("%d", &n);
   passi = 0;
   while (n >= 10)
   {
      n = SommaCifre(n);
      passi++;
   }
   printf("%d %d\n", n, passi);
   return 0;
}
/*@end*/
