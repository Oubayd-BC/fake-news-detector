#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "ELTARTICLE.h"
#include "ELTARTPRIM.h"
#include "LSTARTPRIM.h"
#include "GRAPHEPRIM.h"
#include "fakesdb.h"

void articlesCites(grapheReseau g, int idSrc){
    int i;
    for(i =1;i<=g->adjList[idSrc]->lg;i++)
        printf("\n  -->%s",g->adjList[idSrc]->elements[i]->titre);

}
void articlesCitants(grapheReseau g, int idDest){
    int i,j;
    for(i=0;i<g->V;i++){
        for(j=1;j<=g->adjList[i]->lg;j++){
            ELEMENT e= recuperer(g->adjList[i],j);
            if(e->id==idDest){
                printf(" -->%s\n",g->articles[i]->titre);
            }
    }
    }
}
void sourcesOriginales(grapheReseau g){
    int i;
    for(i=0;i<g->V;i++){
        if(g->adjList[i]->lg==0){
            printf("--> %s ( ne cite personne)\n",g->articles[i]->titre);
        }
    }


}
void articlesIsoles(grapheReseau g){
    int r,idDest;
    for(r=0;r<g->V;r++){
        idDest=g->articles[r]->id;
        int test=0,i=0;
        while((i<g->V)&&(!(test))){
            int j=1;
            while((j<=g->adjList[i]->lg)&&(!(test))){
                ELEMENT e= recuperer(g->adjList[i],j);
                if(e->id==idDest){
                    test=1;
                }
                else
                    j++;
            }
            i++;
        }
        if(!(test))
            printf("--> %s ( non cite par  personne)\n",g->articles[r]->titre);
    }
}
int maximum(grapheReseau g){
    int max=0,i;
    for(i=0;i<g->V;i++){
        if(g->degre_in[i]>max){
            max=g->degre_in[i];
        }
    }
    return max;
}
ELEMENT articlePlusCite(grapheReseau g){
    int i;
    int maxi=maximum(g);
    ELEMENT max=elementCreer();
    for(i=0;i<g->V;i++){
        if(g->degre_in[i]==maxi){
            printf("\n    -->%s  (cite par %i articles)",g->articles[i]->titre,maxi);
            max=g->articles[i];
        }
    }
    return max;

}
int comparerDates(ELEMENT art1, ELEMENT art2){
    return elementComparer(art1,art2);
}
void trierParDate(grapheReseau g){
    int i,j;
    ELEMENT Tcopie[g->V];
    for(i=0;i<g->V;i++){
        Tcopie[i]=g->articles[i];}
    for(i=0;i<g->V-1;i++){
        int min=i;
        for(j=i+1;j<g->V;j++){
            if (comparerDates(Tcopie[j],Tcopie[min])<0)
                min=j;
        }
        ELEMENT e=Tcopie[i];
        Tcopie[i]=Tcopie[min];
        Tcopie[min]=e;
    }
    for(i=0;i<g->V;i++)
        printf("\n%i. %s        (%02d/%02d/%d %02dh%02d)",i+1,Tcopie[i]->titre,Tcopie[i]->jour,Tcopie[i]->mois,Tcopie[i]->annee,Tcopie[i]->heure,Tcopie[i]->minute);
}
void premierCitant(grapheReseau g, int idDest){
    ELEMENT t[g->V];
    int k=0,i,j;
    for(i=0;i<g->V;i++){
        int j=1,test=0;
        while((!(test))&& (j<=g->adjList[i]->lg)){
            ELEMENT e=recuperer(g->adjList[i],j);
            if (e->id==idDest)
                test=1;
            else
                j++;

        }
        if (test){
            t[k]=g->articles[i];
            k++;}
    }
    for(i=0;i<k-1;i++){
        int min=i;
        for(j=i+1;j<k;j++){
            if (comparerDates(t[j],t[min])<0)
                min=j;
        }
        ELEMENT e=t[i];
        t[i]=t[min];
        t[min]=e;
    }

    char ch[100],ch1[100];
    ch[0]='\0';
    for(i=1;i<k;i++){
        sprintf(ch1,", avant %s %02ih%02i",t[i]->titre,t[i]->heure,t[i]->minute);
        strcat(ch,ch1);
    }
    printf("\n%s (%02i/%02i/%02i %02ih%02i) %s",t[0]->titre,t[0]->jour,t[0]->mois,t[0]->annee,t[0]->heure,t[0]->minute,ch);


}
int cite(LISTE L, ELEMENT *T2, int k){
    int test=0, i=1;
    while(!test && (i<=L->lg)){
        ELEMENT e = recuperer(L, i);
        int j=0;
        while(!test && (j<=k)){
            if(e->id == T2[j]->id)
                test=1;
            else
                j++;
        }
        i++;
    }
    return test;
}

