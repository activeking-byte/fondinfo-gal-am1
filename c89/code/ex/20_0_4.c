/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int c;

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   c = fgetc(f);
   if (c == EOF)
      printf("file vuoto\n");
   else
      printf("%c\n", c);
   fclose(f);
   return 0;
}
/*@end*/
