/* Eserciziario finale: esercizi nuovi in stile tema d'esame */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*@snip e1*/
/* E1. Legge interi fino al terminatore 0 e stampa la lunghezza della
   piu' lunga corsa di valori uguali consecutivi. */
void CorsaPiuLunga(void)
{
   int n, prec, lcorr, lmax;

   lmax = 0;
   lcorr = 0;
   prec = 0;                       /* nessun dato valido vale 0 */
   scanf("%d", &n);
   while (n != 0)
   {
      if (n == prec)
         lcorr++;                  /* la corsa attiva si allunga */
      else
         lcorr = 1;                /* nuova corsa che parte da n */
      if (lcorr > lmax)
         lmax = lcorr;
      prec = n;
      scanf("%d", &n);
   }
   printf("%d\n", lmax);
}
/*@end*/

/*@snip e2*/
/* E2. 1 se V e' una "montagna": strettamente crescente fino al picco,
   poi strettamente decrescente (salita e discesa entrambe non vuote). */
int Montagna(int V[], int n)
{
   int i;

   i = 0;
   while (i + 1 < n && V[i] < V[i + 1])    /* salita */
      i++;
   if (i == 0 || i == n - 1)
      return 0;                            /* manca la salita o la discesa */
   while (i + 1 < n && V[i] > V[i + 1])    /* discesa */
      i++;
   return i == n - 1;                      /* arrivati in fondo scendendo? */
}
/*@end*/

/*@snip e3*/
/* E3. Conta le parole palindrome di una frase (parole separate da spazi) */
int ParolePalindrome(char F[])
{
   int i, inizio, fine, a, b, cont;

   cont = 0;
   i = 0;
   while (F[i] != '\0')
   {
      while (F[i] == ' ')
         i++;
      if (F[i] != '\0')
      {
         inizio = i;                       /* delimita la parola [inizio, fine] */
         while (F[i] != ' ' && F[i] != '\0')
            i++;
         fine = i - 1;
         a = inizio;
         b = fine;
         while (a < b && F[a] == F[b])
         {
            a++;
            b--;
         }
         if (a >= b)
            cont++;
      }
   }
   return cont;
}
/*@end*/

/*@snip e4*/
/* E4. Cifrario di Cesare sulle minuscole, chiave k anche negativa */
void Cesare(char S[], int k)
{
   int i;
   k = ((k % 26) + 26) % 26;               /* chiave ricondotta a 0..25 */
   for (i = 0; S[i] != '\0'; i++)
      if (S[i] >= 'a' && S[i] <= 'z')
         S[i] = 'a' + (S[i] - 'a' + k) % 26;
}
/*@end*/

/*@snip e5*/
/* E5. Punti di sella: M[i][j] minimo della sua riga e massimo della sua
   colonna. Stampa le posizioni e restituisce quanti sono. */
#define R 3
#define C 4
int PuntiSella(int M[][C])
{
   int i, j, k, ok, cont;

   cont = 0;
   for (i = 0; i < R; i++)
      for (j = 0; j < C; j++)
      {
         ok = 1;
         for (k = 0; k < C && ok; k++)     /* minimo della riga i? */
            if (M[i][k] < M[i][j])
               ok = 0;
         for (k = 0; k < R && ok; k++)     /* massimo della colonna j? */
            if (M[k][j] > M[i][j])
               ok = 0;
         if (ok)
         {
            printf("sella in (%d,%d) = %d\n", i, j, M[i][j]);
            cont++;
         }
      }
   return cont;
}
/*@end*/

/*@snip e6*/
/* E6. Quadrato magico: righe, colonne e due diagonali con la stessa somma */
#define Q 3
int Magico(int M[][Q])
{
   int i, j, rif, sr, sc, d1, d2;

   rif = 0;
   for (j = 0; j < Q; j++)
      rif = rif + M[0][j];                 /* somma di riferimento */
   d1 = 0;
   d2 = 0;
   for (i = 0; i < Q; i++)
   {
      sr = 0;
      sc = 0;
      for (j = 0; j < Q; j++)
      {
         sr = sr + M[i][j];
         sc = sc + M[j][i];                /* colonna i */
      }
      if (sr != rif || sc != rif)
         return 0;
      d1 = d1 + M[i][i];
      d2 = d2 + M[i][Q - 1 - i];
   }
   return d1 == rif && d2 == rif;
}
/*@end*/

/*@snip e7*/
/* E7. Lista sequenziale di studenti: estrazione di chi supera la media
   e ordinamento per voto decrescente (insertion sort). */
