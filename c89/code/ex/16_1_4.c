#include <stdio.h>

/*@snip main*/
/* MCD di a e b, con a > 0 e b > 0, per sottrazioni successive */
int MCD(int a, int b)
{
   if (a == b)
      return a;
   if (a > b)
      return MCD(a - b, b);      /* i divisori comuni di a e b sono */
   return MCD(a, b - a);         /* gli stessi di a-b e b */
}
/*@end*/

int main(void)
{
   int a, b;
   scanf("%d %d", &a, &b);
   printf("%d\n", MCD(a, b));
   return 0;
}
