/*@snip main*/
#include <stdio.h>
int main()
{
   int primo, secondo, n;

   scanf("%d", &primo);
   if (primo < 0)
      printf("dati insufficienti\n");
   else
   {
      scanf("%d", &secondo);
      if (secondo < 0)
         printf("dati insufficienti\n");
      else
      {
         if (secondo > primo)      /* stato iniziale: i primi due, in ordine */
         {
            n = primo;
            primo = secondo;
            secondo = n;
         }
         scanf("%d", &n);
         while (n >= 0)
         {
            if (n > primo)
            {
               secondo = primo;    /* il vecchio primo scala al secondo posto */
               primo = n;
            }
            else if (n > secondo)
               secondo = n;
            scanf("%d", &n);
         }
         printf("%d %d\n", primo, secondo);
      }
   }
   return 0;
}
/*@end*/
