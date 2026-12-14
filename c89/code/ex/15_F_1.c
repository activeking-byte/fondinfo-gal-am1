#include <stdio.h>
#define MAXF 200

/*@snip main*/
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
   while (Frase[i] != '.')
   {
      while (Frase[i] == ' ')          /* salta i separatori */
         i++;
      if (Frase[i] != '.' && E.N < MAXPAROLE)
      {
         k = 0;                        /* copia una parola */
         while (Frase[i] != ' ' && Frase[i] != '.')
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
      else
         while (Frase[i] != '.')       /* lista piena: si ignora il resto */
            i++;
   }
   return E;
}
/*@end*/

int main()
{
   char Frase[MAXF];
   ElencoParole E;
   char c;
   int i;

   i = 0;
   scanf("%c", &c);
   while (c != '.' && i < MAXF - 2)
   {
      Frase[i] = c;
      i++;
      scanf("%c", &c);
   }
   Frase[i] = '.';
   Frase[i + 1] = '\0';
   E = Analizza(Frase);
   printf("N=%d\n", E.N);
   for (i = 0; i < E.N; i++)
      printf("%s %d\n", E.P[i].testo, E.P[i].lung);
   return 0;
}
