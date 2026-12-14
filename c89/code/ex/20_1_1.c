/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int x, n;

   f = fopen("numeri.txt", "w");
   if (f == NULL)
   {
      printf("impossibile creare numeri.txt\n");
      return 1;
   }
   n = 0;
   scanf("%d", &x);
   while (x != 0)
   {
      fprintf(f, "%d\n", x);
      n++;
      scanf("%d", &x);
   }
   fclose(f);
   printf("scritti %d\n", n);
   return 0;
}
/*@end*/
