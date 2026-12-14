/* Capitoli puntatori e sottoprogrammi */
#include <stdio.h>
#include <string.h>

/*@snip analisi*/
/* Tema d'esame: che cosa stampa? */
void AnalisiPuntatori(void)
{
   int i;
   int arr[10];
   int *parr[5];      /* array di 5 puntatori a int */

   for (i = 4; i >= 0; i--)
      *(parr + i) = arr + 9 - 2 * i;
   for (i = 0; i < 10; i++)
      arr[i] = 20 + i;
   printf("%d\n", *(*parr - 1));
   for (i = 0; i < 10; i++)
   {
      i++;
      arr[i] = i + arr[i];
   }
   printf("%d\n", *(*(parr + 3) + 1));
}
/*@end*/

/*@snip carriera*/
/* Esercitazione 6: carriera di uno studente. Per ogni esame un puntatore
   indica l'ultimo voto registrato (NULL se nessun appello sostenuto). */
#define INSUFF 0.0
#define LODE 31.0
typedef struct {
   char nome[30];
   float voti[15];        /* voti in ordine cronologico, da voti[0] */
   float *ultimo;         /* &voti[k] dell'ultimo appello, oppure NULL */
} Esame;

/* Si passa l'indirizzo dell'Esame: una COPIA della struct conterrebbe un
   puntatore ultimo che punta ancora dentro l'ORIGINALE (vedi testo) */
void StampaVotiInversi(Esame *pe)
{
   float *p;
   printf("%s:", pe->nome);
   if (pe->ultimo != NULL)
   {
      for (p = pe->ultimo; p >= pe->voti; p--)   /* aritmetica dei puntatori */
      {
         if (*p == INSUFF)
            printf(" insuff.");
         else if (*p == LODE)
            printf(" 30L");
         else
            printf(" %.0f", *p);
      }
   }
   printf("\n");
}
/*@end*/

/*@snip scambia*/
void ScambiaSbagliato(int p, int q)    /* scambia le COPIE: inutile */
{
   int t;
   t = p;
   p = q;
   q = t;
}

void Scambia(int *p, int *q)           /* riceve gli indirizzi */
{
   int t;
   t = *p;
   *p = *q;
   *q = t;
}
/*@end*/

/*@snip sommaarray*/
/* Un array passato come parametro e' l'indirizzo del suo primo elemento:
   le tre intestazioni seguenti sono equivalenti per il compilatore
      double Somma(double a[], int n)
      double Somma(double *a, int n)
      double Somma(double a[50], int n)   (il 50 viene ignorato)
   n dice quanti elementi elaborare. */
double Somma(double a[], int n)
{
   int i;
   double s = 0.0;
   for (i = 0; i < n; i++)
      s = s + a[i];
   return s;
}
/*@end*/

/*@snip matriceparam*/
/* Matrici come parametri: tutte le dimensioni tranne la prima devono
   essere note, perche' servono a calcolare l'indirizzo di M[i][j]:
   &M[i][j] == (int *) M + i * NC + j */
#define NC 4
int SommaDiagonale(int M[][NC], int nrighe)
{
   int i, s = 0;
   for (i = 0; i < nrighe && i < NC; i++)
      s = s + M[i][i];
   return s;
}
/*@end*/

/*@snip minmax*/
/* Piu' risultati: si restituisce un valore e si scrivono gli altri
   attraverso parametri puntatore */
int MinMax(int V[], int n, int *pmin, int *pmax)
{
   int i;
   if (n <= 0)
      return 0;                  /* nessun risultato valido */
   *pmin = V[0];
   *pmax = V[0];
   for (i = 1; i < n; i++)
   {
      if (V[i] < *pmin) *pmin = V[i];
      if (V[i] > *pmax) *pmax = V[i];
   }
   return 1;
}
/*@end*/

/*@snip dizionario*/
/* Tema d'esame: correttore ortografico */
#define LP 35
#define ND 6          /* nel testo d'esame: 100000 */
typedef char TipoParola[LP];
typedef TipoParola Dizionario[ND];

/* prototipi (parte a) */
int Esiste(TipoParola p, Dizionario d);
int Distanza(TipoParola p1, TipoParola p2);
int Suggerimento(TipoParola p, Dizionario d);

int Distanza(TipoParola p1, TipoParola p2)
{
   int i, dist;

   dist = 0;
   i = 0;
   while (p1[i] != '\0' && p2[i] != '\0')    /* tratto comune */
   {
      if (p1[i] > p2[i]) dist = dist + p1[i] - p2[i];
      else dist = dist + p2[i] - p1[i];
      i++;
   }
   if (p1[i] != '\0')                         /* p1 piu' lunga */
      while (p1[i] != '\0')
      {
         dist = dist + 26;
         i++;
      }
   else                                       /* p2 piu' lunga, o pari */
      while (p2[i] != '\0')
      {
         dist = dist + 26;
         i++;
      }
   return dist;
}

int Esiste(TipoParola p, Dizionario d)
{
   int i;
   for (i = 0; i < ND; i++)
      if (strcmp(p, d[i]) == 0)
         return 1;
   return 0;
}

int Suggerimento(TipoParola p, Dizionario d)
{
   int i, imin, dmin, dcorr;

   imin = 0;
   dmin = Distanza(p, d[0]);
   for (i = 1; i < ND; i++)
   {
      dcorr = Distanza(p, d[i]);   /* calcolata una volta sola */
      if (dcorr < dmin)
      {
         dmin = dcorr;
         imin = i;
      }
   }
   return imin;
}
/*@end*/

/*@snip statica*/
/* Durata delle variabili: una locale "static" sopravvive tra le chiamate */
int Contatore(void)
{
   static int chiamate = 0;   /* inizializzata una sola volta */
   int locale = 0;            /* ricreata a ogni chiamata */
   chiamate++;
   locale++;
   return chiamate * 10 + locale;
}
/*@end*/

int main(void)
{
   int a = 1, b = 2, mn, mx;
   double D[4] = {1.5, 2.5, 3.0, 4.0};
   int M[3][NC] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
   int V[6] = {4, -2, 9, 0, 9, 3};
   Dizionario d = {"casa", "cane", "tasto", "gatto", "test", "albero"};
   TipoParola w1 = "casa", w2 = "cane", w3 = "test", w4 = "tasto", w5 = "", w6 = "ab", w7 = "gatto", w8 = "gatti";

   AnalisiPuntatori();
   {
      Esame e = {"Analisi 1", {INSUFF, 24, LODE}, NULL};
      StampaVotiInversi(&e);
      e.ultimo = &e.voti[2];
      StampaVotiInversi(&e);
   }
   ScambiaSbagliato(a, b);
   printf("%d %d\n", a, b);
   Scambia(&a, &b);
   printf("%d %d\n", a, b);
   printf("%.1f %.1f\n", Somma(D, 4), Somma(D + 1, 2));
   printf("%d\n", SommaDiagonale(M, 3));
   if (MinMax(V, 6, &mn, &mx)) printf("%d %d\n", mn, mx);
   printf("%d %d %d\n", Distanza(w1, w2), Distanza(w3, w4), Distanza(w5, w6));
   printf("%d %d %s\n", Esiste(w7, d), Esiste(w8, d), d[Suggerimento(w8, d)]);
   printf("%d ", Contatore());
   printf("%d ", Contatore());
   printf("%d\n", Contatore());
   return 0;
}
