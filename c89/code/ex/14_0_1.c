#include <stdio.h>

/*@snip main*/
void Azzera(int V[])
{
   V[0] = 0;
}
/*@end*/

/*@snip dato*/
int main()
{
   int A[3];
   int i;

   for (i = 0; i < 3; i++)
      scanf("%d", &A[i]);
   Azzera(A);
   printf("%d %d %d\n", A[0], A[1], A[2]);
   return 0;
}
/*@end*/
