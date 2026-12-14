#include <stdio.h>

void Scambia(int *p, int *q)
{
   int aux;

   aux = *p;
   *p = *q;
   *q = aux;
}

/*@snip main*/
void Ordina2(int *p, int *q)
{
   if (*p > *q)            /* si confrontano i valori, non gli indirizzi */
      Scambia(p, q);       /* p e q sono gia' indirizzi: niente & */
}
/*@end*/

int main()
{
   int a, b;

   scanf("%d %d", &a, &b);
   Ordina2(&a, &b);
   printf("%d %d\n", a, b);
   return 0;
}
