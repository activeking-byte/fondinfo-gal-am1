/* Capitolo struct e liste sequenziali */
#include <stdio.h>
#define MAXEL 100

/*@snip tipolista*/
typedef struct {
   int N;            /* numero di elementi significativi */
   int Seq[MAXEL];   /* significativi solo Seq[0] .. Seq[N-1] */
} Lista;
/*@end*/

void StampaLista(Lista L)
{
   int i;
   for (i = 0; i < L.N; i++)
      printf("%d ", L.Seq[i]);
   printf("(N=%d)\n", L.N);
}

/*@snip ricercastampa*/
/* Ricerca: posizione della prima occorrenza di val, -1 se assente.
   Si guardano solo le posizioni significative: i < L.N, non i < MAXEL */
int Ricerca(Lista L, int val)
{
   int i;
   i = 0;
   while (i < L.N && L.Seq[i] != val)
      i++;
   if (i < L.N)
      return i;
   return -1;
}

/* Stampa: anche qui il limite e' L.N */
void Stampa(Lista L)
{
   int i;
   for (i = 0; i < L.N; i++)
      printf("%d ", L.Seq[i]);
   printf("\n");
}

/* Svuotamento: basta dire che gli elementi utili sono zero */
void Svuota(Lista *pL)
{
   pL->N = 0;
}
/*@end*/

/*@snip operazioni*/
/* Inserimento in coda: versione "per valore" (restituisce la lista nuova) */
Lista FunzInserisciInCoda(Lista L, int val)
{
   if (L.N < MAXEL)
   {
      L.Seq[L.N] = val;
      L.N++;
   }
   return L;   /* L e' una COPIA: va restituita al chiamante */
}

/* Inserimento in coda: versione "per indirizzo" (modifica l'originale) */
void InserisciInCoda(Lista *pL, int val)
{
   if (pL->N < MAXEL)
   {
      pL->Seq[pL->N] = val;
      pL->N++;
   }
}

/* Inserimento in una lista ordinata in senso crescente:
   si spostano a destra, partendo dall'ULTIMO, gli elementi maggiori di val */
void InserisciInOrdine(Lista *pL, int val)
{
   int i;

   if (pL->N >= MAXEL)
      return;
   i = pL->N - 1;
   while (i >= 0 && pL->Seq[i] > val)
   {
      pL->Seq[i + 1] = pL->Seq[i];
      i--;
   }
   pL->Seq[i + 1] = val;   /* funziona anche se val e' il minimo (i == -1) */
   pL->N++;
}

/* Cancellazione della prima occorrenza di val: si compatta verso sinistra */
void CancellaElemento(Lista *pL, int val)
{
   int i, j;

   i = 0;
   while (i < pL->N && pL->Seq[i] != val)
      i++;
   if (i == pL->N)
      return;                         /* val assente: nulla da fare */
   for (j = i; j < pL->N - 1; j++)
      pL->Seq[j] = pL->Seq[j + 1];
   pL->N--;
}
/*@end*/

/*@snip rlcarray*/
/* Codifica Run-Length di un array di bit in una lista sequenziale.
   Convenzione: la prima corsa e' di 0 (eventualmente lunga 0). */
Lista CodificaRLC(int A[], int n)
{
   Lista Cod;
   int i, corr;

   Cod.Seq[0] = 0;     /* corsa di 0 lunga 0 */
   Cod.N = 1;
   corr = 0;
   for (i = 0; i < n; i++)
   {
      if (A[i] != corr)          /* cambia il bit: si apre una nuova corsa */
      {
         corr = A[i];
         Cod.Seq[Cod.N] = 0;
         Cod.N++;
      }
      Cod.Seq[Cod.N - 1]++;      /* allunga la corsa corrente */
   }
   return Cod;
}
/*@end*/

/*@snip crivello*/
/* Crivello di Eratostene: primi fino a MAXP, raccolti in una lista */
#define MAXP 60
Lista Primi(void)
{
   int Crivello[MAXP + 1];
   Lista P;
   int i, k;

   for (i = 0; i <= MAXP; i++)
      Crivello[i] = 1;            /* ogni numero e' "candidato primo" */
   Crivello[0] = 0;
   Crivello[1] = 0;
   for (i = 2; i * i <= MAXP; i++)
      if (Crivello[i])            /* i primo: cancella i suoi multipli */
         for (k = i * i; k <= MAXP; k = k + i)
            Crivello[k] = 0;
   P.N = 0;
   for (i = 2; i <= MAXP; i++)
      if (Crivello[i])
      {
         P.Seq[P.N] = i;
         P.N++;
      }
   return P;
}
/*@end*/

