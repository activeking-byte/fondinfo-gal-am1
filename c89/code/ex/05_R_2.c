/*@snip main*/
#include <stdio.h>
int main()
{
   double debito, rata, tasso, ultima;
   int mesi;

   scanf("%lf %lf %lf", &debito, &rata, &tasso);
   if (rata <= debito * tasso / 100)
      printf("non si estingue\n");
   else
   {
      mesi = 0;
      ultima = 0;
      while (debito > 0)
      {
         debito = debito + debito * tasso / 100;   /* gli interessi del mese */
         if (debito > rata)
         {
            debito = debito - rata;
            ultima = rata;
         }
         else
         {
            ultima = debito;                       /* l'ultima rata e' piu' piccola */
            debito = 0;
         }
         mesi++;
      }
      printf("mesi: %d\n", mesi);
      printf("ultima rata: %.2f\n", ultima);
   }
   return 0;
}
/*@end*/
