/*@snip main*/
#include <stdio.h>

/* La regina della riga r in colonna c e' libera se nessuna delle regine
   delle righe 0..r-1 sta nella stessa colonna o sulla stessa diagonale. */
int Libera(int col[], int r, int c)
{
   int i, d;

   for (i = 0; i < r; i++)
   {
      d = col[i] - c;
      if (d < 0)
         d = -d;
      if (d == 0 || d == r - i)
         return 0;
   }
   return 1;
}

int Conta(int col[], int r, int n)
{
   int c, tot;

   if (r == n)
      return 1;
   tot = 0;
   for (c = 0; c < n; c++)
      if (Libera(col, r, c))
      {
         col[r] = c;
         tot += Conta(col, r + 1, n);
      }
   return tot;
}

int main()
{
   int col[8], n;

   scanf("%d", &n);
   printf("%d\n", Conta(col, 0, n));
   return 0;
}
/*@end*/
