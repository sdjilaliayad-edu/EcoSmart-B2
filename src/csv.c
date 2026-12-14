#include<stdio.h>
#include<stdlib.h>
#include "csv.h"

/*csv.c*/
/*Auteur : Roberto HERNANDEZ (Membre 1 - Donnees) */
/*Role : lecture du csv, melange, separation train/test et normalisation min-max */



/*Libere le tableau du dataset et remet tout a zero */
/*Parametre : ds le dataset a liberer */
void dataset_liberer(Dataset *ds){
    free(ds->tab);
    ds->tab = NULL;
    ds->n = 0;
    ds->capacite = 0;
}


/*Charge le fichier csv dans ds, le tableau grandit avec realloc quand il est plein */
/*Parametres : chemin du fichier, ds le dataset a remplir */
/*Retour : 0 si ok, -1 si erreur (fichier ou memoire) */
int csv_charger(const char *chemin, Dataset *ds){

    char ligne[TAILLE_LIGNE];

    ds->n = 0;
    ds->capacite = CAPACITE_INITIALE;
    ds->tab = malloc(ds->capacite * sizeof(Echantillon));

    if (ds->tab == NULL){
        printf("Erreur d'allocation\n");
        return -1;
    }

    FILE *f = fopen(chemin, "r");
    if (f == NULL){
        printf("Impossible d'ouvrir %s\n", chemin);
        dataset_liberer(ds);
        return -1;
    }

    /*on saute la ligne d'en-tete */
    if (fgets(ligne, TAILLE_LIGNE, f) == NULL){
        printf("Fichier vide\n");
        fclose(f);
        dataset_liberer(ds);
        return -1;
    }

    while (fgets(ligne, TAILLE_LIGNE, f) != NULL){

        Echantillon e;
        int lus = sscanf(ligne, "%lf,%lf,%lf,%lf,%lf,%lf", &e.x[0], &e.x[1], &e.x[2], &e.x[3], &e.x[4], &e.y);

        if (lus != 6){
            continue;
        }

        /*tableau plein : on double la capacite */
        if (ds->n == ds->capacite){
            Echantillon *tmp = realloc(ds->tab, ds->capacite * 2 * sizeof(Echantillon));
            if (tmp == NULL){
                printf("Erreur de realloc\n");
                fclose(f);
                dataset_liberer(ds);
                return -1;
            }
            ds->tab = tmp;
            ds->capacite = ds->capacite * 2;
        }

        ds->tab[ds->n] = e;
        ds->n++;
    }

    fclose(f);
    printf("%d lignes chargees\n", ds->n);
    return 0;
}
