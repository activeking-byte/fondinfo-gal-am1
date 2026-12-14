/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i;

   scanf("%d", &n);
   for (i = n; i >= 0; i--)        /* si scende: l'aggiornamento e' i-- */
      printf("%d\n", i);
   printf("via\n");
   return 0;
}
/*@end*/
