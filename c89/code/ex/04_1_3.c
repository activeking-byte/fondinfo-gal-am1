/*@snip main*/
#include <stdio.h>
#define MIN 1
#define MAX 10
int main()
{
   int x;

   scanf("%d", &x);
   if (x >= MIN && x <= MAX)
      printf("dentro\n");
   else
      printf("fuori\n");
   return 0;
}
/*@end*/
