/*@snip main*/
#include <stdio.h>
int main()
{
   int a1, b1, a2, b2, sinistro, destro;

   scanf("%d %d %d %d", &a1, &b1, &a2, &b2);
   if (a1 > a2)
      sinistro = a1;
   else
      sinistro = a2;
   if (b1 < b2)
      destro = b1;
   else
      destro = b2;
   if (sinistro > destro)
      printf("vuota\n");
   else
      printf("%d %d\n", sinistro, destro);
   return 0;
}
/*@end*/
