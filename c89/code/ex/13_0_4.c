/*@snip main*/
#include <stdio.h>
int main()
{
   int x;
   int *p;

   scanf("%d", &x);
   if (x > 0)
      p = &x;
   else
      p = NULL;
   if (p == NULL)
      printf("nessuno\n");
   else
      printf("%d\n", *p);
   return 0;
}
/*@end*/
