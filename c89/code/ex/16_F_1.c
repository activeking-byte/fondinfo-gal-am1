#include <stdio.h>

/*@snip main*/
/* 1 se le cifre di n in base b, lette da sinistra a destra, sono
   strettamente crescenti; 0 altrimenti. n >= 0, 2 <= b <= 10 */
int Crescenti(int n, int b)
{
   if (n < b)
      return 1;                        /* una sola cifra */
   if (n % b <= (n / b) % b)
      return 0;                        /* ultima cifra non maggiore della penultima */
   return Crescenti(n / b, b);         /* controlla le cifre restanti */
}
/*@end*/

int main(void)
{
   int n, b;
   scanf("%d %d", &n, &b);
   if (Crescenti(n, b))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
