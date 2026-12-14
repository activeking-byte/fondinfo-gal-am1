/*@snip main*/
#include <stdio.h>

void Formatta(int n, char S[])
{
   char T[20];
   int k, c, i;

   k = 0;
   c = 0;
   do
   {
      if (c == 3)              /* tre cifre scritte: prima della prossima va un punto */
      {
         T[k] = '.';
         k++;
         c = 0;
      }
      T[k] = '0' + n % 10;
      k++;
      c++;
      n = n / 10;
   } while (n > 0);
   for (i = 0; i < k; i++)     /* T e' al rovescio: si copia dalla fine */
      S[i] = T[k - 1 - i];
   S[k] = '\0';
}

int main()
{
   char S[20];
   int n;

   scanf("%d", &n);
   Formatta(n, S);
   printf("%s\n", S);
   return 0;
}
/*@end*/