void chainePropagation(grapheReseau g, int idSrc){
    int i,j;
    ELEMENT Tcopie[g->V],T2[g->V];
    for(i=0;i<g->V;i++)
        Tcopie[i]=g->articles[i];
    for(i=0;i<g->V-1;i++){
        int min=i;
        for(j=i+1;j<g->V;j++)
            if(comparerDates(Tcopie[j], Tcopie[min]) < 0)
                min=j;
        ELEMENT e=Tcopie[i];
        Tcopie[i]=Tcopie[min];
        Tcopie[min]=e;
    }
    int k=0;
    T2[k] = g->articles[idSrc];
    printf("%s (%02d/%02d/%d %02dh%02d)\n",g->articles[idSrc]->titre,g->articles[idSrc]->jour,g->articles[idSrc]->mois,g->articles[idSrc]->annee,g->articles[idSrc]->heure,g->articles[idSrc]->minute);
    for(i=0;i<g->V;i++){
        if(Tcopie[i]->id!=idSrc){
            if(cite(g->adjList[Tcopie[i]->id], T2, k)){
                T2[k] = Tcopie[i];
                k++;
                printf("--> cite par %s (%02d/%02d/%d %02dh%02d)\n",Tcopie[i]->titre,Tcopie[i]->jour, Tcopie[i]->mois,Tcopie[i]->annee,Tcopie[i]->heure, Tcopie[i]->minute);
            }
        }
    }
}
void simulerPropagation(grapheReseau g, int idSrc){
    int i,j;
    LISTE inverse[g->V];
    for(i=0;i<g->V; i++)
        inverse[i]=listeCreer();
    for(i=0;i<g->V;i++){
        for(j=1;j<=g->adjList[i]->lg;j++){
            ELEMENT e=recuperer(g->adjList[i],j);
            inserer(inverse[e->id],g->articles[i],listeTaille(inverse[e->id])+1);
        }
    }

int T[g->V];
    int s=1,niveau=0;
    for(i=0;i<g->V;i++)
        T[i]=0;
    T[idSrc]=1;

    LISTE file=listeCreer();
    inserer(file, g->articles[idSrc], listeTaille(file) + 1);
    printf("Niveau 0 : %s\n", g->articles[idSrc]->titre);
    int taille_niveau=1;

    while(listeTaille(file)!=0&&taille_niveau > 0){
        int taille_suivant=0;
        int premier=1;
        int n;
        for(n=0;n<taille_niveau;n++){
            ELEMENT e =recuperer(file,1);
            supprimer(file,1);
            for(i=1;i<=inverse[e->id]->lg;i++){
                ELEMENT voisin = recuperer(inverse[e->id],i);
                int t=voisin->id;
                if(T[t]==0){
                    inserer(file, g->articles[t], listeTaille(file) + 1);
                    T[t]=1;
                    s++;
                    taille_suivant++;
                    if(premier){
                        printf("Niveau %d : ",niveau+1);
                        premier=0;
                    }
                    printf("%s",g->articles[t]->titre);
                }
            }
        }
        if(!premier) printf("\n");
        niveau++;
        taille_niveau = taille_suivant;
    }
    printf("%d niveaux, %d articles atteints.\n", niveau,s);
    listeDetruire(file);
    for(i = 0; i < g->V; i++)
        listeDetruire(inverse[i]);
}
void articlesAccessibles(grapheReseau g, int idSrc){
    int T[g->V];
    int i,r,s,x;
    for(i=0;i<g->V;i++){
        T[i]=0;
    }
    T[idSrc]=1;
    LISTE file=listeCreer();
    x=inserer(file,g->articles[idSrc], listeTaille(file)+1);
    r=0;
    s=1;
    printf("%s\n",g->articles[idSrc]->titre);
    while(listeTaille(file)!=0){
        ELEMENT e=recuperer(file, 1);
        int x=supprimer(file, 1);
        r++;

        for(i=1; i<=g->adjList[e->id]->lg; i++){
            ELEMENT voisin = recuperer(g->adjList[e->id], i);
            int t = voisin->id;
        if (T[t]==0){
            x=inserer(file,g->articles[t], listeTaille(file)+1);
            T[t]=1;
            s++;
            printf("%s\n",g->articles[t]->titre);
        }}
    }
}

