/* Schema: lettura fino a un terminatore (lezione 6). */
#include <stdio.h>

/*@snip main*/
int main()
{
   int n, somma;
   somma = 0;
   scanf("%d", &n);          /* prima lettura, fuori dal ciclo */
   while (n >= 0) {          /* controlla il dato appena letto */
      somma = somma + n;     /* elabora... */
      scanf("%d", &n);       /* ...poi leggi il successivo */
   }
   printf("somma: %d\n", somma);
   return 0;
}
/*@end*/
