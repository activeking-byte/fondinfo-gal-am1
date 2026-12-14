/*@snip main*/
#include <stdio.h>

typedef struct {
   char nome[20];
   int matricola;
   float media;
} Studente;

int main()
{
   FILE *f;
   Studente s;
   long n;
   int k;

   f = fopen("studenti.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire studenti.bin\n");
      return 1;
   }
   fseek(f, 0, SEEK_END);                        /* vado alla fine... */
   n = ftell(f) / (long) sizeof(Studente);       /* ...e leggo a quanti byte sono */
   printf("record nel file: %ld\n", n);

   scanf("%d", &k);
   if (k < 0 || k >= n)
      printf("il record %d non esiste\n", k);
   else
   {
      fseek(f, (long) k * sizeof(Studente), SEEK_SET);   /* salto i primi k record */
      fread(&s, sizeof(Studente), 1, f);
      printf("record %d: %s %d %.2f\n", k, s.nome, s.matricola, s.media);
   }
   fclose(f);
   return 0;
}
/*@end*/