int max(int x,int y){
    if (x<y)
        return y;
    else
        return x;
}
void minuscule(char ch[], char ch1[], int taille){
    int i;
    for(i = 0; i < (int)strlen(ch) && i < taille - 1; i++)
        ch1[i] = tolower((unsigned char)ch[i]);
    ch1[i] = '\0';
}

int analyserArticle(ELEMENT art){

    int s=0,i,j;
    char titre[100];
    minuscule(art->titre,titre,100);
    for(i=0;i<6;i++){
        if(strstr(titre,BASE_FAKES[i])!=NULL){
            s=s+40;
        }

    }

    for(j=0;j<8;j++){
        if (strstr(titre,MOTS_SUSPECTS[j])!=NULL){
            s=s+10;

        }

    }

    art->score_fiabilite=max(0,100-s);
    return s;}

void analyserReseau(grapheReseau g){
    int i,j,s;
    for(i=0;i<g->V;i++){
        int x =analyserArticle(g->articles[i]);
        if(g->articles[i]->score_fiabilite<40){
            printf("\n[SUSPECT] %s     (score:%i)  ",g->articles[i]->titre,g->articles[i]->score_fiabilite);
            int s=0,j;
            char titre[40];
            minuscule(g->articles[i]->titre,titre,100);
            for(j=0; j<6; j++){
            if (strstr(titre,BASE_FAKES[j])!= NULL){
                printf("'%s'",BASE_FAKES[j]);
            }}
            printf("mots:");
            for(j=0; j<8; j++){
                if (strstr(titre,MOTS_SUSPECTS[j])!= NULL){
                    printf("'%s'",MOTS_SUSPECTS[j]);
                }
            }

        }
        else if((g->articles[i]->score_fiabilite>=40)&&(g->articles[i]->score_fiabilite<=69)){
            printf("\n[DOUTEUX] %s    (score:%i)",g->articles[i]->titre,g->articles[i]->score_fiabilite);
        }
        else
            printf("\n[FIABLE] %s     (score:%i)",g->articles[i]->titre,g->articles[i]->score_fiabilite);

    }
}
void articlesSuspectsCites(grapheReseau g){
    int i,s;
    ELEMENT T[g->V];
    int k=0;
    for(i=0;i<g->V;i++){
        int x =analyserArticle(g->articles[i]);
        if(g->articles[i]->score_fiabilite<40){
            T[k]=g->articles[i];
            k++;
        }
    }
    int max=0;
    ELEMENT emax=elementCreer();
    for(i=0;i<k;i++){
        if (g->degre_in[T[i]->id]>max){
            max=g->degre_in[T[i]->id];
            emax=T[i];
        }
    }
    printf("%s (score:%i, cite par %i articles)",emax->titre,emax->score_fiabilite,max);

}
void simulerSuppression(grapheReseau g, int idArt){
    char ch[300]="", ch1[100]="";
    int i, j, k=0, nb_cites=0;
    printf("Suppression de %s :\n", g->articles[idArt]->titre);

    strcpy(ch, "- Etait cite par : ");
    for(i=0; i<g->V; i++){
        for(j=1; j<=g->adjList[i]->lg; j++){
            ELEMENT e = recuperer(g->adjList[i], j);
            if(e->id == idArt){
                sprintf(ch1, "%s, ", g->articles[i]->titre);
                strcat(ch, ch1);
                k++;
            }
        }
    }
    printf("%s (%d)\n",ch,k);

    strcpy(ch, "- Citait : ");
    for(i=1; i<=g->adjList[idArt]->lg; i++){
        ELEMENT e = recuperer(g->adjList[idArt], i);
        sprintf(ch1, "%s, ", e->titre);
        strcat(ch, ch1);
        nb_cites++;
    }
    printf("%s (%d)\n", ch, nb_cites);

    supprimerArticle(g, idArt);

    LISTE copie[g->V];
    for(i=0; i<g->V; i++)
        copie[i] = listeCopier(g->adjList[i]);


    strcpy(ch, "- Articles deconnectes : ");
    int deconnecte[g->V];
    for(i=0; i<g->V; i++) deconnecte[i]=0;

    int changed=1;
    while(changed){
        changed=0;
        for(i=0; i<g->V; i++){
            if(!deconnecte[i] && copie[i]->lg==0 && g->articles[i]!=NULL){
                sprintf(ch1, "%s, ", g->articles[i]->titre);
                strcat(ch, ch1);
                deconnecte[i]=1;
                changed=1;

                for(j=0; j<g->V; j++){
                    int r;
                    for(r=1; r<=copie[j]->lg; r++){
                        ELEMENT e = recuperer(copie[j], r);
                        if(e->id == i){
                            supprimer(copie[j], r);

                        }
                    }
                }
            }
        }
    }
    printf("%s\n", ch);


    for(i=0; i<g->V; i++)
        listeDetruire(copie[i]);
}
int neutraliserPropagation(grapheReseau g, int idSrc, int idDest){
    int i, j, nb=0;
    int valide=0;

    char titreSrc[100], titreDest[100];
    strcpy(titreSrc,g->articles[idSrc]->titre);
    strcpy(titreDest,g->articles[idDest]->titre);

    while(!valide){

        LISTE inverse[g->V];
        for(i=0; i<g->V; i++)
            inverse[i] = listeCreer();
        for(i=0; i<g->V; i++){
            for(j=1; j<=g->adjList[i]->lg; j++){
                ELEMENT e = recuperer(g->adjList[i], j);
                inserer(inverse[e->id], g->articles[i],listeTaille(inverse[e->id])+1);
            }
        }

        int T[g->V];
        for(i=0; i<g->V; i++) T[i]=0;
        T[idDest]=1;

        LISTE file = listeCreer();
        inserer(file, g->articles[idDest], listeTaille(file)+1);

        int test1=0;
        int idSupp=-1;

        while(listeTaille(file)!=0 && !test1){
            ELEMENT e = recuperer(file, 1);
            supprimer(file, 1);

            for(i=1; i<=inverse[e->id]->lg && !test1; i++){
                ELEMENT voisin = recuperer(inverse[e->id], i);
                int t = voisin->id;
                if(T[t]==0){
                    T[t]=1;
                    if(t==idSrc){

                        idSupp = e->id;
                        test1=1;
                    } else {
                        inserer(file, g->articles[t],listeTaille(file)+1);
                    }
                }
            }
        }
        listeDetruire(file);

        for(i=0; i<g->V; i++)
            listeDetruire(inverse[i]);


        if(!test1){
            valide=1;
        } else if(idSupp==idSrc || idSupp==idDest || idSupp==-1){
            valide=1;
        } else {

            printf("Article supprime : %s (score:%d)\n",g->articles[idSupp]->titre,g->articles[idSupp]->score_fiabilite);
            int x=supprimerArticle(g,idSupp);
            nb++;
        }
    }

    printf("Plus aucun chemin de %s vers %s.\n",
        titreSrc, titreDest);
    printf("Nombre d'articles supprimes : %d\n", nb);

    return nb;
}
void chaineCitationSuspects(grapheReseau g, int seuil){
    int i,j,nb=0;
    for(i=1;i<=g->V;i++){

        if(g->articles[i]->score_fiabilite<seuil){
            for(j=1;j<(g->adjList[i]->lg);j++){
                if(g->adjList[i]->elements[j]->score_fiabilite<seuil){

                    nb++;
                    printf("%s cite %s\n",g->adjList[i]->elements[j]->titre,g->articles[i]->titre);
                }
            }
        }

    }

    printf("Le nombre total de paires trouve :%i",nb);

}


