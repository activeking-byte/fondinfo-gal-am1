/*@snip main*/
#include <stdio.h>
int main()
{
   int x, prec, dir, ok;

   ok = 1;
   dir = 0;
   prec = 0;
   scanf("%d", &x);
   if (x != 0)
   {
      prec = x;
      scanf("%d", &x);
      while (x != 0)
      {
         if (x == prec)
            ok = 0;
         else if (x > prec)
         {
            if (dir == 1)
               ok = 0;
            dir = 1;
         }
         else
         {
            if (dir == -1)
               ok = 0;
            dir = -1;
         }
         prec = x;
         scanf("%d", &x);
      }
   }
   if (ok)
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
