/* Capitolo allocazione dinamica e liste dinamiche */
#include <stdio.h>
#include <stdlib.h>

/*@snip tipi*/
typedef int TipoElemento;

typedef struct EL {
   TipoElemento info;
   struct EL *prox;      /* indirizzo del nodo successivo, NULL se ultimo */
} ElemLista;

typedef ElemLista *ListaDiElem;   /* una lista e' il puntatore al primo nodo */
/*@end*/

/*@snip stampa*/
void Stampa(ListaDiElem Lista)
{
   ListaDiElem punt;
   punt = Lista;
   while (punt != NULL)
   {
      printf("%d -> ", punt->info);
      punt = punt->prox;           /* avanzamento di un nodo */
   }
   printf("NULL\n");
}

void StampaRic(ListaDiElem Lista)
{
   if (Lista == NULL)
   {
      printf("NULL\n");
      return;
   }
   printf("%d -> ", Lista->info);
   StampaRic(Lista->prox);
}
/*@end*/

/*@snip ricerca*/
ElemLista *Ricerca(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *cursore;
   cursore = Lista;
   while (cursore != NULL && cursore->info != Elem)
      cursore = cursore->prox;
   return cursore;               /* NULL se Elem e' assente */
}

ElemLista *RicercaRic(ListaDiElem Lista, TipoElemento Elem)
{
   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)
      return Lista;
   return RicercaRic(Lista->prox, Elem);
}
/*@end*/

/*@snip instesta*/
ListaDiElem InsInTesta(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt;
   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;              /* memoria esaurita: lista invariata */
   punt->info = Elem;
   punt->prox = Lista;           /* vale anche per la lista vuota */
   return punt;                  /* il nuovo nodo e' il nuovo primo */
}
/*@end*/

/*@snip insfondo*/
ListaDiElem InsInFondo(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt, *prec;

   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;
   punt->info = Elem;
   punt->prox = NULL;            /* sara' l'ultimo */
   if (Lista == NULL)
      return punt;               /* lista vuota: e' anche il primo */
   prec = Lista;
   while (prec->prox != NULL)    /* fermati SULL'ultimo nodo, non dopo */
      prec = prec->prox;
   prec->prox = punt;
   return Lista;                 /* il primo nodo non e' cambiato */
}

ListaDiElem InsInFondoRic(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt;
   if (Lista == NULL)
   {
      punt = malloc(sizeof(ElemLista));
      if (punt == NULL)
         return NULL;
      punt->info = Elem;
      punt->prox = NULL;
      return punt;
   }
   Lista->prox = InsInFondoRic(Lista->prox, Elem);   /* riaggancio */
   return Lista;
}
/*@end*/

/*@snip insordine*/
ListaDiElem InsInOrdine(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt, *prec, *curs;

   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;
   punt->info = Elem;
   if (Lista == NULL || Elem < Lista->info)   /* va in testa */
   {
      punt->prox = Lista;
      return punt;
   }
   prec = Lista;                 /* invariante: prec->info <= Elem */
   curs = Lista->prox;
   while (curs != NULL && curs->info <= Elem)
   {
      prec = curs;
      curs = curs->prox;
   }
   punt->prox = curs;            /* 1. il nuovo nodo punta al successivo */
   prec->prox = punt;            /* 2. il precedente punta al nuovo nodo */
   return Lista;
}

ListaDiElem InsInOrdineRic(ListaDiElem Lista, TipoElemento Elem)
{
   if (Lista == NULL || Elem < Lista->info)
      return InsInTesta(Lista, Elem);
   Lista->prox = InsInOrdineRic(Lista->prox, Elem);
   return Lista;
}
/*@end*/

/*@snip cancella*/
/* Cancella la prima occorrenza di Elem */
ListaDiElem Cancella(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt, *prec;

   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)              /* si cancella il primo nodo */
   {
      punt = Lista->prox;
      free(Lista);
      return punt;
   }
   prec = Lista;
   punt = Lista->prox;
   while (punt != NULL && punt->info != Elem)
   {
      prec = punt;
      punt = punt->prox;
   }
   if (punt != NULL)                     /* trovato: scavalcalo e liberalo */
   {
      prec->prox = punt->prox;
      free(punt);
   }
   return Lista;
}

ListaDiElem CancellaRic(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt;
   if (Lista == NULL)
      return NULL;                       /* caso base 1: lista vuota */
   if (Lista->info == Elem)              /* caso base 2: e' il primo */
   {
      punt = Lista->prox;
      free(Lista);
      return punt;
   }
   Lista->prox = CancellaRic(Lista->prox, Elem);
   return Lista;
}

/* Variante: cancella TUTTI i nodi con valore Elem */
ListaDiElem CancellaTuttiRic(ListaDiElem Lista, TipoElemento Elem)
{
   ElemLista *punt;
   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)
   {
      punt = Lista->prox;
      free(Lista);
      return CancellaTuttiRic(punt, Elem);   /* continua sul resto */
   }
   Lista->prox = CancellaTuttiRic(Lista->prox, Elem);
   return Lista;
}
/*@end*/

/*@snip dealloca*/
ListaDiElem DeallocaLista(ListaDiElem Lista)
{
   ElemLista *temp;
   while (Lista != NULL)
   {
      temp = Lista->prox;        /* salva il seguito PRIMA della free */
      free(Lista);
      Lista = temp;
   }
   return NULL;
}

ListaDiElem DeallocaListaRic(ListaDiElem Lista)
{
   if (Lista != NULL)
   {
      DeallocaListaRic(Lista->prox);   /* prima il seguito, poi il nodo */
      free(Lista);
   }
   return NULL;
}
/*@end*/

