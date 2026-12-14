/*@snip main*/
#include <stdio.h>
int main()
{
   char d, u;

   scanf(" %c %c", &d, &u);        /* cifra delle decine e delle unità */
   printf("%d\n", (d - '0') * 10 + (u - '0'));
   return 0;
}
/*@end*/
