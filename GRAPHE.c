#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GRAPHEPRIM.h"
grapheReseau creerGraphe(int V){
    int i;
    grapheReseau g=malloc(sizeof(*g));
    g->V=V;
    g->articles=malloc(V*sizeof(ELEMENT));
    for(i=0; i<V;i++)
        g->articles[i]=elementCreer();
    g->adjList = malloc(V * sizeof(LISTE));
    for(i=0;i<V;i++)
        g->adjList[i]=listeCreer();
    g->degre_in=malloc(V*sizeof(int));
    for(i=0;i<V;i++)
        g->degre_in[i]=0;
    return g;
}
int compterarticles(FILE *f){
    int V=0;
    char ligne[100];
    while(fgets(ligne,sizeof(ligne),f)) {
        if(ligne[0]=='A')
            V++;
    }
    return V;
}
void remplirArt(ELEMENT *A,int V,FILE *f){
    int i=0;
    char ligne[100];
    while(fgets(ligne, sizeof(ligne), f)) {
        if (ligne[0] == 'A'){
        sscanf(ligne,"A %d \"%[^\"]\" %s %d %d %d %d %d %d",&A[i]->id,A[i]->titre,A[i]->source,&A[i]->score_fiabilite,
                &A[i]->jour, &A[i]->mois, &A[i]->annee,&A[i]->heure, &A[i]->minute);
            i++;}
            }

}
void remplirAdj(LISTE *L,ELEMENT *A,FILE *f){//////
    char ligne[100];
    int x,i=0, pos;
    while (fgets(ligne, sizeof(ligne), f)) {
        if (ligne[0] == 'C'){
            sscanf(ligne,"C %d %d",&x,&pos);
            inserer(L[x],A[pos],L[x]->lg+1);}
            i++;}
}
void remplirdegree(int *degre_in,LISTE *L,int V){
    int i, j, r;

    for(i=0; i<V; i++)
        degre_in[i] = 0;
    for(j=0; j<V; j++){
        for(r=1; r<=L[j]->lg; r++){
            ELEMENT e = recuperer(L[j], r);
            degre_in[e->id]++;
        }
    }
}
grapheReseau chargerGraphe(char *fn){
    fn[strcspn(fn, "\r\n")] = '\0';
    FILE *f=fopen(fn,"r");
    if(f==NULL){
        printf("fichier introuvable");
        return NULL;
    }

    else{
        int V=compterarticles(f);
        grapheReseau g=creerGraphe(V);
        g->V=V;
        rewind(f);
        remplirArt(g->articles,g->V,f);
        rewind(f);
        remplirAdj(g->adjList,g->articles,f);
        rewind(f);
        remplirdegree(g->degre_in, g->adjList, g->V);
        fclose(f);
        return g;


    }

}
void detruireGraphe(grapheReseau g){
    int i;
    for(i=0;i<g->V;i++)
        elementDetruire(g->articles[i]);
    for(i=0;i<g->V;i++){
        listeDetruire(g->adjList[i]);
    }
    free(g->articles);
    free(g->adjList);
    free(g->degre_in);
    free(g);
}
int trouve(grapheReseau g,int idDes){
    int i=0,test=0;
    while((!(test))&& (i<=g->V)){
        if(idDes==g->articles[i]->id){
            test=1;
        }
        else
            i++;
    }
    return i;
}
int ajouterArticle(grapheReseau g, ELEMENT art){
    if(art==NULL)
        return 0;
    else{
        g->V++;
        elementAffecter(&g->articles[g->V],art);
        return 1;}
}

int supprimerArticle(grapheReseau g, int idArt) {
    int i=0;
    int test=0,j,r;
    while ((!test) && (i<g->V)) {
        if (idArt==g->articles[i]->id) {
            test=1;
        } else {
            i++;
        }
    }

    if(test){
        for(r=1;r<=g->adjList[i]->lg;r++) {
            ELEMENT cite = recuperer(g->adjList[i], r);
            for (j=0;j<g->V;j++) {
                if(g->articles[j]->id == cite->id) {
                    g->degre_in[j]--;
                }
            }
        }
        for(j=0;j<g->V;j++) {
            int pos=1;
            while (pos <= g->adjList[j]->lg) {
                ELEMENT e = recuperer(g->adjList[j], pos);
                if (e->id == idArt) {
                    supprimer(g->adjList[j], pos);
                    g->degre_in[i]--;
                } else {
                    pos++;
                }
            }
        }
        listeDetruire(g->adjList[i]);
        elementDetruire(g->articles[i]);
        for (j=i;j<=g->V-2;j++) {
            g->articles[j]= g->articles[j + 1];
            g->adjList[j]= g->adjList[j + 1];
            g->degre_in[j]= g->degre_in[j + 1];
        }
        g->articles[g->V-1]=NULL;
        g->adjList[g->V-1]=NULL;
        g->degre_in[g->V-1]= 0;

        g->V--;
    }

    return test;
}
int ajouterCitation(grapheReseau g, int idSrc, int idDest){
    if (inserer(g->adjList[idSrc],g->articles[idDest],g->adjList[idSrc]->lg+1))
        return 1;
    else
        return 0;
}
int supprimerCitation(grapheReseau g, int idSrc, int idDest){
    int a=trouve(g,idSrc);
    int b=trouve(g,idDest);
    int pos=1;
int test=0;
while((pos<=g->adjList[a]->lg)&&(!(test))) {
    ELEMENT e=recuperer(g->adjList[a],pos);
    if(e->id==idDest) {
        test = 1;
    }
    else
        pos++;
}
    if (test){
    if(supprimer(g->adjList[a],pos)){
        g->degre_in[b]--;
        }
    else
        test=0;}
    return test;
}
void afficherGraphe(grapheReseau g){
    int i=0;
    for(i=0;i<=g->V-1;i++){
        printf("\narticles[%i] -> {",i);
        elementAfficher(g->articles[i]);
        printf("}");
    }
    for(i=0;i<=g->V-1;i++){
        printf("\nadjList[%i] -> {",i);
        listeAfficher(g->adjList[i]);
        printf("}");
    }
    for(i=0;i<=g->V-1;i++){
        printf("\ndegre_in[%i] -> { %i }",i,g->degre_in[i]);
    }

}
