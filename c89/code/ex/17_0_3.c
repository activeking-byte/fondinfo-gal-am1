#include <stdio.h>

/*@snip main*/
void Eco(void)
{
   int n;

   scanf("%d", &n);
   if (n != -1)
   {
      printf("%d\n", n);
      Eco();
   }
}
/*@end*/

/*@snip dato*/
int main()
{
   Eco();
   printf("fine\n");
   return 0;
}
/*@end*/
