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


/*Verifie que les valeurs d'une ligne sont possibles (ex: presence 0 ou 1) */
/*Parametre : e la ligne lue */
/*Retour : 1 si la ligne est valide, 0 sinon */
int ligne_valide(const Echantillon *e){

    if (e->x[0] < 10 || e->x[0] > 35){      /*TempInt */
        return 0;
    }
    if (e->x[1] < -30 || e->x[1] > 50){     /*TempExt */
        return 0;
    }
    if (e->x[2] < 0 || e->x[2] > 100){      /*Humid */
        return 0;
    }
    if (e->x[3] < 0 || e->x[3] > 2000){     /*Luminosite */
        return 0;
    }
    if (e->x[4] != 0 && e->x[4] != 1){      /*Presence */
        return 0;
    }
    if (e->y <= 0){                         /*Conso */
        return 0;
    }
    return 1;
}


/*Charge le fichier csv dans ds, le tableau grandit avec realloc quand il est plein */
/*Parametres : chemin du fichier, ds le dataset a remplir */
/*Retour : 0 si ok, -1 si erreur (fichier ou memoire) */
int csv_charger(const char *chemin, Dataset *ds){

    char ligne[TAILLE_LIGNE];
    int num_ligne = 1;
    int rejetees = 0;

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
        num_ligne++;
        int lus = sscanf(ligne, "%lf,%lf,%lf,%lf,%lf,%lf", &e.x[0], &e.x[1], &e.x[2], &e.x[3], &e.x[4], &e.y);

        if (lus != 6 || ligne_valide(&e) == 0){
            printf("Ligne %d ignoree : %s", num_ligne, ligne);
            rejetees++;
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
    printf("%d lignes chargees, %d ignorees\n", ds->n, rejetees);

    if (ds->n == 0){
        dataset_liberer(ds);
        return -1;
    }
    return 0;
}


/*Melange le tableau avec l'algorithme de Fisher-Yates */
/*srand(GRAINE) est appele une seule fois dans le main pour avoir toujours le meme melange */
/*Parametres : tab le tableau, n le nombre de lignes */
void dataset_melanger(Echantillon *tab, int n){

    for (int i = n - 1; i > 0; i--){
        int j = rand() % (i + 1);
        Echantillon tmp = tab[i];
        tab[i] = tab[j];
        tab[j] = tmp;
    }
}


/*Copie n lignes de src dans un nouveau dataset dst (alloue avec malloc) */
/*Retour : 0 si ok, -1 si erreur d'allocation */
int copier_lignes(const Echantillon *src, int n, Dataset *dst){

    dst->tab = malloc(n * sizeof(Echantillon));
    if (dst->tab == NULL){
        printf("Erreur d'allocation\n");
        dst->n = 0;
        dst->capacite = 0;
        return -1;
    }

    for (int i = 0; i < n; i++){
        dst->tab[i] = src[i];
    }
    dst->n = n;
    dst->capacite = n;
    return 0;
}


/*Separe le dataset (deja melange) en train et test */
/*Parametres : ds le dataset complet, ratio la part du train (0.8), train et test a remplir */
/*Retour : 0 si ok, -1 si erreur */
int dataset_separer(const Dataset *ds, double ratio, Dataset *train, Dataset *test){

    int n_train = (int)(ds->n * ratio);

    /*il faut au moins une ligne dans le train et une dans le test */
    if (n_train < 1 || ds->n - n_train < 1){
        printf("Pas assez de lignes pour separer train et test (%d lignes)\n", ds->n);
        return -1;
    }

    if (copier_lignes(ds->tab, n_train, train) != 0){
        return -1;
    }

    /*le test commence juste apres la derniere ligne du train (arithmetique de pointeurs) */
    if (copier_lignes(ds->tab + n_train, ds->n - n_train, test) != 0){
        dataset_liberer(train);
        return -1;
    }

    printf("Train : %d lignes | Test : %d lignes\n", train->n, test->n);
    return 0;
}


/*Calcule le min et le max de chaque colonne sur le TRAIN seulement */
/*(si on utilise le test ici, le test n'est plus "jamais vu" : fuite d'information) */
/*Parametres : train le jeu d'apprentissage brut, nz les bornes a remplir */
void normalisation_calculer(const Dataset *train, Normalisation *nz){

    for (int k = 0; k < NB_ENTREES; k++){
        nz->min_x[k] = train->tab[0].x[k];
        nz->max_x[k] = train->tab[0].x[k];
    }
    nz->min_y = train->tab[0].y;
    nz->max_y = train->tab[0].y;

    for (int i = 1; i < train->n; i++){
        for (int k = 0; k < NB_ENTREES; k++){
            if (train->tab[i].x[k] < nz->min_x[k]){
                nz->min_x[k] = train->tab[i].x[k];
            }
            if (train->tab[i].x[k] > nz->max_x[k]){
                nz->max_x[k] = train->tab[i].x[k];
            }
        }
        if (train->tab[i].y < nz->min_y){
            nz->min_y = train->tab[i].y;
        }
        if (train->tab[i].y > nz->max_y){
            nz->max_y = train->tab[i].y;
        }
    }
}


/*Normalise 5 valeurs brutes : x' = (x - min) / (max - min) */
/*Parametres : brut les valeurs des capteurs, norm le resultat, nz les bornes */
void normaliser_entree(const double brut[NB_ENTREES], double norm[NB_ENTREES], const Normalisation *nz){

    for (int k = 0; k < NB_ENTREES; k++){
        double ecart = nz->max_x[k] - nz->min_x[k];
        if (ecart == 0){
            norm[k] = 0;
        }
        else {
            norm[k] = (brut[k] - nz->min_x[k]) / ecart;
        }
    }
}


/*Normalise tout un dataset (les 5 entrees et la conso) avec les bornes du train */
/*Parametres : ds le dataset (train ou test), nz les bornes */
void normalisation_appliquer(Dataset *ds, const Normalisation *nz){

    double ecart_y = nz->max_y - nz->min_y;

    for (int i = 0; i < ds->n; i++){
        double tmp[NB_ENTREES];
        normaliser_entree(ds->tab[i].x, tmp, nz);
        for (int k = 0; k < NB_ENTREES; k++){
            ds->tab[i].x[k] = tmp[k];
        }
        /*si toutes les conso sont pareilles on evite la division par zero */
        if (ecart_y == 0){
            ds->tab[i].y = 0;
        }
        else {
            ds->tab[i].y = (ds->tab[i].y - nz->min_y) / ecart_y;
        }
    }
}


/*Remet une sortie normalisee en kWh : y = y' * (max - min) + min */
/*Parametres : y_norm la valeur entre 0 et 1, nz les bornes */
/*Retour : la consommation en kWh */
double denormaliser_y(double y_norm, const Normalisation *nz){
    return y_norm * (nz->max_y - nz->min_y) + nz->min_y;
}
