/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char S[DIM];
   int F[26];
   int i, imax;

   for (i = 0; i < 26; i++)
      F[i] = 0;
   scanf("%99s", S);
   while (strcmp(S, "fine") != 0)
   {
      for (i = 0; S[i] != '\0'; i++)
         F[S[i] - 'a']++;           /* la lettera ha l'indice della sua distanza da 'a' */
      scanf("%99s", S);
   }
   imax = 0;
   for (i = 1; i < 26; i++)
      if (F[i] > F[imax])
         imax = i;
   if (F[imax] == 0)
      printf("nessuna lettera\n");
   else
      printf("%c %d\n", 'a' + imax, F[imax]);
   return 0;
}
/*@end*/
