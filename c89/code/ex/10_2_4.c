/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char Nome[DIM], Cognome[DIM], T[DIM];

   scanf("%40s%40s", Nome, Cognome);
   strcpy(T, Cognome);              /* T deve avere spazio: 40+2+40+1 celle */
   strcat(T, ", ");
   strcat(T, Nome);
   printf("%s\n%d\n", T, (int) strlen(T));
   return 0;
}
/*@end*/
