/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int x, n, somma;

   f = fopen("numeri.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.txt\n");
      return 1;
   }
   n = 0;
   somma = 0;
   while (fscanf(f, "%d", &x) == 1)
   {
      n++;
      somma = somma + x;
   }
   fclose(f);
   printf("%d numeri, somma %d\n", n, somma);
   return 0;
}
/*@end*/
