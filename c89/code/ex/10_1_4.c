/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM], T[2 * DIM];
   int i, j;

   scanf("%99s", S);
   j = 0;
   for (i = 0; S[i] != '\0'; i++)
   {
      T[j] = S[i];
      T[j + 1] = S[i];
      j = j + 2;
   }
   T[j] = '\0';                     /* il ciclo non lo copia: va scritto */
   printf("%s\n", T);
   return 0;
}
/*@end*/
