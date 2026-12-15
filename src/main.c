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
#define FICHIER_ERREURS "resultats/erreurs_epoques.csv"
#define FICHIER_PREDICTIONS "resultats/predictions_test.csv"
#define FICHIER_POIDS "resultats/poids_finaux.txt"
#define TAILLE_SAISIE 64



/*Tout l'etat du programme est dans cette structure (pas de variable globale) */
typedef struct Contexte{

Dataset tout;
Dataset train;
Dataset test;
Normalisation nz;
Reseau *reseau;
Hyperparametres hp;
int donnees_pretes;
int modele_pret;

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


/*Lit un nombre reel au clavier avec fgets puis sscanf */
/*Parametres : message a afficher, valeur ou ranger le nombre lu */
/*Retour : 1 si un nombre a ete lu, 0 sinon */
int lire_reel(const char *message, double *valeur){

    char saisie[TAILLE_SAISIE];

    printf("%s", message);
    if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL){
        return 0;
    }
    if (sscanf(saisie, "%lf", valeur) != 1){
        return 0;
    }
    return 1;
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
    else {
        /*nouveau melange : le reseau a peut etre deja vu des lignes du nouveau test, on repart de zero */
        reseau_initialiser(ctx->reseau);
    }
    ctx->modele_pret = 0;

    printf("Donnees pretes\n");
    return 0;
}


/*Entraine le reseau et ecrit l'erreur de chaque epoque dans resultats/ */
/*Parametre : ctx le contexte */
void etape_entrainer(Contexte *ctx){

    printf("Entrainement : %d epoques, eta = %.2f\n", ctx->hp.nb_epoques, ctx->hp.eta);

    if (entrainer(ctx->reseau, &ctx->train, &ctx->test, &ctx->hp, FICHIER_ERREURS) != 0){
        printf("Erreur pendant l'entrainement\n");
        return;
    }
    ctx->modele_pret = 1;
    printf("Erreurs par epoque dans %s\n", FICHIER_ERREURS);
}


/*Evalue le reseau sur le jeu de test et affiche RMSE, MAE et R2 en kWh */
/*Parametres : ctx le contexte, fichier ou ecrire les predictions (NULL = pas de fichier) */
/*Retour : les metriques */
Metriques etape_evaluer(Contexte *ctx, const char *fichier){

    if (ctx->modele_pret == 0){
        printf("Attention : le reseau n'est pas encore entraine\n");
    }

    Metriques m = evaluer(ctx->reseau, &ctx->test, &ctx->nz, fichier);
    printf("RMSE = %.2f kWh | MAE = %.2f kWh | R2 = %.3f\n", m.rmse, m.mae, m.r2);

    if (m.rmse < SEUIL_RMSE_KWH){
        printf("Objectif RMSE < %.0f kWh : atteint\n", SEUIL_RMSE_KWH);
    }
    else {
        printf("Objectif RMSE < %.0f kWh : pas atteint\n", SEUIL_RMSE_KWH);
    }
    return m;
}


/*Demande les 5 valeurs des capteurs au clavier et affiche la conso predite */
/*Parametre : ctx le contexte (reseau entraine ou charge) */
void predire_clavier(Contexte *ctx){

    const char *messages[NB_ENTREES] = {
        "Temperature interieure (C) : ",
        "Temperature exterieure (C) : ",
        "Humidite (%) : ",
        "Luminosite (lux) : ",
        "Presence (0 ou 1) : "
    };
    double brut[NB_ENTREES];

    for (int k = 0; k < NB_ENTREES; k++){
        int ok = lire_reel(messages[k], &brut[k]);
        /*la presence doit valoir 0 ou 1 */
        if (ok && k == 4 && brut[k] != 0 && brut[k] != 1){
            ok = 0;
        }
        if (ok == 0){
            printf("Valeur invalide, prediction annulee\n");
            return;
        }
    }

    printf("Consommation predite : %.1f kWh\n", predire_kwh(ctx->reseau, brut, &ctx->nz));
}


/*Recharge un modele deja entraine depuis resultats/poids_finaux.txt */
/*Parametre : ctx le contexte */
void charger_modele(Contexte *ctx){

    if (ctx->reseau == NULL){
        ctx->reseau = reseau_creer(ACTIVATION_DEFAUT);
        if (ctx->reseau == NULL){
            printf("Erreur d'allocation du reseau\n");
            return;
        }
    }
    if (reseau_charger(ctx->reseau, &ctx->nz, FICHIER_POIDS) == 0){
        ctx->modele_pret = 1;
    }
}


