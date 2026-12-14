/* Schema: lettura di un file fino alla fine (lezione 20). Somma i numeri di numeri.txt. */
#include <stdio.h>

/*@snip main*/
int main()
{
   FILE *f;
   int n, somma;
   f = fopen("numeri.txt", "r");
   if (f == NULL) {
      printf("impossibile aprire numeri.txt\n");
      return 1;
   }
   somma = 0;
   while (fscanf(f, "%d", &n) == 1)   /* la lettura e' la condizione */
      somma = somma + n;
   fclose(f);
   printf("somma: %d\n", somma);
   return 0;
}
/*@end*/
