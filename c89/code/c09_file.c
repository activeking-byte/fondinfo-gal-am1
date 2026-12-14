/* Capitolo file e argomenti da riga di comando */
#include <stdio.h>
#include <string.h>

/*@snip imballi*/
/* Tema d'esame: classificazione di imballi da file binario */
typedef struct {
   char Descrizione[20];
   float Peso;
} Imballo;

int ClassificaImballi(float Soglia)
{
   FILE *fin, *fpes, *flegg, *frap;
   Imballo im;
   int letti;

   fin = fopen("Input", "rb");
   if (fin == NULL)
      return EOF;                       /* richiesto dal testo */
   fpes = fopen("Pesanti", "wb");
   flegg = fopen("Leggeri", "wb");
   frap = fopen("Rapporto.txt", "w");

   letti = 0;
   while (fread(&im, sizeof(Imballo), 1, fin) == 1)   /* 1 = un dato letto */
   {
      letti++;
      if (im.Peso > Soglia)
         fwrite(&im, sizeof(Imballo), 1, fpes);
      else
         fwrite(&im, sizeof(Imballo), 1, flegg);
      fprintf(frap, "[ %s, %f ]\n", im.Descrizione, im.Peso);
   }
   fclose(fin);
   fclose(fpes);
   fclose(flegg);
   fclose(frap);
   return letti;
}
/*@end*/

/*@snip creainput*/
/* Creazione del file di prova (non richiesta dal tema) */
void CreaInput(void)
{
   FILE *f;
   Imballo im;
   int i;
   float pesi[5] = {2.0f, 0.5f, 3.0f, 1.0f, 7.25f};

   f = fopen("Input", "wb");
   for (i = 0; i < 5; i++)
   {
      sprintf(im.Descrizione, "pacco%d", i);
      im.Peso = pesi[i];
      fwrite(&im, sizeof(Imballo), 1, f);
   }
   fclose(f);
}
/*@end*/

/*@snip accessodiretto*/
/* Accesso diretto: legge il k-esimo Imballo (k da 0) senza leggere i precedenti */
int LeggiK(char nome[], int k, Imballo *pim)
{
   FILE *f;
   int ok;
   f = fopen(nome, "rb");
   if (f == NULL)
      return 0;
   fseek(f, (long) k * sizeof(Imballo), SEEK_SET);   /* sposta l'indicatore */
   ok = fread(pim, sizeof(Imballo), 1, f) == 1;
   fclose(f);
   return ok;
}

/* Numero di record: dimensione del file / dimensione del record */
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
/*@end*/

/*@snip testo*/
/* File di testo: righe, parole e caratteri (come il comando wc) */
void ContaTesto(char nome[])
{
   FILE *f;
   int c, righe, parole, caratteri, inParola;

   f = fopen(nome, "r");
   if (f == NULL)
   {
      printf("impossibile aprire %s\n", nome);
      return;
   }
   righe = parole = caratteri = 0;
   inParola = 0;
   while ((c = fgetc(f)) != EOF)      /* c e' int: deve poter valere EOF */
   {
      caratteri++;
      if (c == '\n')
         righe++;
      if (c == ' ' || c == '\n' || c == '\t')
         inParola = 0;
      else if (!inParola)             /* inizio di una nuova parola */
      {
         inParola = 1;
         parole++;
      }
   }
   fclose(f);
   printf("%d %d %d\n", righe, parole, caratteri);
}
/*@end*/

/*@snip fscanf*/
/* File di testo di numeri: media dei valori.
   fscanf restituisce quanti campi ha convertito: il ciclo si ferma
   alla fine del file (EOF) o al primo dato malformato. */
void Media(char nome[])
{
   FILE *f;
   float x, somma;
   int n;

   f = fopen(nome, "r");
   if (f == NULL)
      return;
   somma = 0.0;
   n = 0;
   while (fscanf(f, "%f", &x) == 1)
   {
      somma = somma + x;
      n++;
   }
   fclose(f);
   if (n > 0)
      printf("media di %d valori: %.2f\n", n, somma / n);
}
/*@end*/

/*@snip righe*/
/* Copia le righe che contengono una parola in un altro file */
void Filtra(char sorg[], char dest[], char parola[])
{
   FILE *fs, *fd;
   char riga[200];

   fs = fopen(sorg, "r");
   if (fs == NULL)
      return;
   fd = fopen(dest, "w");
   while (fgets(riga, 200, fs) != NULL)   /* fgets conserva il '\n' */
      if (strstr(riga, parola) != NULL)
         fputs(riga, fd);
   fclose(fs);
   fclose(fd);
}
/*@end*/

/*@snip argv*/
/* Uso: ./programma file1 file2 ...   argv[0] e' il nome del programma */
int main(int argc, char *argv[])
{
   int i;
   Imballo im;

   if (argc < 2)
   {
      printf("uso: %s file_di_testo...\n", argv[0]);
      return 1;
   }
   for (i = 1; i < argc; i++)
      ContaTesto(argv[i]);
/*@end*/

   CreaInput();
   printf("letti %d\n", ClassificaImballi(1.0f));
   printf("pesanti %ld leggeri %ld\n", NumRecord("Pesanti"), NumRecord("Leggeri"));
   if (LeggiK("Input", 4, &im))
      printf("record 4: %s %.2f\n", im.Descrizione, im.Peso);
   Media("numeri.txt");
   Filtra("prova.txt", "filtrato.txt", "gatto");
   return 0;
}
