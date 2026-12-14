/*@snip main*/
#include <stdio.h>

typedef struct {
   char nome[20];
   int voto;
} Studente;

int main()
{
   FILE *f;
   Studente s, migliore;
   int n, somma;

   f = fopen("voti.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire voti.txt\n");
      return 1;
   }
   n = 0;
   somma = 0;
   while (fscanf(f, "%19s %d", s.nome, &s.voto) == 2)
   {
      if (n == 0 || s.voto > migliore.voto)   /* > e non >=: a parita' resta il primo */
         migliore = s;
      n++;
      somma = somma + s.voto;
   }
   fclose(f);
   if (n == 0)
      printf("nessuno studente\n");
   else
   {
      printf("studenti: %d\n", n);
      printf("media: %.2f\n", (float) somma / n);
      printf("migliore: %s (%d)\n", migliore.nome, migliore.voto);
   }
   return 0;
}
/*@end*/
