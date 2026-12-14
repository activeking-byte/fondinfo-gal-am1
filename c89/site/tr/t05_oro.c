#include <stdio.h>
int main()
{
   int primo, secondo, n;
   scanf("%d%d", &primo, &secondo);
   if (secondo > primo)
   {
      n = primo;
      primo = secondo;
      secondo = n;
   }
   scanf("%d", &n);
   while (n >= 0)
   {
      if (n > primo)
      {
         secondo = primo;
         primo = n;
      }
      else if (n > secondo)
         secondo = n;
      scanf("%d", &n);
   }
   printf("%d %d\n", primo, secondo);
   return 0;
}
