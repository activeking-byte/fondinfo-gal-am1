/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int x, n, k;

   f = fopen("numeri.bin", "wb");
   if (f == NULL)
   {
      printf("impossibile creare numeri.bin\n");
      return 1;
   }
   scanf("%d", &x);
   while (x != 0)
   {
      fwrite(&x, sizeof(int), 1, f);
      scanf("%d", &x);
   }
   fclose(f);

   f = fopen("numeri.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.bin\n");
      return 1;
   }
   fseek(f, 0, SEEK_END);
   n = ftell(f) / (long) sizeof(int);
   if (n == 0)
      printf("nessun valore");
   for (k = n - 1; k >= 0; k--)
   {
      fseek(f, (long) k * sizeof(int), SEEK_SET);
      fread(&x, sizeof(int), 1, f);
      printf("%d", x);
      if (k > 0)
         printf(" ");
   }
   printf("\n");
   fclose(f);
   return 0;
}
/*@end*/
