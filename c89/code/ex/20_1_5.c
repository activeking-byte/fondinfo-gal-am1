/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int x;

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
   fclose(f);                       /* chiudere prima di rileggere: svuota il buffer */

   f = fopen("numeri.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.bin\n");
      return 1;
   }
   printf("letti:");
   while (fread(&x, sizeof(int), 1, f) == 1)
      printf(" %d", x);
   printf("\n");
   fclose(f);
   return 0;
}
/*@end*/
