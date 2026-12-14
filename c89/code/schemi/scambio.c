/* Schema: scambio con variabile ausiliaria (lezione 1). */
#include <stdio.h>

int main()
{
   int a, b, t;
   a = 8;
   b = 3;
/*@snip passo*/
   t = a;   /* t conserva il valore di a, che sta per essere coperto */
   a = b;
   b = t;
/*@end*/
   printf("%d %d\n", a, b);
   return 0;
}
