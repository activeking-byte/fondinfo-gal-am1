/*@snip main*/
#include <stdio.h>
int main()
{
   char F[] = "anna va a ingegneria con otto amici radar";
   int i, inizio, fine, a, b, cont;

   cont = 0;
   i = 0;
   while (F[i] != '\0')
   {
      while (F[i] == ' ')                   /* salta gli spazi */
         i++;
      if (F[i] != '\0')
      {
         inizio = i;                        /* delimita la parola [inizio, fine] */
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
   printf("%d\n", cont);
   return 0;
}
/*@end*/
