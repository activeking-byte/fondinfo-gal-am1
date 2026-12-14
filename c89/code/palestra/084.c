/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int n;

   n = 0;
   f = fopen("conta.txt", "r");
   if (f != NULL)
   {
      if (fscanf(f, "%d", &n) != 1)
         n = 0;
      fclose(f);
   }
   n++;
   f = fopen("conta.txt", "w");
   if (f == NULL)
   {
      printf("impossibile scrivere conta.txt\n");
      return 1;
   }
   fprintf(f, "%d\n", n);
   fclose(f);
   printf("esecuzione %d\n", n);
   return 0;
}
/*@end*/
