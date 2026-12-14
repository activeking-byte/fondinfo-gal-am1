/*@snip main*/
#include <stdio.h>

typedef struct {
   char nome[20];
   int qta;
} Articolo;

int main()
{
   FILE *ft, *fb;
   Articolo a;
   int n;

   ft = fopen("magazzino.txt", "r");
   if (ft == NULL)
   {
      printf("impossibile aprire magazzino.txt\n");
      return 1;
   }
   fb = fopen("magazzino.bin", "wb");
   if (fb == NULL)
   {
      printf("impossibile creare magazzino.bin\n");
      fclose(ft);
      return 1;
   }
   n = 0;
   while (fscanf(ft, "%19s %d", a.nome, &a.qta) == 2)   /* riempio la struct dal testo */
   {
      fwrite(&a, sizeof(Articolo), 1, fb);             /* e la scrivo tutta in binario */
      n++;
   }
   fclose(ft);
   fclose(fb);
   printf("registrati %d\n", n);

   fb = fopen("magazzino.bin", "rb");                  /* controllo: rileggo il binario */
   if (fb == NULL)
   {
      printf("impossibile aprire magazzino.bin\n");
      return 1;
   }
   while (fread(&a, sizeof(Articolo), 1, fb) == 1)
      printf("%s %d\n", a.nome, a.qta);
   fclose(fb);
   return 0;
}
/*@end*/