/*@snip inverti*/
/* Inversione "in loco": si girano i puntatori, senza allocare nodi */
ListaDiElem InvertiLista(ListaDiElem Lista)
{
   ElemLista *prec, *curs, *succ;
   prec = NULL;
   curs = Lista;
   while (curs != NULL)
   {
      succ = curs->prox;         /* non perdere il resto della lista */
      curs->prox = prec;         /* gira la freccia */
      prec = curs;
      curs = succ;
   }
   return prec;                  /* l'ex ultimo nodo e' il nuovo primo */
}

ListaDiElem InvertiListaRic(ListaDiElem Lista)
{
   ListaDiElem resto;
   if (Lista == NULL || Lista->prox == NULL)
      return Lista;
   resto = InvertiListaRic(Lista->prox);   /* inverte dal secondo in poi */
   Lista->prox->prox = Lista;    /* l'ex secondo (ora ultimo) punta al primo */
   Lista->prox = NULL;           /* il primo diventa l'ultimo */
   return resto;
}
/*@end*/

/*@snip doppiopuntatore*/
/* Stesse operazioni come procedure: si passa l'INDIRIZZO della variabile
   lista (ListaDiElem *), cosi' la funzione puo' modificarla direttamente.
   Chiamata: InsInTestaP(&Lis, 5); */
void InsInTestaP(ListaDiElem *pLista, TipoElemento Elem)
{
   ElemLista *punt;
   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return;
   punt->info = Elem;
   punt->prox = *pLista;
   *pLista = punt;
}

void InsInOrdineP(ListaDiElem *pLista, TipoElemento Elem)
{
   if (*pLista == NULL || Elem < (*pLista)->info)
      InsInTestaP(pLista, Elem);
   else
      InsInOrdineP(&((*pLista)->prox), Elem);   /* indirizzo del campo prox */
}
/*@end*/

/*@snip esempi*/
/* Lunghezza, somma e "e' ordinata?" */
int Lunghezza(ListaDiElem L)
{
   if (L == NULL)
      return 0;
   return 1 + Lunghezza(L->prox);
}

int Ordinata(ListaDiElem L)
{
   if (L == NULL || L->prox == NULL)
      return 1;
   if (L->info > L->prox->info)
      return 0;
   return Ordinata(L->prox);
}

/* Fusione di due liste ordinate SENZA allocare: si riusano i nodi */
ListaDiElem Fondi(ListaDiElem A, ListaDiElem B)
{
   if (A == NULL) return B;
   if (B == NULL) return A;
   if (A->info <= B->info)
   {
      A->prox = Fondi(A->prox, B);
      return A;
   }
   B->prox = Fondi(A, B->prox);
   return B;
}

/* Elimina i duplicati consecutivi (es. 1 1 2 2 2 3 1 -> 1 2 3 1) */
void EliminaDuplicati(ListaDiElem L)
{
   ElemLista *tmp;
   while (L != NULL && L->prox != NULL)
   {
      if (L->info == L->prox->info)
      {
         tmp = L->prox;
         L->prox = tmp->prox;
         free(tmp);            /* L non avanza: il nuovo successivo va controllato */
      }
      else
         L = L->prox;
   }
}
/*@end*/

/*@snip invertiinput*/
/* Inverte una sequenza letta usando una lista come pila */
void InvertiLetti(void)
{
   ListaDiElem Lista = NULL;
   int n;
   scanf("%d", &n);
   while (n >= 0)
   {
      Lista = InsInTesta(Lista, n);   /* l'ultimo letto finisce in testa */
      scanf("%d", &n);
   }
   Stampa(Lista);
   Lista = DeallocaLista(Lista);
}
/*@end*/

int main(void)
{
   ListaDiElem L = NULL, A = NULL, B = NULL;
   int v[7] = {5, 2, 8, 2, 9, 1, 5};
   int i;

   for (i = 0; i < 7; i++)
      L = InsInOrdine(L, v[i]);
   Stampa(L);
   L = DeallocaListaRic(L);
   for (i = 0; i < 7; i++)
      L = InsInOrdineRic(L, v[i]);
   StampaRic(L);
   printf("%d %d\n", Ricerca(L, 8) != NULL, RicercaRic(L, 7) != NULL);
   L = Cancella(L, 1);
   L = Cancella(L, 9);
   L = CancellaRic(L, 5);
   Stampa(L);
   L = CancellaTuttiRic(L, 2);
   Stampa(L);
   L = DeallocaLista(L);
   for (i = 0; i < 7; i++)
      L = InsInFondo(L, v[i]);
   L = InsInFondoRic(L, 42);
   Stampa(L);
   L = InvertiLista(L);
   Stampa(L);
   L = InvertiListaRic(L);
   Stampa(L);
   printf("%d %d\n", Lunghezza(L), Ordinata(L));
   L = DeallocaLista(L);
   InsInTestaP(&L, 3);
   InsInOrdineP(&L, 7);
   InsInOrdineP(&L, 1);
   InsInOrdineP(&L, 4);
   Stampa(L);
   for (i = 6; i >= 0; i -= 2) A = InsInTesta(A, i);
   for (i = 7; i >= 1; i -= 3) B = InsInTesta(B, i);
   A = Fondi(A, B);
   Stampa(A);
   A = InsInTesta(A, 0);
   A = InsInOrdine(A, 4);
   A = InsInOrdine(A, 4);
   EliminaDuplicati(A);
   Stampa(A);
   A = DeallocaLista(A);
   L = DeallocaLista(L);
   InvertiLetti();
   return 0;
}
