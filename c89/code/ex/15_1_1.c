/*@snip main*/
#include <stdio.h>

typedef struct {
   int giorno;
   int mese;
   int anno;
} Data;

int main()
{
   Data d1, d2;

   scanf("%d %d %d", &d1.giorno, &d1.mese, &d1.anno);
   d2 = d1;                /* copia tutti i campi */
   d2.anno++;              /* cambia solo la copia */
   printf("%d/%d/%d %d/%d/%d\n", d1.giorno, d1.mese, d1.anno,
          d2.giorno, d2.mese, d2.anno);
   return 0;
}
/*@end*/
