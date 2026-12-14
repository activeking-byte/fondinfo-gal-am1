#include <stdio.h>
int main()
{
   int n, somma;
   somma = 0;
   scanf("%d", &n);
   while (n >= 0)
   {
      somma = somma + n;
      scanf("%d", &n);
   }
   printf("somma: %d\n", somma);
   return 0;
}
