/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b, c, somma;
   float media;
   scanf("%d%d%d", &a, &b, &c);
   somma = a + b + c;
   media = somma / 3.0;      /* 3.0: la divisione diventa reale */
   printf("media: %f\n", media);
   return 0;
}
/*@end*/
