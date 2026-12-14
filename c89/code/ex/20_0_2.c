/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int n;

   f = fopen("numero.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire numero.txt\n");
      return 1;
   }
   fscanf(f, "%d", &n);
   fclose(f);
   printf("%d\n", 2 * n);
   return 0;
}
/*@end*/
