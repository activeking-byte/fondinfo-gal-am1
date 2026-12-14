/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char Testo[DIM] = "ccccpxxxx";
   char Parola[DIM];
   int i, cont, inizio;   /* cont: lunghezza del tentativo; inizio: dove e' cominciato */

   scanf("%99s", Parola);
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
      printf("trovata in posizione %d\n", inizio);
   else
      printf("assente\n");
   return 0;
}
/*@end*/
