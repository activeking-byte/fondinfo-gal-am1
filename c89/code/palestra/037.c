/*@snip main*/
#include <stdio.h>
#include <string.h>
int main()
{
   char W[100], T[100];
   int k;

   k = 0;
   scanf("%99s", W);
   while (strcmp(W, "fine") != 0)
   {
      T[k] = W[0] - 'a' + 'A';
      k++;
      scanf("%99s", W);
   }
   T[k] = '\0';
   if (k == 0)
      printf("nessuna parola\n");
   else
      printf("%s\n", T);
   return 0;
}
/*@end*/
