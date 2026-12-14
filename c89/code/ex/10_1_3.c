/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   int i;

   scanf("%99s", S);
   for (i = 0; S[i] != '\0'; i++)
      if (S[i] >= 'a' && S[i] <= 'z')
         S[i] = S[i] - 'a' + 'A';   /* stessa distanza da 'A' che da 'a' */
   printf("%s\n", S);
   return 0;
}
/*@end*/
