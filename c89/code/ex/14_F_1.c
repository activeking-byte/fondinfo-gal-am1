#include <stdio.h>
#include <string.h>
#define LP 36          /* 35 caratteri piu' il terminatore */
#define ND 100         /* nel testo d'esame: 100000 */

/*@snip main*/
int Esiste(char P[], char D[][LP], int n)
{
   int i;

   for (i = 0; i < n; i++)
      if (strcmp(P, D[i]) == 0)
         return 1;
   return 0;
}

int Distanza(char P1[], char P2[])
{
   int i, dist;

   dist = 0;
   i = 0;
   while (P1[i] != '\0' && P2[i] != '\0')     /* tratto comune */
   {
      if (P1[i] > P2[i])
         dist = dist + P1[i] - P2[i];
      else
         dist = dist + P2[i] - P1[i];
      i++;
   }
   if (P1[i] != '\0')                         /* P1 piu' lunga */
      while (P1[i] != '\0')
      {
         dist = dist + 26;
         i++;
      }
   else                                       /* P2 piu' lunga, o pari */
      while (P2[i] != '\0')
      {
         dist = dist + 26;
         i++;
      }
   return dist;
}

int Suggerimento(char P[], char D[][LP], int n)
{
   int i, imin, dmin, dcorr;

   imin = 0;
   dmin = Distanza(P, D[0]);
   for (i = 1; i < n; i++)
   {
      dcorr = Distanza(P, D[i]);     /* calcolata una volta sola */
      if (dcorr < dmin)
      {
         dmin = dcorr;
         imin = i;
      }
   }
   return imin;
}
/*@end*/

int main()
{
   char D[ND][LP];
   char P[LP];
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%35s", D[i]);
   scanf("%35s", P);
   while (strcmp(P, ".") != 0)
   {
      if (Esiste(P, D, n))
         printf("%s: ok\n", P);
      else
         printf("%s: %s\n", P, D[Suggerimento(P, D, n)]);
      scanf("%35s", P);
   }
   return 0;
}
