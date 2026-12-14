/*@snip main*/
#include <stdio.h>
int main()
{
   int s, inf, sup, med, tentativi, trovato;

   scanf("%d", &s);
   inf = 1;
   sup = 1000;
   tentativi = 0;
   trovato = 0;
   while (!trovato)
   {
      med = (inf + sup) / 2;
      tentativi++;
      if (med == s)
         trovato = 1;
      else if (med < s)
         inf = med + 1;
      else
         sup = med - 1;
   }
   printf("%d\n", tentativi);
   return 0;
}
/*@end*/
