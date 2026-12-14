/* Schema: scansione di una matrice per righe, per colonne, sulla diagonale (lezione 11). */
#include <stdio.h>
#define N 10

/*@snip main*/
int main()
{
   int M[N][N], n, i, j, s;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
         scanf("%d", &M[i][j]);
   for (i = 0; i < n; i++) {       /* per righe: i fuori, j dentro */
      s = 0;                       /* un risultato per riga: azzera qui */
      for (j = 0; j < n; j++)
         s = s + M[i][j];
      printf("riga %d: %d\n", i, s);
   }
   for (j = 0; j < n; j++) {       /* per colonne: j fuori, i dentro */
      s = 0;
      for (i = 0; i < n; i++)
         s = s + M[i][j];
      printf("colonna %d: %d\n", j, s);
   }
   s = 0;
   for (i = 0; i < n; i++)         /* diagonale: un solo indice */
      s = s + M[i][i];
   printf("diagonale: %d\n", s);
   return 0;
}
/*@end*/