/*@snip parole*/
/* Analisi di una frase: lista sequenziale di parole (con lunghezza).
   Separatori: spazi, anche multipli; la frase termina con '.' */
#define MAXPAROLE 10
#define MAXLUNG 16
typedef struct {
   char testo[MAXLUNG];   /* la parola, terminata da '\0' */
   int lung;
} Parola;
typedef struct {
   int N;
   Parola P[MAXPAROLE];
} ElencoParole;

ElencoParole Analizza(char Frase[])
{
   ElencoParole E;
   int i, k;

   E.N = 0;
   i = 0;
   while (Frase[i] != '.' && Frase[i] != '\0')
   {
      while (Frase[i] == ' ')          /* salta i separatori */
         i++;
      if (Frase[i] != '.' && Frase[i] != '\0' && E.N < MAXPAROLE)
      {
         k = 0;                        /* copia una parola */
         while (Frase[i] != ' ' && Frase[i] != '.' && Frase[i] != '\0')
         {
            if (k < MAXLUNG - 1)
            {
               E.P[E.N].testo[k] = Frase[i];
               k++;
            }
            i++;
         }
         E.P[E.N].testo[k] = '\0';
         E.P[E.N].lung = k;
         E.N++;
      }
   }
   return E;
}
/*@end*/

/*@snip comprimi*/
/* Tema d'esame: compressione con riferimenti a gruppi di 4 gia' copiati.
   Il riferimento negativo vale -(distanza tra inizio del gruppo base e
   punto di inserimento). */
#define G 4
typedef struct {
   int N;
   int Seq[1000];
} TipoElenco;

TipoElenco Comprimi(TipoElenco Orig)
{
   TipoElenco Comp;
   int e, b, h, uguali, trovato;

   Comp.N = 0;
   e = 0;                                 /* elemento E in esame */
   while (e < Orig.N)
   {
      trovato = 0;
      b = 0;                              /* candidato gruppo base */
      while (!trovato && e + G <= Orig.N && b + G <= Comp.N)
      {
         uguali = 1;                      /* Comp[b..b+3] == Orig[e..e+3] ? */
         for (h = 0; h < G && uguali; h++)
            if (Comp.Seq[b + h] != Orig.Seq[e + h])
               uguali = 0;   /* un riferimento (<0) non eguaglia mai un dato (>=0) */
         if (uguali)
            trovato = 1;
         else
            b++;
      }
      if (trovato)
      {
         Comp.Seq[Comp.N] = -(Comp.N - b);
         Comp.N++;
         e = e + G;                       /* salta E e i 3 successivi */
      }
      else
      {
         Comp.Seq[Comp.N] = Orig.Seq[e];
         Comp.N++;
         e++;
      }
   }
   return Comp;
}
/*@end*/

int main(void)
{
   Lista L;
   int bits[12] = {1, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1};
   ElencoParole E;
   TipoElenco O, Cz;
   int v[19] = {4, 3, 2, 1, 0, 2, 4, 6, 8, 1, 2, 4, 2, 4, 6, 8, 5, 1, 2};
   int i;

   L.N = 0;
   L = FunzInserisciInCoda(L, 5);
   InserisciInCoda(&L, 9);
   InserisciInOrdine(&L, 7);
   InserisciInOrdine(&L, 2);
   InserisciInOrdine(&L, 12);
   StampaLista(L);
   printf("%d %d\n", Ricerca(L, 7), Ricerca(L, 4));
   Stampa(L);
   CancellaElemento(&L, 7);
   CancellaElemento(&L, 100);
   StampaLista(L);
   StampaLista(CodificaRLC(bits, 12));
   StampaLista(Primi());
   E = Analizza("  il gatto   dorme sul divano .");
   for (i = 0; i < E.N; i++)
      printf("%s %d\n", E.P[i].testo, E.P[i].lung);
   O.N = 19;
   for (i = 0; i < 19; i++) O.Seq[i] = v[i];
   Cz = Comprimi(O);
   for (i = 0; i < Cz.N; i++) printf("%d ", Cz.Seq[i]);
   printf("\n");
   return 0;
}
