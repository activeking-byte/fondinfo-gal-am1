/*@snip main*/
#include <stdio.h>
int main()
{
   int prec, x;

   scanf("%d", &prec);                /* il primo dato non ha un precedente */
   scanf("%d", &x);
   if (x > prec)
      printf("su\n");
   else
      printf("non su\n");
   prec = x;                          /* solo dopo il confronto */
   scanf("%d", &x);
   if (x > prec)
      printf("su\n");
   else
      printf("non su\n");
   return 0;
}
/*@end*/
