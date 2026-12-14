/*@snip main*/
#include <stdio.h>

typedef struct {
   char nome[20];
   int matricola;
   float media;
} Studente;

int main()
{
   FILE *f;
   Studente S[3] = { {"Anna", 1001, 27.5f}, {"Bruno", 1002, 24.0f}, {"Carla", 1003, 29.25f} };
   Studente s;
   int i;

   f = fopen("studenti.bin", "wb");
   if (f == NULL)
   {
      printf("impossibile creare studenti.bin\n");
      return 1;
   }
   for (i = 0; i < 3; i++)
      fwrite(&S[i], sizeof(Studente), 1, f);   /* un record = una struct intera */
   fclose(f);

   f = fopen("studenti.bin", "rb");
   if (f == NULL)
   {
      printf("impossibile aprire studenti.bin\n");
      return 1;
   }
   while (fread(&s, sizeof(Studente), 1, f) == 1)
      printf("%s %d %.2f\n", s.nome, s.matricola, s.media);
   fclose(f);
   return 0;
}
/*@end*/
