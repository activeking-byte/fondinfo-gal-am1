/*@snip main*/
#include <stdio.h>
int main()
{
   int n, r, quad, d;

   do                              /* lettura con controllo, come in 1.4 */
      scanf("%d", &n);
   while (n < 0);
   r = 0;                          /* radice candidata */
   quad = 0;                       /* vale sempre r * r */
   d = 1;                          /* vale sempre 2 * r + 1 */
   while (quad + d <= n)           /* (r+1)*(r+1) non supera n? come in 2.3 */
   {
      quad = quad + d;             /* idea di 3.3: i quadrati si ottengono */
      d = d + 2;                   /* sommando i dispari 1, 3, 5, ...      */
      r++;
   }
   printf("radice %d resto %d\n", r, n - quad);
   return 0;
}
/*@end*/
