/*@snip main*/
#include <stdio.h>
#define N 4

int main()
{
   FILE *f;
   int V[N] = {3, 1000000, -7, 42};
   int x;

   f = fopen("numeri.bin", "wb");
   if (f == NULL)
   {
      printf("impossibile creare numeri.bin\n");
      return 1;
   }
   fwrite(V, sizeof(int), N, f);    /* N blocchi da sizeof(int) byte, cosi' come sono in memoria */
   fclose(f);

   f = fopen("numeri.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.bin\n");
      return 1;
   }
   while (fread(&x, sizeof(int), 1, f) == 1)   /* 1 = un blocco letto */
      printf("letto %d\n", x);
   fclose(f);
   return 0;
}
/*@end*/