#define MAXS 50
typedef struct {
   char nome[20];
   float voto;
} Studente;
typedef struct {
   int N;
   Studente S[MAXS];
} Classe;

Classe SopraMedia(Classe c)
{
   Classe ris;
   float media;
   int i;

   ris.N = 0;
   if (c.N == 0)
      return ris;
   media = 0.0;
   for (i = 0; i < c.N; i++)
      media = media + c.S[i].voto;
   media = media / c.N;
   for (i = 0; i < c.N; i++)
      if (c.S[i].voto > media)
      {
         ris.S[ris.N] = c.S[i];            /* le struct si possono assegnare */
         ris.N++;
      }
   return ris;
}

void OrdinaPerVoto(Classe *pc)
{
   int i, j;
   Studente x;

   for (i = 1; i < pc->N; i++)
   {
      x = pc->S[i];                        /* elemento da inserire */
      j = i - 1;
      while (j >= 0 && pc->S[j].voto < x.voto)
      {
         pc->S[j + 1] = pc->S[j];          /* sposta a destra */
         j--;
      }
      pc->S[j + 1] = x;
   }
}
/*@end*/

/*@snip e8*/
/* E8. Ordinamento per selezione: a ogni passo si porta il minimo della
   parte non ordinata in posizione i. */
void SelectionSort(int V[], int n)
{
   int i, j, imin, t;
   for (i = 0; i < n - 1; i++)
   {
      imin = i;
      for (j = i + 1; j < n; j++)
         if (V[j] < V[imin])
            imin = j;
      t = V[i];
      V[i] = V[imin];
      V[imin] = t;
   }
}

/* Bubble sort con arresto anticipato: se un passaggio non scambia nulla
   l'array e' gia' ordinato */
void BubbleSort(int V[], int n)
{
   int i, scambi, t;
   do
   {
      scambi = 0;
      for (i = 0; i < n - 1; i++)
         if (V[i] > V[i + 1])
         {
            t = V[i];
            V[i] = V[i + 1];
            V[i + 1] = t;
            scambi = 1;
         }
      n--;                    /* l'ultimo e' gia' al suo posto */
   } while (scambi);
}
/*@end*/

/*@snip e9*/
/* E9. Ricorsione su stringhe, numeri e array */
int ContaCar(char S[], char c)
{
   if (S[0] == '\0')
      return 0;
   return (S[0] == c) + ContaCar(S + 1, c);
}

int SommaCifre(int n)          /* n >= 0 */
{
   if (n < 10)
      return n;
   return n % 10 + SommaCifre(n / 10);
}

int OrdinatoRic(int V[], int n)
{
   if (n <= 1)
      return 1;
   return V[0] <= V[1] && OrdinatoRic(V + 1, n - 1);
}
/*@end*/

/*@snip e10*/
/* E10. Liste dinamiche: copia selettiva e inserimento dopo i negativi */
typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;
typedef ElemLista *ListaDiElem;

/* nuova lista con i soli elementi pari, nello stesso ordine;
   l'originale non viene toccata */
ListaDiElem CopiaPari(ListaDiElem L)
{
   ElemLista *nuovo;
   if (L == NULL)
      return NULL;
   if (L->info % 2 != 0)
      return CopiaPari(L->prox);
   nuovo = malloc(sizeof(ElemLista));
   if (nuovo == NULL)
      return NULL;
   nuovo->info = L->info;
   nuovo->prox = CopiaPari(L->prox);
   return nuovo;
}

/* dopo ogni nodo negativo inserisce un nodo che vale 0 */
void ZeroDopoNegativi(ListaDiElem L)
{
   ElemLista *nuovo;
   while (L != NULL)
   {
      if (L->info < 0)
      {
         nuovo = malloc(sizeof(ElemLista));
         if (nuovo == NULL)
            return;
         nuovo->info = 0;
         nuovo->prox = L->prox;
         L->prox = nuovo;
         L = nuovo->prox;      /* salta il nodo appena inserito */
      }
      else
         L = L->prox;
   }
}
/*@end*/

/*@snip e11*/
/* E11. Da file di testo a lista ordinata a file binario */
ListaDiElem InsOrd(ListaDiElem L, int x)
{
   ElemLista *n;
   if (L == NULL || x < L->info)
   {
      n = malloc(sizeof(ElemLista));
      if (n == NULL)
         return L;
      n->info = x;
      n->prox = L;
      return n;
   }
   L->prox = InsOrd(L->prox, x);
   return L;
}

