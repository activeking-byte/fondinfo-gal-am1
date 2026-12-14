/*@snip main*/
#include <stdio.h>
int main()
{
   char c;

   scanf(" %c", &c);
   switch (c)
   {
      case 'a':
      case 'e':
      case 'i':
      case 'o':
      case 'u':
         printf("vocale\n");
         break;
      default:
         printf("consonante\n");
   }
   return 0;
}
/*@end*/
