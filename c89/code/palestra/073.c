/*@snip main*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *Ripeti(char S[], int k)
{
   char *R;
   int i, n;

   n = strlen(S);
   R = malloc((n * k + 1) * sizeof(char));
   if (R == NULL)
      return NULL;
   R[0] = '\0';
   for (i = 0; i < k; i++)
      strcat(R, S);
   return R;
}

int main()
{
   char S[50], *R;
   int k;

   scanf("%49s %d", S, &k);
   R = Ripeti(S, k);
   if (R == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   printf("[%s]\n", R);
   free(R);
   return 0;
}
/*@end*/
