/*@snip main*/
#include <stdio.h>

#define MAXP 20

int Spezza(char S[], char *P[])
{
   int i, n, dentro;

   n = 0;
   dentro = 0;
   for (i = 0; S[i] != '\0'; i++)
   {
      if (S[i] == ' ')
      {
         S[i] = '\0';
         dentro = 0;
      }
      else if (!dentro && n < MAXP)
      {
         P[n] = &S[i];
         n++;
         dentro = 1;
      }
   }
   return n;
}

int main()
{
   char S[101], *P[MAXP];
   int n, i;

   S[0] = '\0';
   fgets(S, 101, stdin);
   i = 0;
   while (S[i] != '\0' && S[i] != '\n')
      i++;
   S[i] = '\0';
   n = Spezza(S, P);
   if (n == 0)
      printf("nessuna parola\n");
   else
   {
      for (i = n - 1; i >= 0; i--)
      {
         printf("%s", P[i]);
         if (i > 0)
            printf(" ");
      }
      printf("\n");
   }
   return 0;
}
/*@end*/
