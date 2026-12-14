/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   char cercato;
   int c, n;

   scanf("%c", &cercato);
   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   n = 0;
   while ((c = fgetc(f)) != EOF)
      if (c == cercato)
         n++;
   fclose(f);
   printf("%d\n", n);
   return 0;
}
/*@end*/
