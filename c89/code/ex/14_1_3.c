#include <stdio.h>
#define MAXL 50

/*@snip main*/
int Lunghezza(char S[])
{
   int i;

   i = 0;
   while (S[i] != '\0')
      i++;
   return i;
}
/*@end*/

int main()
{
   char P[MAXL];

   scanf("%49s", P);
   printf("%d\n", Lunghezza(P));
   return 0;
}
