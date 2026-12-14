/* Capitolo basi del linguaggio: frammenti verificati */
#include <stdio.h>

/*@snip conversioni*/
void Conversioni(void)
{
   int a = 7, b = 2, n;
   float x;

   x = a / b;            /* divisione tra int: 3, poi convertito in 3.0 */
   printf("%f\n", x);
   x = (float) a / b;    /* cast: divisione reale, 3.5 */
   printf("%f\n", x);
   x = 1.0 * a / b;      /* stesso effetto: 1.0 * a e' gia' double */
   printf("%f\n", x);
   n = 3.99;             /* assegnamento a int: TRONCAMENTO, n vale 3 */
   printf("%d\n", n);
   n = -7 / 2;           /* in C89 il segno del risultato dipende
                            dall'implementazione; di solito -3 */
   printf("%d %d\n", n, -7 % 2);
   printf("%d\n", 'C' - 'A');       /* i char sono interi piccoli: 2 */
   printf("%c\n", 'a' + ('M' - 'A'));  /* 'm' */
   printf("%d\n", '7' - '0');       /* da carattere cifra a valore: 7 */
}
/*@end*/

/*@snip cortocircuito*/
void Cortocircuito(void)
{
   int V[5] = {4, 8, 15, 16, 23};
   int i, x = 99;

   i = 0;
   /* se i < 5 e' falso, V[i] NON viene valutato: niente accesso fuori array */
   while (i < 5 && V[i] != x)
      i++;
   printf("%d\n", i);
   /* il risultato di un confronto e' un int: 1 (vero) o 0 (falso) */
   printf("%d %d %d\n", 3 > 2, 3 == 2, !(3 == 2));
   /* attenzione: = invece di == assegna e "vale" il valore assegnato */
   i = 0;
   if (i = 0)
      printf("mai stampato\n");
   else
      printf("i = 0 vale 0, cioe' falso\n");
}
/*@end*/

/*@snip switch*/
void Menu(int scelta)
{
   switch (scelta)
   {
      case 1:
         printf("uno\n");
         break;            /* senza break si "cade" nel caso successivo */
      case 2:
      case 3:
         printf("due o tre\n");
         break;
      default:
         printf("altro\n");
   }
}
/*@end*/

/*@snip dowhile*/
/* Lettura con controllo di validita': il corpo va eseguito almeno una volta */
int LeggiVoto(void)
{
   int v;
   do
   {
      printf("voto (18-30): ");
      scanf("%d", &v);
   } while (v < 18 || v > 30);
   return v;
}
/*@end*/

/*@snip tipi*/
typedef enum {lun, mar, mer, gio, ven, sab, dom} Giorno;   /* lun = 0, ... */
typedef enum {falso, vero} Boolean;
typedef struct {
   int giorno, mese, anno;
} Data;
typedef struct {
   char nome[30];
   Data nascita;          /* struct annidata */
   float media;
} Studente;

void Tipi(void)
{
   Giorno g;
   Studente s1, s2;
   Boolean trovato = falso;

   g = ven;
   if (g >= sab)
      printf("weekend\n");
   else
      printf("feriale %d\n", g);
   s1.nascita.giorno = 14;
   s1.nascita.mese = 3;
   s1.nascita.anno = 2007;
   s1.media = 27.5;
   s1.nome[0] = 'L';
   s1.nome[1] = '\0';
   s2 = s1;               /* assegnamento tra struct: copia campo per campo */
   /* if (s1 == s2) ...    ERRORE: le struct non si confrontano con == */
   printf("%s %d/%d/%d %.1f %d\n", s2.nome, s2.nascita.giorno,
          s2.nascita.mese, s2.nascita.anno, s2.media, trovato);
}
/*@end*/

/*@snip scanfchar*/
/* scanf("%c") non salta gli spazi: dopo un numero resta in sospeso il '\n'.
   Tre rimedi equivalenti per leggere un carattere "vero". */
void LeggiCarattere(void)
{
   int n;
   char c1, c2, c3;

   scanf("%d", &n);
   scanf(" %c", &c1);     /* lo spazio nel formato consuma spazi e '\n' */
   scanf("%*c%c", &c2);   /* %*c legge un carattere e lo scarta */
   scanf("%c", &c3);
   printf("%d [%c] [%c] [%c]\n", n, c1, c2, c3);
}
/*@end*/

int main(void)
{
   int s;
   scanf("%d", &s);
   if (s == 1)
   {
      Conversioni();
      Cortocircuito();
      Menu(1); Menu(3); Menu(7);
      Tipi();
   }
   else if (s == 2)
      printf("letto %d\n", LeggiVoto());
   else
      LeggiCarattere();
   return 0;
}