/*Mode sans menu (./energie --auto) : prepare, entraine, evalue et sauvegarde */
/*Parametre : ctx le contexte */
/*Retour : EXIT_SUCCESS si RMSE < SEUIL_RMSE_KWH, EXIT_FAILURE sinon */
int mode_auto(Contexte *ctx){

    if (preparer_donnees(ctx) != 0){
        return EXIT_FAILURE;
    }

    /*le fichier des predictions sera ecrase par l'evaluation apres apprentissage */
    printf("--- Avant apprentissage ---\n");
    etape_evaluer(ctx, FICHIER_PREDICTIONS);

    printf("--- Apprentissage ---\n");
    etape_entrainer(ctx);
    if (ctx->modele_pret == 0){
        return EXIT_FAILURE;
    }

    printf("--- Apres apprentissage ---\n");
    Metriques m = etape_evaluer(ctx, FICHIER_PREDICTIONS);

    if (reseau_sauvegarder(ctx->reseau, &ctx->nz, ctx->hp.nb_epoques, ctx->hp.eta, FICHIER_POIDS) != 0){
        return EXIT_FAILURE;
    }
    printf("Resultats dans le dossier resultats/\n");

    if (m.rmse < SEUIL_RMSE_KWH){
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}


/*Affiche le menu principal */
void afficher_menu(void){
    printf("\n===== EcoSmart : reseau de neurones 5-8-4-1 =====\n");
    printf("1. Charger et preparer les donnees\n");
    printf("2. Afficher le reseau (poids, BFS, DFS)\n");
    printf("3. Demo : une iteration detaillee\n");
    printf("4. Entrainer le reseau\n");
    printf("5. Evaluer sur le jeu de test\n");
    printf("6. Sauvegarder les poids\n");
    printf("7. Predire une consommation (saisie clavier)\n");
    printf("8. Charger un modele sauvegarde\n");
    printf("0. Quitter\n");
    printf("Votre choix : ");
}


int main(int argc, char *argv[]){

    Contexte ctx;
    memset(&ctx, 0, sizeof(Contexte));
    ctx.hp.nb_epoques = NB_EPOQUES;
    ctx.hp.eta = TAUX_APPRENTISSAGE;
    ctx.hp.affichage = AFFICHAGE_TOUS_LES;

    /*une seule fois, pour avoir toujours le meme melange et les memes poids */
    srand(GRAINE);

    /*./energie --auto : tout s'enchaine sans menu (pour la demo et les tests) */
    if (argc > 1 && strcmp(argv[1], "--auto") == 0){
        int code = mode_auto(&ctx);
        liberer_donnees(&ctx);
        reseau_liberer(ctx.reseau);
        return code;
    }

    int choix = -1;
    while (choix != 0){

        afficher_menu();
        choix = lire_choix();

        if (choix == 1){
            preparer_donnees(&ctx);
        }
        else if (choix >= 2 && choix <= 6 && ctx.donnees_pretes == 0){
            printf("Chargez d'abord les donnees (choix 1)\n");
        }
        else if (choix == 2){
            reseau_afficher(ctx.reseau);
            graphe_afficher_infos(ctx.reseau);
            graphe_parcours_bfs(ctx.reseau);
            graphe_parcours_dfs(ctx.reseau, 0);
        }
        else if (choix == 3){
            /*la demo modifie les poids : on la fait sur une copie du reseau */
            Reseau copie = *ctx.reseau;
            demo_une_iteration(&copie, &ctx.train.tab[0], ctx.hp.eta);
        }
        else if (choix == 4){
            etape_entrainer(&ctx);
        }
        else if (choix == 5){
            etape_evaluer(&ctx, FICHIER_PREDICTIONS);
        }
        else if (choix == 6){
            if (ctx.modele_pret == 0){
                printf("Entrainez d'abord le reseau (choix 4)\n");
            }
            else if (reseau_sauvegarder(ctx.reseau, &ctx.nz, ctx.hp.nb_epoques, ctx.hp.eta, FICHIER_POIDS) == 0){
                printf("Poids sauvegardes dans %s\n", FICHIER_POIDS);
            }
        }
        else if (choix == 7){
            if (ctx.modele_pret == 0){
                printf("Entrainez (choix 4) ou chargez (choix 8) un modele d'abord\n");
            }
            else {
                predire_clavier(&ctx);
            }
        }
        else if (choix == 8){
            charger_modele(&ctx);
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
