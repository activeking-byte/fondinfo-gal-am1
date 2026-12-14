/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
   int matricola, voto;
} Studente;

int main(void)
{
   Studente *S;
   int n, i, somma, stampati;
   scanf("%d", &n);
   S = malloc(n * sizeof(Studente));   /* n struct consecutive */
   if (S == NULL)
      return 0;
   somma = 0;
   for (i = 0; i < n; i++)
   {
      scanf("%d %d", &S[i].matricola, &S[i].voto);
      somma = somma + S[i].voto;
   }
   stampati = 0;
   for (i = 0; i < n; i++)
      if (S[i].voto * n > somma)       /* voto > somma / n, senza divisione */
      {
         printf("%d\n", S[i].matricola);
         stampati++;
      }
   if (stampati == 0)
      printf("nessuno\n");
   free(S);
   return 0;
}
/*@end*/
