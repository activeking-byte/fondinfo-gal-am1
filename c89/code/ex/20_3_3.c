/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *fa, *fb, *fout;
   int va, vb, oka, okb, n;

   fa = fopen("a.txt", "r");
   fb = fopen("b.txt", "r");
   fout = fopen("fusione.txt", "w");
   if (fa == NULL || fb == NULL || fout == NULL)
   {
      printf("impossibile aprire i file\n");
      if (fa != NULL) fclose(fa);
      if (fb != NULL) fclose(fb);
      if (fout != NULL) fclose(fout);
      return 1;
   }
   /* stato: va (vb) e' il primo valore di a.txt (b.txt) non ancora scritto,
      oka (okb) dice se esiste */
   oka = fscanf(fa, "%d", &va) == 1;
   okb = fscanf(fb, "%d", &vb) == 1;
   n = 0;
   while (oka && okb)
   {
      if (va <= vb)
      {
         fprintf(fout, "%d\n", va);
         oka = fscanf(fa, "%d", &va) == 1;
      }
      else
      {
         fprintf(fout, "%d\n", vb);
         okb = fscanf(fb, "%d", &vb) == 1;
      }
      n++;
   }
   while (oka)                      /* al piu' uno dei due cicli fa qualcosa */
   {
      fprintf(fout, "%d\n", va);
      oka = fscanf(fa, "%d", &va) == 1;
      n++;
   }
   while (okb)
   {
      fprintf(fout, "%d\n", vb);
      okb = fscanf(fb, "%d", &vb) == 1;
      n++;
   }
   fclose(fa);
   fclose(fb);
   fclose(fout);
   printf("scritti %d\n", n);
   return 0;
}
/*@end*/
