/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int x, n;

   f = fopen("numeri.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.txt\n");
      return 1;
   }
   n = 0;
   while (fscanf(f, "%d", &x) == 1)
      n++;
   fclose(f);
   printf("%d\n", n);
   return 0;
}
/*@end*/
