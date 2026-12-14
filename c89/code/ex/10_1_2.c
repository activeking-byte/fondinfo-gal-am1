/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   char c;
   int i, cont;

   scanf("%99s", S);
   scanf(" %c", &c);                /* lo spazio salta i separatori */
   cont = 0;
   for (i = 0; S[i] != '\0'; i++)
      if (S[i] == c)
         cont++;
   printf("%d\n", cont);
   return 0;
}
/*@end*/
