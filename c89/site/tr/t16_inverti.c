#include <stdio.h>
void Inverti(void)
{
   int n;
   scanf("%d", &n);
   if (n == -1)
      return;
   Inverti();
   printf("%d ", n);
}
int main()
{
   Inverti();
   printf("\n");
   return 0;
}
