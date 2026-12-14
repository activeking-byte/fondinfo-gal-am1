/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   int i, j;

   scanf("%99s", S);
   j = 0;
   while (S[j] != '\0')             /* lunghezza, come in 1.1 */
      j++;
   j--;                             /* ultimo carattere utile */
   i = 0;
   while (i < j && S[i] == S[j])
   {
      i++;
      j--;
   }
   if (i >= j)
      printf("palindroma\n");
   else
      printf("non palindroma\n");
   return 0;
}
/*@end*/
