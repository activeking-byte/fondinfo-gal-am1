/* Capitolo stringhe */
#include <stdio.h>
#include <string.h>
#define DIM 100

/*@snip lunghezza*/
/* Lunghezza di una stringa: indice del primo '\0' (al massimo DIM-1) */
int Lunghezza(char S[])
{
   int i;
   i = 0;
   while (i < DIM - 1 && S[i] != '\0')
      i++;
   return i;
}
/*@end*/

/*@snip cercaparola*/
/* Ricerca di Parola in Testo: restituisce la posizione o -1.
   cont = lunghezza del tentativo corrente, inizio = dove e' cominciato */
int CercaParola(char Testo[], char Parola[])
{
   int i, cont, inizio;

   i = 0;
   cont = 0;
   inizio = 0;
   while (Testo[i] != '\0' && Parola[cont] != '\0')
   {
      if (cont == 0)
         inizio = i;                /* comincia un nuovo tentativo */
      if (Testo[i] == Parola[cont])
      {
         cont++;                    /* il tentativo prosegue */
         i++;
      }
      else
      {
         cont = 0;                  /* tentativo fallito: si riparte */
         i = inizio + 1;            /* dal carattere dopo il suo inizio */
      }
   }
   if (Parola[cont] == '\0')
      return inizio;
   return -1;
}
/*@end*/

/*@snip inverti*/
/* Inversione "in loco" di una stringa con due indici convergenti */
void InvertiStringa(char S[])
{
   int i, j;
   char temp;

   j = 0;
   while (S[j] != '\0')
      j++;
   j--;                 /* j sull'ultimo carattere utile */
   i = 0;
   while (i < j)
   {
      temp = S[i];
      S[i] = S[j];
      S[j] = temp;
      i++;
      j--;
   }
}
/*@end*/

/*@snip palindroma*/
/* 1 se S e' palindroma, 0 altrimenti */
int Palindroma(char S[])
{
   int i, j;

   j = 0;
   while (S[j] != '\0')
      j++;
   j--;
   i = 0;
   while (i < j && S[i] == S[j])
   {
      i++;
      j--;
   }
   return i >= j;   /* i e j si sono incontrati (o incrociati) senza differenze */
}
/*@end*/

/*@snip nonconsecutiva*/
/* 2.7 Quante volte i caratteri di Parola appaiono in Testo nello stesso
   ordine, anche non consecutivamente: "treno" in
   "tratreorenonpartiresenonintreno" appare 3 volte */
int ContaFrammentata(char Testo[], char Parola[])
{
   int i, n, cont;   /* n: caratteri iniziali di Parola gia' "trovati" */

   n = 0;
   cont = 0;
   for (i = 0; Testo[i] != '\0'; i++)
      if (Testo[i] == Parola[n])      /* e' il prossimo carattere atteso? */
      {
         n++;
         if (Parola[n] == '\0')       /* parola completata */
         {
            cont++;
            n = 0;                    /* si ricomincia dall'inizio di Parola */
         }
      }
      /* altrimenti n resta invariato: non c'e' vincolo di consecutivita' */
   return cont;
}
/*@end*/

/*@snip comune*/
/* Piu' lunga sequenza di caratteri consecutivi comune a due testi.
   Per ogni coppia di posizioni di partenza (i in T1, j in T2) si misura
   quanto si estende la coincidenza e si conserva la piu' lunga. */
void PiuLungaComune(char T1[], char T2[], char S[])
{
   int i, j, k, lmax, imax;

   lmax = 0;
   imax = 0;
   for (i = 0; T1[i] != '\0'; i++)
      for (j = 0; T2[j] != '\0'; j++)
      {
         k = 0;
         while (T1[i + k] != '\0' && T1[i + k] == T2[j + k])
            k++;        /* se T2 finisce, T2[j+k] e' '\0' e differisce */
         if (k > lmax)
         {
            lmax = k;
            imax = i;
         }
      }
   for (k = 0; k < lmax; k++)     /* copia del risultato, con terminatore */
      S[k] = T1[imax + k];
   S[lmax] = '\0';
}
/*@end*/

/*@snip libreria*/
/* Le funzioni di <string.h> rifatte a mano: il modo migliore per capirle */
int MiaStrlen(char s[])
{
   int i = 0;
   while (s[i] != '\0')
      i++;
   return i;
}

void MiaStrcpy(char dest[], char src[])   /* dest deve essere abbastanza grande */
{
   int i = 0;
   while (src[i] != '\0')
   {
      dest[i] = src[i];
      i++;
   }
   dest[i] = '\0';                          /* il terminatore va copiato! */
}

int MiaStrcmp(char a[], char b[])         /* <0, 0, >0 come strcmp */
{
   int i = 0;
   while (a[i] != '\0' && a[i] == b[i])
      i++;
   return a[i] - b[i];
}

void MiaStrcat(char dest[], char src[])   /* accoda src a dest */
{
   MiaStrcpy(dest + MiaStrlen(dest), src);
}
/*@end*/

int main(void)
{
   char Testo[DIM] = "chitroppoinaltovacadesoventeprecipitevolissimevolmente";
   char P[DIM], Q[DIM], R[DIM];
   int scelta;

   scanf("%d", &scelta);
   switch (scelta)
   {
      case 1: scanf("%99s", P); printf("%d %d\n", Lunghezza(P), (int) strlen(P)); break;
      case 2: scanf("%99s", P); printf("%d\n", CercaParola(Testo, P)); break;
      case 3: scanf("%99s", P); InvertiStringa(P); printf("%s\n", P); break;
      case 4: scanf("%99s", P); printf("%d\n", Palindroma(P)); break;
      case 5: printf("%d\n", ContaFrammentata("tratreorenonpartiresenonintreno", "treno")); break;
      case 6: scanf("%99s%99s", P, Q); PiuLungaComune(P, Q, R); printf("[%s]\n", R); break;
      case 7:
         scanf("%49s%49s", P, Q);
         printf("%d %d | ", MiaStrcmp(P, Q) > 0, strcmp(P, Q) > 0);
         printf("%d %d | ", MiaStrcmp(P, Q) < 0, strcmp(P, Q) < 0);
         MiaStrcpy(R, P); MiaStrcat(R, Q); printf("%s %d\n", R, MiaStrlen(R));
         break;
   }
   return 0;
}
