#include <stdio.h>
#define MAXL 50

/*@snip main*/
void ContaLettere(char S[], int C[])
{
   int i;

   for (i = 0; i < 26; i++)
      C[i] = 0;
   for (i = 0; S[i] != '\0'; i++)
      C[S[i] - 'a']++;              /* 'a' diventa 0, 'b' diventa 1, ... */
}

int Anagrammi(char A[], char B[])
{
   int CA[26], CB[26];
   int i;

   ContaLettere(A, CA);
   ContaLettere(B, CB);
   for (i = 0; i < 26; i++)
      if (CA[i] != CB[i])
         return 0;
   return 1;
}
/*@end*/

int main()
{
   char P1[MAXL], P2[MAXL];

   scanf("%49s %49s", P1, P2);
   if (Anagrammi(P1, P2))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
