#include <stdio.h>
#define MAXL 50

int Lunghezza(char S[])
{
   int i;

   i = 0;
   while (S[i] != '\0')
      i++;
   return i;
}

/*@snip main*/
void Inverti(char S[])
{
   int i, j;
   char aux;

   i = 0;
   j = Lunghezza(S) - 1;      /* ultimo carattere prima di '\0' */
   while (i < j)
   {
      aux = S[i];
      S[i] = S[j];
      S[j] = aux;
      i++;
      j--;
   }
}
/*@end*/

int main()
{
   char P[MAXL];

   scanf("%49s", P);
   Inverti(P);
   printf("%s\n", P);
   return 0;
}
