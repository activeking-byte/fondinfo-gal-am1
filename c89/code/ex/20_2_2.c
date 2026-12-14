/*@snip main*/
#include <stdio.h>

int main(int argc, char *argv[])
{
   FILE *f;
   char cercato;
   int c, n;

   if (argc != 3)
   {
      printf("uso: conta carattere file\n");
      return 1;
   }
   cercato = argv[1][0];            /* primo carattere della prima parola */
   f = fopen(argv[2], "r");
   if (f == NULL)
   {
      printf("impossibile aprire %s\n", argv[2]);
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
