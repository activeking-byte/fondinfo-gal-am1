/* Capitolo array */
#include <stdio.h>
#define DIM 10

void Stampa(int V[], int n)
{
   int i;
   for (i = 0; i < n; i++)
      printf("%d ", V[i]);
   printf("\n");
}

/*@snip copiaselettiva*/
/* Copia selettiva degli elementi pari di A in B, "senza buchi" */
void CopiaPari(void)
{
   int A[DIM] = {2, 5, 1, 4, 6, 7, 3, 8, 10, 9};
   int B[DIM] = {0};    /* inizializzazione parziale: tutti a 0 */
   int i, j;            /* i scorre A, j e' la prima posizione libera di B */

   j = 0;
   for (i = 0; i < DIM; i++)
      if (A[i] % 2 == 0)   /* pari: resto 0 */
      {
         B[j] = A[i];
         j++;
      }
   printf("copiati %d elementi: ", j);
   Stampa(B, DIM);
}
/*@end*/

/*@snip grattacieli*/
/* Grattacieli illuminati all'alba (sole a sinistra) e al tramonto */
void Grattacieli(void)
{
   int GR[DIM] = {2, 5, 1, 4, 6, 7, 3, 8, 10, 9};
   int ILL[DIM];
   int i, ombra;   /* ombra: massimo parziale degli edifici gia' visti */

   ombra = 0;
   for (i = 0; i < DIM; i++)          /* alba: da sinistra a destra */
      if (GR[i] > ombra)
      {
         ILL[i] = GR[i];
         ombra = GR[i];
      }
      else
         ILL[i] = 0;
   Stampa(ILL, DIM);

   ombra = 0;
   for (i = DIM - 1; i >= 0; i--)     /* tramonto: da destra a sinistra */
      if (GR[i] > ombra)
      {
         ILL[i] = GR[i];
         ombra = GR[i];
      }
      else
         ILL[i] = 0;
   Stampa(ILL, DIM);
}
/*@end*/

/*@snip ricerca*/
/* Ricerca in un array non ordinato e in uno ordinato (binaria) */
void Ricerche(void)
{
   int V[DIM] = {7, 3, 9, 1, 4, 8, 2, 6, 5, 0};
   int O[DIM] = {1, 3, 4, 8, 11, 15, 20, 21, 30, 42};
   int x, i, inf, sup, med, trovato;

   scanf("%d", &x);

   /* ricerca lineare: il test i < DIM viene PRIMA di V[i] (cortocircuito) */
   i = 0;
   while (i < DIM && V[i] != x)
      i++;
   if (i < DIM)
      printf("lineare: trovato in posizione %d\n", i);
   else
      printf("lineare: assente\n");

   /* ricerca binaria: l'intervallo [inf, sup] contiene x, se x c'e' */
   inf = 0;
   sup = DIM - 1;
   trovato = 0;
   while (inf <= sup && !trovato)
   {
      med = (inf + sup) / 2;
      if (O[med] == x)
         trovato = 1;
      else if (O[med] < x)
         inf = med + 1;    /* x, se c'e', sta a destra di med */
      else
         sup = med - 1;    /* x, se c'e', sta a sinistra di med */
   }
   if (trovato)
      printf("binaria: trovato in posizione %d\n", med);
   else
      printf("binaria: assente\n");
}
/*@end*/

/*@snip fusione*/
/* 2.10 Fusione di due array ordinati in un terzo array ordinato */
#define NA 6
#define NB 4
void Fusione(void)
{
   int A[NA] = {2, 4, 5, 8, 11, 15};
   int B[NB] = {1, 6, 8, 10};
   int C[NA + NB];
   int iA, iB, k;   /* primi elementi da esaminare in A e B; primo libero in C */

   iA = 0;
   iB = 0;
   k = 0;
   while (iA < NA || iB < NB)
   {
      /* si preleva da A se B e' esaurito, oppure se A ha il minore */
      if (iB >= NB || (iA < NA && A[iA] <= B[iB]))
      {
         C[k] = A[iA];
         iA++;
      }
      else
      {
         C[k] = B[iB];
         iB++;
      }
      k++;
   }
   Stampa(C, NA + NB);
}
/*@end*/

/*@snip maxlocarray*/
/* Massimi locali in un array: gli altri elementi vanno azzerati.
   Si scrive il risultato in un secondo array, per non alterare i confronti. */
void MassimiLocaliArray(void)
{
   int A[DIM] = {7, 4, 6, 6, 5, 3, 8, 4, 9, 2};
   int R[DIM];
   int i, sx, dx;   /* esiti dei confronti con il vicino sinistro e destro */

   for (i = 0; i < DIM; i++)
   {
      sx = (i == 0) || (A[i] > A[i - 1]);        /* nessun vicino: ok */
      dx = (i == DIM - 1) || (A[i] > A[i + 1]);
      if (sx && dx)
         R[i] = A[i];
      else
         R[i] = 0;
   }
   Stampa(R, DIM);
}
/*@end*/

/*@snip maxlocinloco*/
/* Versione delle lezioni: modifica "in loco" salvando in prec il valore
   ORIGINALE dell'elemento appena esaminato, prima di azzerarlo */
