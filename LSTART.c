#include <stdlib.h>
#include <stdio.h>
#include "ELTARTPRIM.h"
#include "LSTARTPRIM.h"

LISTE listeCreer(void) {
    LISTE L;
    L = (LISTE) malloc(sizeof(laStruct));
    if(!L) {
        printf("\nProbleme de memoire");
        exit(0);
    }
    L->lg = 0;
    return L;
}

void listeDetruire(LISTE L){
    free(L);
}

int inserer(LISTE L, ELEMENT e, int pos) {
    int i;
    int succee = 1;
    if(estSaturee(L)){
        printf("\nListe saturee");
        succee = 0;
    } else {
        if((pos < 1) || (pos > L->lg + 1)){
            printf("\nPosition invalide");
            succee = 0;
        } else {
            for(i = L->lg; i >= pos; i--)
                elementAffecter(&L->elements[i+1], L->elements[i]);
            elementAffecter(&L->elements[pos], e);
            (L->lg)++;
        }
    }
    return succee;
}

int supprimer(LISTE L, int pos){
    int i;
    int succee = 1;
    if(estVide(L)){
        printf("\nListe vide");
        succee = 0;
    } else {
        if((pos < 1) || (pos > L->lg)){
            printf("\nPosition invalide");
            succee = 0;
        } else {
            for(i = pos; i <= L->lg; i++)
                elementAffecter(&L->elements[i], L->elements[i+1]);
            (L->lg)--;
        }
    }
    return succee;
}


ELEMENT recuperer(LISTE L, int pos) {
    if(estVide(L)){
        printf("\nListe vide");
        return NULL;
    }
    if((pos < 1) || (pos > L->lg)){
        printf("\nPosition invalide");
        return NULL;
    }
    return L->elements[pos];
}

LISTE listeCopier(LISTE L){
    LISTE LR = listeCreer();
    int i;
    ELEMENT elt;
    for(i = 1; i <= L->lg; i++){
        elt = elementCreer();
        elementCopier(&elt, recuperer(L, i));
        inserer(LR, elt, i);
    }
    return LR;
}

int listeComparer(LISTE L1, LISTE L2){
    int test = 1;
    int i = 1;
    if(listeTaille(L1) != listeTaille(L2)) test = 0;
    while((i <= listeTaille(L1)) && test){
        if(elementComparer(recuperer(L1,i), recuperer(L2,i)) != 0)
            test = 0;
        i++;
    }
    return test;
}

void listeAfficher(LISTE L){
    int i;
    for(i = 1; i <= L->lg; i++)
        elementAfficher(L->elements[i]);
}

int estVide(LISTE L){
    return (L->lg == 0);
}

int estSaturee(LISTE L){
    return (L->lg == LongMax);
}

int listeTaille(LISTE L){
    return (L->lg);
}
