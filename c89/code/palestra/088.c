/*@snip main*/
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
   FILE *f1, *f2;
   char r1[102], r2[102];
   char *e1, *e2;
   int n;

   if (argc != 3)
   {
      printf("uso: confronta file1 file2\n");
      return 1;
   }
   f1 = fopen(argv[1], "r");
   if (f1 == NULL)
   {
      printf("impossibile aprire %s\n", argv[1]);
      return 1;
   }
   f2 = fopen(argv[2], "r");
   if (f2 == NULL)
   {
      printf("impossibile aprire %s\n", argv[2]);
      fclose(f1);
      return 1;
   }
   n = 0;
   while (1)
   {
      e1 = fgets(r1, 102, f1);
      e2 = fgets(r2, 102, f2);
      n++;
      if (e1 == NULL && e2 == NULL)
      {
         printf("uguali\n");
         break;
      }
      if (e1 == NULL || e2 == NULL || strcmp(r1, r2) != 0)
      {
         printf("riga %d diversa\n", n);
         break;
      }
   }
   fclose(f1);
   fclose(f2);
   return 0;
}
/*@end*/
