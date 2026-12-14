/*@snip main*/
#include <stdio.h>
#include <string.h>

typedef struct {
   char nome[20];
   int qta;
} Articolo;

int main()
{
   FILE *f;
   Articolo a;
   char nome[20];
   int delta, trovato;

   scanf("%19s %d", nome, &delta);
   f = fopen("magazzino.bin", "rb+");   /* leggere e riscrivere, senza svuotare */
   if (f == NULL)
   {
      printf("impossibile aprire magazzino.bin\n");
      return 1;
   }
   trovato = 0;
   while (!trovato && fread(&a, sizeof(Articolo), 1, f) == 1)
      if (strcmp(a.nome, nome) == 0)
      {
         trovato = 1;
         a.qta = a.qta + delta;
         fseek(f, -(long) sizeof(Articolo), SEEK_CUR);   /* torno all'inizio del record */
         fwrite(&a, sizeof(Articolo), 1, f);
         printf("%s: %d\n", a.nome, a.qta);
      }
   if (!trovato)
      printf("%s non trovato\n", nome);

   rewind(f);                       /* riposiziona all'inizio: obbligatorio tra scrittura e lettura */
   while (fread(&a, sizeof(Articolo), 1, f) == 1)
      printf("%s %d\n", a.nome, a.qta);
   fclose(f);
   return 0;
}
/*@end*/
