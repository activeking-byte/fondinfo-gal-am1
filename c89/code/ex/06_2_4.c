/*@snip main*/
#include <stdio.h>
int main()
{
   int n, prec, cattivi;

   cattivi = 0;                    /* coppie consecutive che NON salgono */
   scanf("%d", &n);
   if (n != 0)
   {
      prec = n;
      scanf("%d", &n);
      while (n != 0)
      {
         if (n <= prec)
            cattivi++;
         prec = n;
         scanf("%d", &n);
      }
   }
   if (cattivi == 0)
      printf("crescente\n");
   else
      printf("non crescente\n");
   return 0;
}
/*@end*/