#define NML 10
void MassimiLocaliInLoco(void)
{
   int A[NML] = {10, 7, 5, 5, 1, 7, 7, 8, 6, 9};
   int prec, i;

   prec = A[0];                          /* primo elemento: un solo vicino */
   if (A[0] <= A[1])
      A[0] = 0;
   for (i = 1; i < NML - 1; i++)         /* elementi intermedi */
   {
      if (A[i] <= prec || A[i] <= A[i + 1])
      {
         prec = A[i];
         A[i] = 0;
      }
      else
         prec = A[i];
   }
   if (A[NML - 1] <= prec)               /* ultimo elemento */
      A[NML - 1] = 0;
   Stampa(A, NML);
}
/*@end*/

/*@snip polinomi*/
/* Somma e prodotto di polinomi: P[i] e' il coefficiente di x^i */
#define GMAX 10
void Polinomi(void)
{
   float A[GMAX + 1], B[GMAX + 1], R[2 * GMAX + 1];
   int gA, gB, gR, i, j;

   scanf("%d", &gA);
   for (i = gA; i >= 0; i--)         /* coefficienti dal grado massimo */
      scanf("%f", &A[i]);
   scanf("%d", &gB);
   for (i = gB; i >= 0; i--)
      scanf("%f", &B[i]);

   /* somma: grado = max(gA, gB); il polinomio "corto" vale 0 in alto */
   gR = (gA > gB) ? gA : gB;
   for (i = 0; i <= gR; i++)
   {
      R[i] = 0.0;
      if (i <= gA) R[i] = R[i] + A[i];
      if (i <= gB) R[i] = R[i] + B[i];
   }
   for (i = gR; i >= 0; i--)
      printf("%.2f ", R[i]);
   printf("\n");

   /* prodotto: grado gA+gB; ogni coppia (i,j) contribuisce a x^(i+j) */
   gR = gA + gB;
   for (i = 0; i <= gR; i++)
      R[i] = 0.0;
   for (i = 0; i <= gA; i++)
      for (j = 0; j <= gB; j++)
         R[i + j] = R[i + j] + A[i] * B[j];
   for (i = gR; i >= 0; i--)
      printf("%.2f ", R[i]);
   printf("\n");
}
/*@end*/

/*@snip crescente*/
/* 2.3 Piu' lunga sottosequenza crescente di elementi consecutivi:
   restituisce l'indice del primo elemento */
int MaxCrescente(int A[], int L)
{
   int pmax, pcorr, Lmax, Lcorr, i;

   pmax = 0;  Lmax = 1;    /* migliore sequenza trovata finora */
   pcorr = 0; Lcorr = 1;   /* sequenza attiva: termina nell'ultimo esaminato */
   for (i = 1; i < L; i++)
   {
      if (A[i] > A[i - 1])
      {
         Lcorr++;
         if (Lcorr > Lmax)
         {
            Lmax = Lcorr;
            pmax = pcorr;
         }
      }
      else
      {
         Lcorr = 1;        /* la sequenza attiva riparte da A[i] */
         pcorr = i;
      }
   }
   return pmax;
}
/*@end*/

/*@snip salti*/
/* 2.4 Salti lungo un array: da pos si salta a pos + S[pos].
   Si registra il percorso in una lista sequenziale e ci si ferma
   se si esce dall'array o se si torna in una posizione gia' visitata. */
#define DIMS 15
typedef struct {
   int N;
   int Seq[DIMS + 1];
} ListaPos;

ListaPos Salti(int S[], int dim)
{
   ListaPos L;
   int pos, ok, i;

   L.N = 0;
   pos = 0;
   ok = 1;
   while (ok)
   {
      pos = pos + S[pos];
      if (pos < 0 || pos >= dim)
         ok = 0;                        /* uscita dall'array */
      for (i = 0; i < L.N && ok; i++)
         if (L.Seq[i] == pos)
            ok = 0;                     /* ciclo: posizione gia' vista */
      L.Seq[L.N] = pos;
      L.N++;
   }
   return L;
}
/*@end*/

int main(void)
{
   int scelta, i;
   int Seq[20] = {1, 0, 3, 4, 5, 2, 7, 8, 9, 10, 11, -12, 13, 14, -15, 16, 17, 18, 19, 15};
   int S1[DIMS] = {2, 4, -1, 9, 5, 1, -2, 6, 18, 2, 22, -4, 27, 2, 30};
   int S2[DIMS] = {2, 4, -1, 9, 5, 1, -2, 6, 18, 2, 22, -7, 27, 2, 30};
   ListaPos L;

   scanf("%d", &scelta);
   switch (scelta)
   {
      case 1: CopiaPari(); break;
      case 2: Grattacieli(); break;
      case 3: Ricerche(); break;
      case 4: Fusione(); break;
      case 5: MassimiLocaliArray(); break;
      case 6: Polinomi(); break;
      case 7: printf("inizio %d\n", MaxCrescente(Seq, 20)); break;
      case 9: MassimiLocaliInLoco(); break;
      case 8:
         L = Salti(S1, DIMS);
         for (i = 0; i < L.N; i++) printf("%d ", L.Seq[i]);
         printf("\n");
         L = Salti(S2, DIMS);
         for (i = 0; i < L.N; i++) printf("%d ", L.Seq[i]);
         printf("\n");
         break;
   }
   return 0;
}
