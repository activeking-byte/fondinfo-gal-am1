/*@snip main*/
#include <stdio.h>

typedef struct {
   char Descrizione[20];
   float Peso;
} Imballo;

/* Il tema d'esame: classifica gli imballi di Input */
int ClassificaImballi(float Soglia)
{
   FILE *fin, *fpes, *flegg, *frap;
   Imballo im;
   int letti;

   fin = fopen("Input", "rb");
   if (fin == NULL)
      return EOF;                   /* richiesto dal testo */
   fpes = fopen("Pesanti", "wb");
   flegg = fopen("Leggeri", "wb");
   frap = fopen("Rapporto.txt", "w");
   if (fpes == NULL || flegg == NULL || frap == NULL)
   {
      fclose(fin);
      if (fpes != NULL) fclose(fpes);
      if (flegg != NULL) fclose(flegg);
      if (frap != NULL) fclose(frap);
      return EOF;
   }
   letti = 0;
   while (fread(&im, sizeof(Imballo), 1, fin) == 1)       /* come in 1.5 */
   {
      letti++;
      if (im.Peso > Soglia)
         fwrite(&im, sizeof(Imballo), 1, fpes);
      else
         fwrite(&im, sizeof(Imballo), 1, flegg);
      fprintf(frap, "[ %s, %.2f ]\n", im.Descrizione, im.Peso);
   }
   fclose(fin);
   fclose(fpes);
   fclose(flegg);
   fclose(frap);
   return letti;
}

/* Da testo a binario, come in 3.1: restituisce 0 se imballi.txt manca */
int CreaInput(void)
{
   FILE *ft, *fb;
   Imballo im;

   ft = fopen("imballi.txt", "r");
   if (ft == NULL)
      return 0;
   fb = fopen("Input", "wb");
   if (fb == NULL)
   {
      fclose(ft);
      return 0;
   }
   while (fscanf(ft, "%19s %f", im.Descrizione, &im.Peso) == 2)
      fwrite(&im, sizeof(Imballo), 1, fb);
   fclose(ft);
   fclose(fb);
   return 1;
}

/* Numero di record di un file binario, come in 2.3: -1 se non si apre */
long NumRecord(char nome[])
{
   FILE *f;
   long n;

   f = fopen(nome, "rb");
   if (f == NULL)
      return -1;
   fseek(f, 0, SEEK_END);
   n = ftell(f) / (long) sizeof(Imballo);
   fclose(f);
   return n;
}

int main()
{
   float soglia;
   int letti;

   if (!CreaInput())
   {
      printf("impossibile aprire imballi.txt\n");
      return 1;
   }
   scanf("%f", &soglia);
   letti = ClassificaImballi(soglia);
   if (letti == EOF)
   {
      printf("Input non disponibile\n");
      return 1;
   }
   printf("letti %d\n", letti);
   printf("pesanti %ld, leggeri %ld\n", NumRecord("Pesanti"), NumRecord("Leggeri"));
   return 0;
}
/*@end*/
