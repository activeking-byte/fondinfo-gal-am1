/*@snip main*/
#include <stdio.h>

typedef enum {QUADRI, CUORI, FIORI, PICCHE} Seme;     /* valgono 0, 1, 2, 3 */

typedef struct {
   int valore;
   Seme seme;
} Carta;

int Batte(Carta a, Carta b)
{
   if (a.valore != b.valore)
      return a.valore > b.valore;
   return a.seme > b.seme;           /* stesso valore: conta l'ordine dell'enum */
}

int main()
{
   Carta c1, c2;
   int s;

   scanf("%d %d", &c1.valore, &s);
   c1.seme = s;
   scanf("%d %d", &c2.valore, &s);
   c2.seme = s;
   if (Batte(c1, c2))
      printf("vince la prima\n");
   else
      printf("vince la seconda\n");
   return 0;
}
/*@end*/
