/*@snip main*/
#include <stdio.h>

int InSecondi(int h, int m, int s)
{
   return h * 3600 + m * 60 + s;
}

void DaSecondi(int t, int *ph, int *pm, int *ps)
{
   *ph = t / 3600;
   t = t % 3600;           /* t e' una copia: si puo' consumare */
   *pm = t / 60;
   *ps = t % 60;
}

int main()
{
   int h1, m1, s1, h2, m2, s2, h, m, s;

   scanf("%d %d %d %d %d %d", &h1, &m1, &s1, &h2, &m2, &s2);
   DaSecondi(InSecondi(h2, m2, s2) - InSecondi(h1, m1, s1), &h, &m, &s);
   printf("%d %d %d\n", h, m, s);
   return 0;
}
/*@end*/
