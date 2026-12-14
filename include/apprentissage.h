/**
 * @file    apprentissage.h
 * @author  Enzo ________ (Membre 3 - Apprentissage automatique)
 * @brief   Contrat du module Apprentissage : propagation avant,
 *          retropropagation, boucle d'entrainement, evaluation, prediction.
 */
#ifndef APPRENTISSAGE_H
#define APPRENTISSAGE_H

#include "csv.h"
#include "reseau.h"

/* Hyperparametres retenus (testes : RMSE ~ 11.7 kWh sur le test) */
#define ACTIVATION_DEFAUT   ACT_SIGMOIDE
#define NB_EPOQUES          3000
#define TAUX_APPRENTISSAGE  0.5
#define AFFICHAGE_TOUS_LES  250
#define SEUIL_RMSE_KWH      15.0   /* objectif de la grille de notation */

typedef struct {
    int    nb_epoques;   /* nombre de passages sur le jeu d'apprentissage */
    double eta;          /* taux d'apprentissage                          */
    int    affichage;    /* afficher la MSE toutes les N epoques          */
} Hyperparametres;

typedef struct {
    double rmse;   /* racine de l'erreur quadratique moyenne (kWh) */
    double mae;    /* erreur absolue moyenne (kWh)                 */
    double r2;     /* coefficient de determination (1 = parfait)   */
} Metriques;

double    activation(double z, Activation act);
double    activation_derivee(double z, double a, Activation act);
void      propagation_avant(Reseau *r, const double x[N_IN]);
void      retropropagation(Reseau *r, const double x[N_IN], double y, double eta);
double    calculer_mse(Reseau *r, const Dataset *ds);
void      demo_une_iteration(Reseau *r, const Echantillon *e, double eta);
int       entrainer(Reseau *r, Dataset *train, const Dataset *test,
                    const Hyperparametres *hp, const char *fichier_erreurs);
Metriques evaluer(Reseau *r, const Dataset *test, const Normalisation *nz,
                  const char *fichier_predictions);
double    predire_kwh(Reseau *r, const double brut[N_IN], const Normalisation *nz);

#endif /* APPRENTISSAGE_H */
