/*@snip main*/
#include <stdio.h>

void Aggiorna(int x, int visti, int *m1, int *m2)
{
   if (visti == 0)
      *m1 = x;
   else if (visti == 1)
   {
      if (x > *m1)
      {
         *m2 = *m1;
         *m1 = x;
      }
      else
         *m2 = x;
   }
   else if (x > *m1)
   {
      *m2 = *m1;
      *m1 = x;
   }
   else if (x > *m2)
      *m2 = x;
}

int main()
{
   int x, visti, m1, m2;

   visti = 0;
   m1 = 0;
   m2 = 0;
   scanf("%d", &x);
   while (x != 0)
   {
      Aggiorna(x, visti, &m1, &m2);
      visti++;
      scanf("%d", &x);
   }
   if (visti < 2)
      printf("servono almeno due numeri\n");
   else
      printf("primo: %d secondo: %d\n", m1, m2);
   return 0;
}
/*@end*/
