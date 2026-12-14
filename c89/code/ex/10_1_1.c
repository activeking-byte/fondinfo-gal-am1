/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   int i;

   scanf("%99s", S);                /* niente &: S e' gia' un indirizzo */
   i = 0;
   while (S[i] != '\0')
      i++;
   printf("%d\n", i);               /* posizione del terminatore = lunghezza */
   return 0;
}
/*@end*/
