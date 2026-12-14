/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int n;

   scanf("%d", &n);
   f = fopen("valore.bin", "wb");
   if (f == NULL)
   {
      printf("impossibile creare valore.bin\n");
      return 1;
   }
   fwrite(&n, sizeof(int), 1, f);
   fclose(f);
   printf("scritto valore.bin\n");
   return 0;
}
/*@end*/
