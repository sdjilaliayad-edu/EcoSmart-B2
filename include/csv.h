/**
 * @file    csv.h
 * @author  Roberto HERNANDEZ (Membre 1 - Donnees)
 * @brief   Contrat du module Donnees : lecture du CSV, melange,
 *          separation apprentissage/test et normalisation Min-Max.
 */
#ifndef CSV_H
#define CSV_H

#define NB_ENTREES        5     /* TempInt, TempExt, Humid, Luminosite, Presence */
#define TAILLE_LIGNE      256   /* taille max d'une ligne du CSV                */
#define CAPACITE_INITIALE 64    /* taille de depart du tableau dynamique        */
#define RATIO_TRAIN       0.8   /* 80 % apprentissage / 20 % test               */
#define GRAINE            42    /* graine fixe => resultats reproductibles      */

/* Une ligne du CSV : 5 entrees (capteurs) + 1 sortie (Conso en kWh) */
typedef struct {
    double x[NB_ENTREES];
    double y;
} Echantillon;

/* Tableau dynamique d'echantillons (grandit avec realloc) */
typedef struct {
    Echantillon *tab;      /* tableau alloue avec malloc/realloc */
    int          n;        /* nombre de cases remplies           */
    int          capacite; /* nombre de cases allouees           */
} Dataset;

/* Bornes Min-Max calculees sur le jeu d'APPRENTISSAGE uniquement */
typedef struct {
    double min_x[NB_ENTREES];
    double max_x[NB_ENTREES];
    double min_y;
    double max_y;
} Normalisation;

int    csv_charger(const char *chemin, Dataset *ds);
void   dataset_liberer(Dataset *ds);
void   dataset_melanger(Echantillon *tab, int n);
int    dataset_separer(const Dataset *ds, double ratio, Dataset *train, Dataset *test);
void   normalisation_calculer(const Dataset *train, Normalisation *nz);
void   normalisation_appliquer(Dataset *ds, const Normalisation *nz);
void   normaliser_entree(const double brut[NB_ENTREES], double norm[NB_ENTREES],
                         const Normalisation *nz);
double denormaliser_y(double y_norm, const Normalisation *nz);

#endif /* CSV_H */
