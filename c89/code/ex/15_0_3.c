/*@snip main*/
#include <stdio.h>

typedef enum { ROSSO, GIALLO, VERDE } Colore;

int main()
{
   Colore c;
   int k;

   scanf("%d", &k);
   c = k;
   if (c == VERDE)
      printf("via\n");
   else
      printf("stop\n");
   return 0;
}
/*@end*/
