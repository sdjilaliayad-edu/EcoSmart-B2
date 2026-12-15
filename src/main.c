#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "csv.h"
#include "reseau.h"
#include "apprentissage.h"

/*main.c*/
/*Auteur : Roberto HERNANDEZ (chef de projet, integration) */
/*Role : menu du programme, enchaine les modules donnees, reseau et apprentissage */

#define CHEMIN_CSV "data/energie_batiment.csv"
#define TAILLE_SAISIE 64



/*Tout l'etat du programme est dans cette structure (pas de variable globale) */
typedef struct Contexte{

Dataset tout;
Dataset train;
Dataset test;
Normalisation nz;
Reseau *reseau;
int donnees_pretes;

}Contexte;


/*Lit un entier au clavier avec fgets puis sscanf (scanf boucle a l'infini si on tape une lettre) */
/*Retour : l'entier lu, -1 si ce n'est pas un nombre, 0 si l'entree est finie */
int lire_choix(void){

    char saisie[TAILLE_SAISIE];
    int choix;

    if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL){
        return 0;
    }
    if (sscanf(saisie, "%d", &choix) != 1){
        return -1;
    }
    return choix;
}


/*Libere les 3 datasets du contexte */
/*Parametre : ctx le contexte */
void liberer_donnees(Contexte *ctx){
    dataset_liberer(&ctx->tout);
    dataset_liberer(&ctx->train);
    dataset_liberer(&ctx->test);
    ctx->donnees_pretes = 0;
}


/*Charge le csv, melange, separe 80/20 puis normalise avec les bornes du train */
/*Cree aussi le reseau avec des poids aleatoires s'il n'existe pas encore */
/*Parametre : ctx le contexte */
/*Retour : 0 si ok, -1 si erreur */
int preparer_donnees(Contexte *ctx){

    if (ctx->donnees_pretes){
        liberer_donnees(ctx);
    }

    if (csv_charger(CHEMIN_CSV, &ctx->tout) != 0){
        return -1;
    }

    dataset_melanger(ctx->tout.tab, ctx->tout.n);

    if (dataset_separer(&ctx->tout, RATIO_TRAIN, &ctx->train, &ctx->test) != 0){
        dataset_liberer(&ctx->tout);
        return -1;
    }

    normalisation_calculer(&ctx->train, &ctx->nz);
    normalisation_appliquer(&ctx->train, &ctx->nz);
    normalisation_appliquer(&ctx->test, &ctx->nz);
    ctx->donnees_pretes = 1;

    if (ctx->reseau == NULL){
        ctx->reseau = reseau_creer(ACTIVATION_DEFAUT);
        if (ctx->reseau == NULL){
            printf("Erreur d'allocation du reseau\n");
            return -1;
        }
    }

    printf("Donnees pretes\n");
    return 0;
}


/*Affiche le menu principal */
void afficher_menu(void){
    printf("\n===== EcoSmart : reseau de neurones 5-8-4-1 =====\n");
    printf("1. Charger et preparer les donnees\n");
    printf("2. Afficher le reseau (poids, BFS, DFS)\n");
    printf("0. Quitter\n");
    printf("Votre choix : ");
}


int main(){

    Contexte ctx;
    memset(&ctx, 0, sizeof(Contexte));

    /*une seule fois, pour avoir toujours le meme melange et les memes poids */
    srand(GRAINE);

    int choix = -1;
    while (choix != 0){

        afficher_menu();
        choix = lire_choix();

        if (choix == 1){
            preparer_donnees(&ctx);
        }
        else if (choix == 2){
            if (ctx.reseau == NULL){
                printf("Chargez d'abord les donnees (choix 1)\n");
            }
            else {
                reseau_afficher(ctx.reseau);
                graphe_afficher_infos(ctx.reseau);
                graphe_parcours_bfs(ctx.reseau);
                graphe_parcours_dfs(ctx.reseau, 0);
            }
        }
        else if (choix != 0){
            printf("Choix inconnu\n");
        }
    }

    liberer_donnees(&ctx);
    reseau_liberer(ctx.reseau);
    printf("Au revoir\n");
    return 0;
}
