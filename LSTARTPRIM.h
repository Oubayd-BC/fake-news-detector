#ifndef LSTARTPRIM_H_INCLUDED
#define LSTARTPRIM_H_INCLUDED

#include "LSTART.h"

LISTE listeCreer(void);
void listeDetruire(LISTE L);
int inserer(LISTE L, ELEMENT e, int pos);
int supprimer(LISTE L, int pos);
ELEMENT recuperer(LISTE L, int pos);
LISTE listeCopier(LISTE L);
int listeComparer(LISTE L1, LISTE L2);
void listeAfficher(LISTE L);
int estVide(LISTE L);
int estSaturee(LISTE L);
int listeTaille(LISTE L);


#endif // LSTARTPRIM_H_INCLUDED
