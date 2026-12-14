/* Schema: verifica "per ogni" / "esiste" con una variabile di esito (lezione 8). */
#include <stdio.h>
#define DIM 100

/*@snip main*/
int main()
{
   int A[DIM], B[DIM], n, i, uguali;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   for (i = 0; i < n; i++)
      scanf("%d", &B[i]);
   uguali = 1;                  /* nessun controesempio trovato finora */
   i = 0;
   while (i < n && uguali) {
      if (A[i] != B[i])
         uguali = 0;            /* un controesempio basta: si smette */
      i++;
   }
   if (uguali)
      printf("uguali\n");
   else
      printf("diversi\n");
   return 0;
}
/*@end*/
