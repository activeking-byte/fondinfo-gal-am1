/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int n;

   scanf("%d", &n);
   f = fopen("registro.txt", "a");
   if (f == NULL)
   {
      printf("impossibile scrivere registro.txt\n");
      return 1;
   }
   fprintf(f, "%d\n", n);
   fclose(f);
   printf("aggiunto\n");
   return 0;
}
/*@end*/
