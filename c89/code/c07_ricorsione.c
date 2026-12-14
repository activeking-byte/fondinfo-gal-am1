/* Capitoli ricorsione e progetto di sottoprogrammi ricorsivi */
#include <stdio.h>

/*@snip base*/
int Fatt(int n)                 /* n! con n >= 0 */
{
   if (n <= 1)
      return 1;                 /* caso base */
   return n * Fatt(n - 1);      /* passo: problema ridotto da n a n-1 */
}

int MCD(int m, int n)           /* Euclide: mcd(m, n) = mcd(n, m % n) */
{
   if (n == 0)
      return m;
   return MCD(n, m % n);
}

int Potenza(int b, int e)       /* b^e con e >= 0, in O(log e) chiamate */
{
   int h;
   if (e == 0)
      return 1;
   h = Potenza(b, e / 2);       /* una sola chiamata, risultato riusato */
   if (e % 2 == 0)
      return h * h;
   return b * h * h;
}
/*@end*/

/*@snip palric*/
/* Palindroma ricorsiva su un intervallo [primo, ultimo] di puntatori */
int PalindromaRic(char *primo, char *ultimo)
{
   if (primo >= ultimo)
      return 1;                          /* 0 o 1 carattere */
   if (*primo != *ultimo)
      return 0;
   return PalindromaRic(primo + 1, ultimo - 1);
}
/*@end*/

/*@snip binric*/
/* Ricerca binaria ricorsiva in V[inf..sup] ordinato: indice o -1 */
int RicBin(int V[], int inf, int sup, int x)
{
   int med;
   if (inf > sup)
      return -1;                         /* intervallo vuoto */
   med = (inf + sup) / 2;
   if (V[med] == x)
      return med;
   if (V[med] < x)
      return RicBin(V, med + 1, sup, x);
   return RicBin(V, inf, med - 1, x);
}
/*@end*/

/*@snip hanoi*/
/* Torre di Hanoi: sposta n dischi da "da" ad "a" usando "via" */
void Hanoi(int n, char da, char a, char via)
{
   if (n == 0)
      return;
   Hanoi(n - 1, da, via, a);             /* libera il disco piu' grande */
   printf("%c->%c ", da, a);             /* sposta il disco piu' grande */
   Hanoi(n - 1, via, a, da);             /* rimetti sopra gli altri */
}
/*@end*/

/*@snip fibo*/
/* Fibonacci: la versione ingenua ricalcola gli stessi valori
   un numero esponenziale di volte; con la memorizzazione ogni valore
   si calcola una volta sola. */
#define MAXF 46
int Fib(int n)
{
   if (n <= 1)
      return n;
   return Fib(n - 1) + Fib(n - 2);
}

int memo[MAXF + 1];          /* memo[i] == -1: non ancora calcolato */

int FibMemo(int n)
{
   if (memo[n] == -1)
   {
      if (n <= 1)
         memo[n] = n;
      else
         memo[n] = FibMemo(n - 1) + FibMemo(n - 2);
   }
   return memo[n];
}
/*@end*/

/*@snip cifre*/
/* 5.4 Stampa delle cifre di N in base b, dalla piu' significativa */
void StampaCifreRic(int N, int base)
{
   if (N < base)
      printf("%d", N);                    /* una sola cifra */
   else
   {
      StampaCifreRic(N / base, base);     /* prima le cifre piu' significative */
      printf("%d", N % base);             /* poi l'ultima */
   }
}
/*@end*/

/*@snip coppie*/
/* 5.5 Coppie di cifre uguali adiacenti in base b */
int Coppie(int n, int b)
{
   if (n < b)
      return 0;                           /* una cifra: nessuna coppia */
   if (n % b == (n / b) % b)              /* ultima == penultima */
      return 1 + Coppie(n / b, b);
   return Coppie(n / b, b);
}
/*@end*/

/*@snip almenon*/
/* 5.8 Almeno NC caratteri minuscoli consecutivi.
   k = lunghezza della sequenza attiva di minuscole che termina
   subito prima di S (alla chiamata esterna vale 0). */
#define NC 4
int AlmenoN(char S[], int k)
{
   if (k >= NC)
      return 1;                           /* l'ordine dei casi base conta */
   if (*S == '\0')
      return 0;
   if (*S >= 'a' && *S <= 'z')
      return AlmenoN(S + 1, k + 1);       /* la sequenza attiva si allunga */
   return AlmenoN(S + 1, 0);              /* si interrompe: riparte da 0 */
}
/*@end*/

/*@snip invertilettura*/
/* Stampa in ordine inverso gli interi letti fino al TAPPO */
#define TAPPO -1
void Inverti(void)
{
   int n;
   scanf("%d", &n);
   if (n == TAPPO)
      return;
   Inverti();          /* leggi; chiama; stampa */
   printf("%d ", n);
}

