/* Capitolo 1: sequenze lette fino a un terminatore.
   Ogni frammento tra i marcatori @snip/@end compare nel testo. */
#include <stdio.h>

/*@snip somma*/
/* 1.1 Sommatoria di interi positivi letti fino a un terminatore negativo */
void Sommatoria(void)
{
   int nletto;   /* ultimo valore letto */
   int somma;    /* soluzione parziale: somma dei dati validi letti finora */

   somma = 0;                 /* soluzione del problema "vuoto" */
   scanf("%d", &nletto);      /* (a) prima lettura, fuori dal ciclo */
   while (nletto >= 0)        /* il dato appena letto e' valido? */
   {
      somma = somma + nletto; /* (b) aggiorna la soluzione parziale */
      scanf("%d", &nletto);   /* (a) leggi il dato successivo */
   }
   printf("sommatoria: %d\n", somma);
}
/*@end*/

/*@snip massimo*/
/* Massimo tra interi positivi letti; 0 se non c'e' alcun dato valido */
void Massimo(void)
{
   int n, max;

   max = 0;   /* nessun positivo supera 0: valore iniziale "neutro" */
   scanf("%d", &n);
   while (n > 0)
   {
      if (n > max)
         max = n;
      scanf("%d", &n);
   }
   printf("massimo: %d\n", max);
}
/*@end*/

/*@snip oroargento*/
/* 1.3 I due valori piu' grandi (almeno due dati validi) */
void OroArgento(void)
{
   int primo, secondo, nletto;

   scanf("%d", &primo);
   scanf("%d", &nletto);
   if (nletto > primo)
   {
      secondo = primo;
      primo = nletto;
   }
   else
      secondo = nletto;

   scanf("%d", &nletto);          /* il terzo dato: il ciclo parte da qui */
   while (nletto >= 0)
   {
      if (nletto > primo)          /* nuovo primo: il vecchio primo scala */
      {
         secondo = primo;
         primo = nletto;
      }
      else if (nletto > secondo)   /* si inserisce tra primo e secondo */
         secondo = nletto;
      scanf("%d", &nletto);
   }
   printf("valori massimi: %d %d\n", primo, secondo);
}
/*@end*/

/*@snip maxlocali*/
/* Esercizio 01: massimi locali senza array (numero fisso di contenitori) */
void MassimiLocali(void)
{
   int n;                  /* dato appena letto */
   int prec, cand, succ;   /* finestra di tre dati consecutivi */
   int k;                  /* numero di dati validi letti */

   k = 0;
   scanf("%d", &n);
   while (n > 0)
   {
      k++;
      if (k == 1)
         cand = n;                 /* serve un secondo dato per decidere */
      else if (k == 2)
      {
         succ = n;                 /* il primo ha un solo vicino: succ */
         if (cand > succ)
            printf("%d\n", cand);
         else
            printf("%d\n", 0);
      }
      else                         /* k >= 3: si scorre la finestra */
      {
         prec = cand;
         cand = succ;
         succ = n;
         if (cand > prec && cand > succ)
            printf("%d\n", cand);
         else
            printf("%d\n", 0);
      }
      scanf("%d", &n);
   }
   /* dopo il ciclo resta da esaminare l'ultimo dato valido */
   if (k == 1)
      printf("%d\n", cand);        /* unico dato: nessun vicino lo supera */
   else if (k >= 2)
   {
      if (succ > cand)             /* l'ultimo ha un solo vicino: cand */
         printf("%d\n", succ);
      else
         printf("%d\n", 0);
   }
}
/*@end*/

/*@snip divisione*/
/* Divisione intera per sottrazioni ripetute (M, N naturali, N > 0) */
void Divisione(void)
{
   int M, N, Q, R;

   scanf("%d%d", &M, &N);
   R = M;
   Q = 0;
   while (R >= N)   /* posso sottrarre N ancora una volta? */
   {
      R = R - N;
      Q = Q + 1;
   }
   printf("quoziente %d resto %d\n", Q, R);
}
/*@end*/

