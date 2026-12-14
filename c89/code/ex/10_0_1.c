/*@snip main*/
#include <stdio.h>
int main()
{
   char S[8] = "ciao";
   int k;

   scanf("%d", &k);
   if (S[k] == '\0')
      printf("fine\n");
   else
      printf("%c\n", S[k]);
   return 0;
}
/*@end*/
