/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b;
   char op;

   scanf("%d %c%d", &a, &op, &b);
   switch (op)
   {
      case '+':
         printf("%d\n", a + b);
         break;
      case '-':
         printf("%d\n", a - b);
         break;
      case '*':
         printf("%d\n", a * b);
         break;
      case '/':
      case '%':
         if (b == 0)
            printf("divisione per zero\n");
         else if (op == '/')
            printf("%d\n", a / b);
         else
            printf("%d\n", a % b);
         break;
      default:
         printf("operatore non valido\n");
   }
   return 0;
}
/*@end*/
