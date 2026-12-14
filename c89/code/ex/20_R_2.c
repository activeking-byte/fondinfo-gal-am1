/*@snip main*/
#include <stdio.h>
#include <string.h>
#define MAXRIGA 102                 /* 100 caratteri + '\n' + '\0' */

/* 1 se la stringa S e' uguale a se stessa letta al contrario */
int Palindroma(char S[])
{
   int i, j;

   i = 0;
   j = (int) strlen(S) - 1;
   while (i < j)
   {
      if (S[i] != S[j])
         return 0;
      i++;
      j--;
   }
   return 1;                        /* vale anche per la stringa vuota */
}

int main()
{
   FILE *f, *g;
   char riga[MAXRIGA];
   int n, k, len;

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   g = fopen("palindrome.txt", "w");
   if (g == NULL)
   {
      printf("impossibile creare palindrome.txt\n");
      fclose(f);
      return 1;
   }
   n = 0;
   k = 0;
   while (fgets(riga, MAXRIGA, f) != NULL)
   {
      n++;
      len = (int) strlen(riga);
      if (len > 0 && riga[len - 1] == '\n')   /* l'a capo non fa parte della riga */
         riga[len - 1] = '\0';
      if (Palindroma(riga))
      {
         fprintf(g, "%s\n", riga);
         k++;
      }
   }
   fclose(f);
   fclose(g);
   printf("palindrome %d su %d\n", k, n);
   return 0;
}
/*@end*/
