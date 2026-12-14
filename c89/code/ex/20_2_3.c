/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   long n;
   int k, x;

   f = fopen("numeri.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.bin\n");
      return 1;
   }
   fseek(f, 0, SEEK_END);
   n = ftell(f) / (long) sizeof(int);
   printf("elementi: %ld\n", n);
   scanf("%d", &k);
   if (k < 0 || k >= n)
      printf("posizione %d inesistente\n", k);
   else
   {
      fseek(f, (long) k * sizeof(int), SEEK_SET);
      fread(&x, sizeof(int), 1, f);
      printf("posizione %d: %d\n", k, x);
   }
   fclose(f);
   return 0;
}
/*@end*/
