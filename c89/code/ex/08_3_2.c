/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, rip, x;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   rip = 0;
   x = 0;
   for (i = 0; i < n - 1 && !rip; i++)
   {
      j = i + 1;                    /* si cerca V[i] solo alla sua destra */
      while (j < n && V[j] != V[i])
         j++;
      if (j < n)
      {
         rip = 1;
         x = V[i];                  /* salvato: il for incrementera' i */
      }
   }
   if (rip)
      printf("ripetuto: %d\n", x);
   else
      printf("tutti distinti\n");
   return 0;
}
/*@end*/
