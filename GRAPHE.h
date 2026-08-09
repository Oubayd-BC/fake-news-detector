#ifndef GRAPHE_H_INCLUDED
#define GRAPHE_H_INCLUDED
#include "ELTARTICLE.h"
#include "LSTARTPRIM.h"
#include "LSTART.h"
typedef struct {
int V;
ELEMENT *articles;
LISTE *adjList;
int *degre_in;

} *grapheReseau;

#endif // GRAPHE_H_INCLUDED
