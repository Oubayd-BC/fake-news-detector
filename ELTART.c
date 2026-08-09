#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ELTARTICLE.h"
#include "ELTARTPRIM.h"

ELEMENT elementCreer (void) {
ELEMENT L;
L = (ELEMENT) malloc(sizeof(articleStruct));
return L;
}
void elementDetruire (ELEMENT elt) {
free (elt);}
void elementLire(ELEMENT* elt) {
char x;
printf(" \nDonnez l'identifiant de l'article :") ;
scanf("%d",&((*elt)->id));
printf(" \nDonnez le titre de l'article :") ;
fgets((*elt)->titre, 100, stdin);
getchar();
printf(" \nDonnez le source de l'article :") ;
fgets((*elt)->source, 40,stdin);
getchar();
printf(" \nDonnez le score_fiabilite de l'article :") ;
scanf("%i",&(*elt)->score_fiabilite);
printf(" \nDonnez le jour de publication de l'article :") ;
scanf("%d",&((*elt)->jour));
printf(" \nDonnez le mois de publication de l'article :") ;
scanf("%d",&((*elt)->mois));
printf(" \nDonnez l'annee de publication de l'article :") ;
scanf("%d",&((*elt)->annee));
printf(" \nDonnez l'heure de publication de l'article :") ;
scanf("%d",&((*elt)->heure));
printf(" \nDonnez le minute de publication de l'article :") ;
scanf("%d",&((*elt)->minute));
x=getchar();
}
void elementAfficher(ELEMENT elt) {
printf("id = %i , titre = %s , source= %s,score_fiabilite:%i, jour:%i , mois:%i , annee:%i, heure: %i, minute:%i ",
       elt->id,elt->titre,elt->source,elt->score_fiabilite,elt->jour,elt->mois,elt->annee,elt->heure,elt->minute);
}
void elementAffecter(ELEMENT* e1, ELEMENT e2) {
*e1 = e2 ;
}
void elementCopier(ELEMENT *e1, ELEMENT e2) {
(*e1)->id = e2->id;
strcpy((*e1)->titre, e2->titre);
strcpy((*e1)->source, e2->source);
(*e1)->score_fiabilite = e2->score_fiabilite;
(*e1)->jour = e2->jour;
(*e1)->mois = e2->mois;
(*e1)->annee = e2->annee;
(*e1)->heure = e2->heure;
(*e1)->minute = e2->minute;

}
int elementComparer(ELEMENT e1, ELEMENT e2) {
    if(e1->annee>e2->annee)
        return 1;
    else if (e1->annee<e2->annee)
        return -1;
    else{
        if(e1->mois>e2->mois)
            return 1;
        else if (e1->mois<e2->mois)
            return -1;
        else{
            if(e1->jour>e2->jour)
                return 1;
            else if (e1->jour<e2->jour)
                return -1;
            else{
                if(e1->heure>e2->heure)
                    return 1;
                else if (e1->heure<e2->heure)
                    return -1;
                else{
                    if(e1->minute>e2->minute)
                        return 1;
                    else if (e1->minute<e2->minute)
                        return -1;
                    else{
                        return 0;
                    }
                }
            }
        }
    }
}
