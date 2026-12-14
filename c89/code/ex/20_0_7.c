/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int m;

   f = fopen("valore.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire valore.bin\n");
      return 1;
   }
   fread(&m, sizeof(int), 1, f);
   fclose(f);
   printf("%d\n", m);
   return 0;
}
/*@end*/
