#ifndef GRAPHEPRIM_H_INCLUDED
#define GRAPHEPRIM_H_INCLUDED
#include "ELTARTPRIM.h"
#include "GRAPHE.h"
/* Cree un graphe vide pouvant contenir V articles */
grapheReseau creerGraphe(int V);
/* Charge un graphe depuis un fichier au format defini ci-dessus */
grapheReseau chargerGraphe(char *filename);
/* Detruit le graphe et libere toute la memoire allouee */
void detruireGraphe(grapheReseau g);
/* Ajoute un article dans le graphe */
/* Retourne 1 si succes, 0 sinon */
int ajouterArticle(grapheReseau g, ELEMENT art);
/* Supprime un article et toutes ses citations */
/* entrantes et sortantes */
/* Retourne 1 si succes, 0 sinon */
int supprimerArticle(grapheReseau g, int idArt);
/* Ajoute la citation orientee src -> dest */
/* (l’article src cite l’article dest) */
/* Retourne 1 si succes, 0 sinon */
int ajouterCitation(grapheReseau g, int idSrc, int idDest);
/* Supprime la citation orientee src -> dest */
/* Retourne 1 si succes, 0 sinon */
int supprimerCitation(grapheReseau g, int idSrc, int idDest);
/* Affiche le graphe */
void afficherGraphe(grapheReseau g);


#endif // GRAPHEPRIM_H_INCLUDED
