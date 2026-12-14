/*@snip main*/
#include <stdio.h>
#include <string.h>
int main()
{
   char S[100];
   int p, i;

   scanf("%99s", S);
   p = (int) strlen(S) - 1;
   while (p >= 0 && S[p] != '.')
      p--;
   if (p < 0)
      printf("nessuna\n");
   else if (S[p + 1] == '\0')
      printf("vuota\n");
   else
   {
      for (i = p + 1; S[i] != '\0'; i++)
         printf("%c", S[i]);
      printf("\n");
   }
   return 0;
}
/*@end*/