/*@snip logaritmo*/
/* Logaritmo intero di N in base B (N, B > 1) */
void Logaritmo(void)
{
   int N, B, R, L;

   scanf("%d%d", &N, &B);
   R = N;
   L = 0;
   while (R >= B)
   {
      R = R / B;   /* si divide per la BASE, non per N */
      L = L + 1;
   }
   printf("log intero: %d\n", L);
}
/*@end*/

/*@snip euclide*/
/* MCD con l'algoritmo di Euclide (M >= N > 0) */
void Euclide(void)
{
   int M, N, R;

   scanf("%d%d", &M, &N);
   while (M % N != 0)
   {
      R = M % N;
      M = N;
      N = R;
   }
   printf("MCD: %d\n", N);
}
/*@end*/

/*@snip baseb*/
/* 1.8 Rappresentazione di un intero n > 0 in base b */
#define BASE 7
void InBaseB(void)
{
   int n, p;

   scanf("%d", &n);
   p = 1;
   while (p * BASE <= n)   /* p: massima potenza di BASE che non supera n */
      p = p * BASE;
   while (p > 0)           /* una cifra per ogni potenza, zeri compresi */
   {
      printf("%d", n / p);
      n = n % p;
      p = p / BASE;
   }
   printf("\n");
}
/*@end*/

/*@snip rlc*/
/* 1.5 Run Length Code di una sequenza di bit; la prima corsa e' di 0 */
void RunLength(void)
{
   int nuovo, corr, cont;

   corr = 0;    /* bit della corsa in corso */
   cont = 0;    /* lunghezza della corsa in corso (puo' essere 0) */
   do
   {
      scanf("%d", &nuovo);
      if (nuovo == corr)
         cont++;
      else
      {
         printf("%d ", cont);         /* la corsa si chiude: stampala */
         if (nuovo == 0 || nuovo == 1)
         {
            cont = 1;
            corr = nuovo;
         }
      }
   } while (nuovo == 0 || nuovo == 1);
   printf("\n");
}
/*@end*/

/*@snip compressione*/
/* 1.6 Compressione di caratteri minuscoli: aaabcc -> a3bc2 */
void Comprimi(void)
{
   char nuovo, corr;
   int cont;

   scanf(" %c", &nuovo);   /* lo spazio nel formato salta spazi e '\n' */
   corr = nuovo;
   cont = 0;
   while (nuovo >= 'a' && nuovo <= 'z')
   {
      if (nuovo == corr)
         cont++;
      else
      {
         printf("%c", corr);
         if (cont > 1)
            printf("%d", cont);
         corr = nuovo;
         cont = 1;
      }
      scanf(" %c", &nuovo);
   }
   if (cont > 0)            /* l'ultima corsa non e' ancora stata stampata */
   {
      printf("%c", corr);
      if (cont > 1)
         printf("%d", cont);
   }
   printf("\n");
}
/*@end*/

/*@snip horner*/
/* 1.4 Valutazione di un polinomio con lo schema di Horner:
   i coefficienti arrivano dal grado piu' alto al termine noto */
void Horner(void)
{
   float x, coeff, valore;
   char scelta;

   valore = 0.0;
   scanf("%f", &x);
   scanf(" %c", &scelta);
   while (scelta == 's')
   {
      scanf("%f", &coeff);
      valore = valore * x + coeff;   /* p_k(x) = p_{k-1}(x) * x + a_k */
      scanf(" %c", &scelta);
   }
   printf("valore: %f\n", valore);
}
/*@end*/

int main(void)
{
   int scelta;
   scanf("%d", &scelta);
   switch (scelta)
   {
      case 1: Sommatoria(); break;
      case 2: Massimo(); break;
      case 3: OroArgento(); break;
      case 4: MassimiLocali(); break;
      case 5: Divisione(); break;
      case 6: Logaritmo(); break;
      case 7: Euclide(); break;
      case 8: InBaseB(); break;
      case 9: RunLength(); break;
      case 10: Comprimi(); break;
      case 11: Horner(); break;
   }
   return 0;
}
