/*@snip main*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
   char cognome[20];
   int tempo;
} Gara;

int main()
{
   FILE *f;
   Gara *V, t;
   char cognome[20];
   int tempo, n, i, j, m;

   f = fopen("gara.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire gara.txt\n");
      return 1;
   }
   /* primo passaggio: si contano i concorrenti */
   n = 0;
   while (fscanf(f, "%19s %d", cognome, &tempo) == 2)
      n++;
   if (n == 0)
   {
      printf("nessun concorrente\n");
      fclose(f);
      return 0;
   }
   V = malloc(n * sizeof(Gara));
   if (V == NULL)
   {
      fclose(f);
      return 1;
   }
   /* secondo passaggio: si riparte dall'inizio e si riempie il vettore */
   rewind(f);
   for (i = 0; i < n; i++)
      fscanf(f, "%19s %d", V[i].cognome, &V[i].tempo);
   fclose(f);
   /* ordinamento per selezione: tempo crescente, a parità cognome */
   for (i = 0; i < n - 1; i++)
   {
      m = i;
      for (j = i + 1; j < n; j++)
         if (V[j].tempo < V[m].tempo ||
             (V[j].tempo == V[m].tempo && strcmp(V[j].cognome, V[m].cognome) < 0))
            m = j;
      t = V[i];
      V[i] = V[m];
      V[m] = t;
   }
   for (i = 0; i < n; i++)
      printf("%d. %s %d (+%d)\n", i + 1, V[i].cognome, V[i].tempo, V[i].tempo - V[0].tempo);
   free(V);
   return 0;
}
/*@end*/
