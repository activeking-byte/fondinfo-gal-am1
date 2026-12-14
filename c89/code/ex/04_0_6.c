/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   switch (n)
   {
      case 1:
         printf("uno\n");
         break;
      case 2:
         printf("due\n");
         break;
      case 3:
         printf("tre\n");
         break;
      default:
         printf("altro\n");
   }
   return 0;
}
/*@end*/
