/*@snip main*/
#include <stdio.h>

int main(int argc, char *argv[])
{
   FILE *f;
   int c, righe;

   if (argc != 2)                   /* serve esattamente un argomento */
   {
      printf("uso: contarighe nomefile\n");
      return 1;
   }
   f = fopen(argv[1], "r");         /* argv[1] e' una stringa: va bene come nome */
   if (f == NULL)
   {
      printf("impossibile aprire %s\n", argv[1]);
      return 1;
   }
   righe = 0;
   while ((c = fgetc(f)) != EOF)
      if (c == '\n')
         righe++;
   fclose(f);
   printf("%s: %d righe\n", argv[1], righe);
   return 0;
}
/*@end*/
