/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int n;

   scanf("%d", &n);
   f = fopen("numero.txt", "w");
   if (f == NULL)
   {
      printf("impossibile creare numero.txt\n");
      return 1;
   }
   fprintf(f, "%d\n", n);
   fclose(f);
   printf("scritto numero.txt\n");
   return 0;
}
/*@end*/