int TestoInBinario(char ftesto[], char fbin[])
{
   FILE *ft, *fb;
   ListaDiElem L = NULL;
   ElemLista *p;
   int x, n;

   ft = fopen(ftesto, "r");
   if (ft == NULL)
      return -1;
   while (fscanf(ft, "%d", &x) == 1)
      L = InsOrd(L, x);
   fclose(ft);
   fb = fopen(fbin, "wb");
   if (fb == NULL)
      return -1;
   n = 0;
   while (L != NULL)                /* scrive e intanto dealloca */
   {
      fwrite(&L->info, sizeof(int), 1, fb);
      n++;
      p = L;
      L = L->prox;
      free(p);
   }
   fclose(fb);
   return n;
}
/*@end*/

/*@snip e12*/
/* E12. Cosa stampa? (risolvere a mano prima di eseguire) */
int F(int *p, int n)
{
   if (n == 0)
      return *p;
   *p = *p + n;
   return F(p, n - 1) + n;
}

void CosaStampa(void)
{
   int a = 1, v[5] = {1, 2, 3, 4, 5};
   int *q = v + 1;
   int r;

   r = F(&a, 3);
   printf("%d %d\n", a, r);
   *(q + 2) = *q * 10;
   q++;
   printf("%d %d %d\n", *q, q[1], q[-2]);
}
/*@end*/

void StampaL(ListaDiElem L)
{
   while (L != NULL) { printf("%d ", L->info); L = L->prox; }
   printf("\n");
}

int main(void)
{
   int scelta, i;
   int m1[6] = {1, 3, 7, 5, 2, 0}, m2[4] = {1, 2, 3, 4}, m3[5] = {1, 3, 3, 2, 1};
   char fr[] = "anna va a ingegneria con otto amici radar";
   char cs[] = "zebra, ciao!";
   int M[R][C] = {{5, 3, 6, 4}, {9, 8, 10, 8}, {1, 2, 0, 7}};
   int MG[Q][Q] = {{2, 7, 6}, {9, 5, 1}, {4, 3, 8}};
   int V[7] = {5, -1, 9, 3, 3, 0, 2}, W[7];
   Classe c;
   ListaDiElem L = NULL, P;
   FILE *f;
   int x;

   scanf("%d", &scelta);
   if (scelta == 1) { CorsaPiuLunga(); return 0; }

   printf("%d %d %d\n", Montagna(m1, 6), Montagna(m2, 4), Montagna(m3, 5));
   printf("%d\n", ParolePalindrome(fr));
   Cesare(cs, 3); printf("%s ", cs); Cesare(cs, -3); printf("%s\n", cs);
   printf("%d\n", PuntiSella(M));
   printf("%d ", Magico(MG)); MG[0][0] = 3; printf("%d\n", Magico(MG));

   c.N = 4;
   strcpy(c.S[0].nome, "Anna");  c.S[0].voto = 24;
   strcpy(c.S[1].nome, "Bruno"); c.S[1].voto = 30;
   strcpy(c.S[2].nome, "Carla"); c.S[2].voto = 18;
   strcpy(c.S[3].nome, "Dario"); c.S[3].voto = 27;
   c = SopraMedia(c);
   OrdinaPerVoto(&c);
   for (i = 0; i < c.N; i++) printf("%s %.0f  ", c.S[i].nome, c.S[i].voto);
   printf("\n");

   for (i = 0; i < 7; i++) W[i] = V[i];
   SelectionSort(V, 7); BubbleSort(W, 7);
   for (i = 0; i < 7; i++) printf("%d ", V[i]);
   for (i = 0; i < 7; i++) printf("%d ", W[i]);
   printf("\n");

   printf("%d %d %d %d\n", ContaCar("ingegneria", 'g'), SommaCifre(98765), OrdinatoRic(V, 7), OrdinatoRic(m1, 6));

   for (i = 6; i >= 0; i--) L = InsOrd(L, m1[i % 6] - 3);
   StampaL(L);
   P = CopiaPari(L);
   StampaL(P);
   while (P != NULL) { ElemLista *t = P; P = P->prox; free(t); }
   ZeroDopoNegativi(L);
   StampaL(L);
   while (L != NULL) { P = L; L = L->prox; free(P); }
   P = CopiaPari(NULL);

   f = fopen("/tmp/num.txt", "w"); fprintf(f, "7 -2 15\n4 4 0\n"); fclose(f);
   printf("%d: ", TestoInBinario("/tmp/num.txt", "/tmp/num.bin"));
   f = fopen("/tmp/num.bin", "rb");
   while (fread(&x, sizeof(int), 1, f) == 1) printf("%d ", x);
   fclose(f);
   printf("\n");
   CosaStampa();
   return 0;
}