/* 5.6 Stampa in ordine inverso i soli valori maggiori di quello letto
   subito prima. Ogni chiamata restituisce il valore che ha letto. */
int InvertiCond(void)
{
   int n, m;
   scanf("%d", &n);
   if (n >= 0)                      /* n non e' il terminatore */
   {
      m = InvertiCond();            /* m: il dato letto subito dopo n */
      if (m >= 0 && m > n)
         printf("%d ", m);
   }
   return n;
}
/*@end*/

/*@snip maxlocric*/
/* Massimi locali di un array, in modo ricorsivo: gli altri elementi a 0 */
void MaxLocRic(int S[], int N)
{
   int successivo;
   if (N <= 1)
      return;                       /* 0 o 1 elementi: nulla da fare */
   successivo = S[1];               /* salvato PRIMA della chiamata */
   MaxLocRic(S + 1, N - 1);
   if (S[0] == successivo)          /* nessuno dei due e' massimo locale */
   {
      S[0] = 0;
      S[1] = 0;
   }
   else if (S[0] < successivo)
      S[0] = 0;
   else
      S[1] = 0;
}
/*@end*/

/*@snip simmric*/
/* Simmetria di una matrice quadrata, per "cornici" concentriche:
   si verifica la cornice esterna [Iniz..Fin] e si ricorre sull'interno */
#define DIMM 4
int SimmRic(int M[][DIMM], int Iniz, int Fin)
{
   int k;
   if (Iniz >= Fin)
      return 1;                     /* 0 o 1 elementi: simmetrica */
   for (k = Iniz + 1; k <= Fin; k++)
      if (M[Iniz][k] != M[k][Iniz]) /* riga e colonna Iniz della cornice */
         return 0;
   return SimmRic(M, Iniz + 1, Fin);
}
/*@end*/

/*@snip polric*/
/* Valore di un polinomio di grado n in x: coeff[i] moltiplica x^i.
   p(x) = coeff[0] + x * (coeff[1] + x * (...)) */
float Valore(float coeff[], int n, float x)
{
   if (n == 0)
      return coeff[0];
   return coeff[0] + x * Valore(coeff + 1, n - 1, x);
}
/*@end*/

/*@snip sommaric*/
/* Somma e massimo di un array, schema "primo elemento + resto" */
int SommaRic(int V[], int n)
{
   if (n == 0)
      return 0;
   return V[0] + SommaRic(V + 1, n - 1);
}

int MaxRic(int V[], int n)       /* n >= 1 */
{
   int m;
   if (n == 1)
      return V[0];
   m = MaxRic(V + 1, n - 1);
   if (V[0] > m)
      return V[0];
   return m;
}
/*@end*/

int main(void)
{
   int scelta, i;
   char s1[] = "itopinonavevanonipoti", s2[] = "ciao";
   int O[8] = {1, 3, 4, 8, 11, 15, 20, 21};
   int A[9] = {7, 4, 6, 6, 5, 3, 8, 4, 8};
   int M[DIMM][DIMM] = {{1, 2, 3, 4}, {2, 5, 6, 7}, {3, 6, 8, 9}, {4, 7, 9, 0}};
   float P[4] = {0.7f, -2.9f, 1.0f, 4.3f};

   scanf("%d", &scelta);
   if (scelta == 1)
   {
      printf("%d %d %d %d\n", Fatt(5), MCD(144, 54), Potenza(3, 5), Potenza(2, 10));
      printf("%d %d\n", PalindromaRic(s1, s1 + 20), PalindromaRic(s2, s2 + 3));
      printf("%d %d %d\n", RicBin(O, 0, 7, 11), RicBin(O, 0, 7, 1), RicBin(O, 0, 7, 5));
      Hanoi(3, 'A', 'C', 'B'); printf("\n");
      for (i = 0; i <= MAXF; i++) memo[i] = -1;
      printf("%d %d %d\n", Fib(20), FibMemo(20), FibMemo(46));
      StampaCifreRic(2019, 10); printf(" "); StampaCifreRic(100, 7); printf(" "); StampaCifreRic(5, 2); printf("\n");
      printf("%d %d %d\n", Coppie(7732201, 10), Coppie(2, 10), Coppie(8883, 10));
      printf("%d %d %d\n", AlmenoN("erAvamobCDf", 0), AlmenoN("erAvam", 0), AlmenoN("erAvamo", 0));
      MaxLocRic(A, 9);
      for (i = 0; i < 9; i++) printf("%d ", A[i]);
      printf("\n%d ", SimmRic(M, 0, DIMM - 1));
      M[3][1] = 1;
      printf("%d\n", SimmRic(M, 0, DIMM - 1));
      printf("%.2f %d %d\n", Valore(P, 3, 2.0f), SommaRic(O, 8), MaxRic(A, 9));
   }
   else if (scelta == 2)
   {
      Inverti();
      printf("\n");
   }
   else
   {
      InvertiCond();
      printf("\n");
   }
   return 0;
}
