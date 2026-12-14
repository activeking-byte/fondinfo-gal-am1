/*@snip main*/
#include <stdio.h>
#define DIM 50
int main()
{
   char a[DIM] = "pera", b[DIM] = "mela", d[2 * DIM];
   int i, j;

   /* strlen(a): indice del primo '\0' */
   i = 0;
   while (a[i] != '\0')
      i++;
   printf("lunghezza %d\n", i);

   /* strcpy(d, a): copia carattere per carattere, terminatore compreso */
   i = 0;
   while (a[i] != '\0')
   {
      d[i] = a[i];
      i++;
   }
   d[i] = '\0';

   /* strcat(d, b): si scrive b a partire dal '\0' di d */
   j = 0;
   while (b[j] != '\0')
   {
      d[i] = b[j];
      i++;
      j++;
   }
   d[i] = '\0';
   printf("%s\n", d);

   /* strcmp(a, b): prima differenza, oppure fine di entrambe */
   i = 0;
   while (a[i] != '\0' && a[i] == b[i])
      i++;
   printf("confronto: %d\n", a[i] - b[i]);   /* > 0: a segue b */
   return 0;
}
/*@end*/