int main()
{
    int num;
    char fn[40];
    int seuil;
    grapheReseau g;
    ELEMENT e;
    int idArt,idSrc,idDes;
    do{
    printf("\n===== Reseau d'Information =====\n");
    printf("1. Charger un reseau depuis un fichier\n");
    printf("2. Ajouter un article                 \n");
    printf("3. Ajouter une citation               \n");
    printf("4. Supprimer un article               \n");
    printf("5. Supprimer une citation              \n");
    printf("6. Afficher le reseau\n");
    printf("7. Articles cites par un article\n");
    printf("8. Articles qui citent un article\n");
    printf("9. Sources originales / articles isoles\n");
    printf("10. Article le plus cite\n");
    printf("11. Trier par date de publication\n");
    printf("12. Premier article citant\n");
    printf("13. Chaine de propagation\n");
    printf("14. Simuler la propagation (BFS)\n");
    printf("15. Analyser les articles (fake news)\n");
    printf("16. Articles suspects les plus cites\n");
    printf("17. [BONUS] Simuler la suppression d'un article\n");
    printf("18. [BONUS] Neutraliser une propagation\n");
    printf("0.  Quitter\n");
    printf("\n CHOISIR: ");
    scanf("%d", &num);
    switch(num){
            case 1:

                printf("Donner le nom du fichier : ");
                while(getchar() != '\n');
                fgets(fn,40,stdin);
                fn[strcspn(fn, "\r\n")] = '\0';
                g=chargerGraphe(fn);
                break;
            case 2:{
                ELEMENT e = elementCreer();
                elementLire(&e);
                if(ajouterArticle(g,e))
                    printf("\nAjout d'article avec succes");
                else
                    printf("\nechec d'ajout");
                break;}
            case 3:
                printf("\nDonner l'identifiant de l'article source :");
                scanf("%i",&idSrc);
                printf("\nDonner l'identifiant de l'article destinateur :");
                scanf("%i",&idDes);
                if(ajouterCitation(g,idSrc,idDes))
                    printf("\nAjout de citation avec succes");
                else
                    printf("\nechec d'ajout");
                break;
            case 4:
                printf("\nDonner l'identifiant de l'article a supprimer :");
                scanf("%i",&idArt);
                printf("\nSuppression d'article avec succes");
                int x=supprimerArticle(g,idArt);

                break;
            case 5:
                printf("\nDonner l'identifiant de l'article source :");
                scanf("%i",&idSrc);
                printf("\nDonner l'identifiant de l'article destinateur :");
                scanf("%i",&idDes);
                if(supprimerCitation(g,idSrc,idDes))
                    printf("\nSuppression de citation avec succes");
                else
                    printf("\nechec de suppression");
                break;
            case 6:
                printf("\n");

                afficherGraphe(g);
                break;
            case 7:
                printf("\nDonner l'identifiant de l'article source :");
                scanf("%i",&idSrc);
                articlesCites(g,idSrc);
                break;
            case 8:
                printf("\nDonner l'identifiant de l'article destinateur :");
                scanf("%i",&idDes);
                articlesCitants(g,idDes);
                break;
            case 9:
                sourcesOriginales(g);
                articlesIsoles(g);
                break;
            case 10:
                e = articlePlusCite(g);
                break;
            case 11:
                trierParDate(g);
                break;
            case 12:
                printf("\nDonner l'identifiant de l'article destinateur :");
                scanf("%i",&idDes);
                premierCitant(g,idDes);
                break;
            case 13:
                printf("\nDonner l'identifiant de l'article source :");
                scanf("%i",&idSrc);
                chainePropagation(g,idSrc);
                break;
            case 14:
                printf("\nDonner l'identifiant de l'article source :");
                scanf("%i",&idSrc);
                simulerPropagation(g,idSrc);
                break;
            case 15:
                analyserReseau(g);
                break;
            case 16:
                articlesSuspectsCites(g);
                break;
            case 17:
                printf("\nDonner l'identifiant de l'article a supprimer :");
                scanf("%i",&idArt);
                simulerSuppression(g, idArt);
                break;
            case 18:
                printf("\nDonner l'identifiant de l'article source :");
                scanf("%i",&idSrc);
                printf("\nDonner l'identifiant de l'article destinateur :");
                scanf("%i",&idDes);
                int nb=neutraliserPropagation(g,idSrc,idDes);

                break;
            case 19:
                printf("Donner le seuil");
                scanf("%s",seuil);
                chaineCitationSuspects(g,seuil);
            case 0:
                printf("|                    AU REVOIR!                            |\n");
                return 0;
            default:
                printf("\nCHOIX INVALIDE! VEUILLEZ CHOISIR 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 OU 19");
                printf("\nAppuyez sur Entree pour continuer...");
                getchar();
                printf("\n");
        }
        } while(num != 0);
}
