/**
 * @file    reseau.h
 * @author  Seyf DJILALI AYAD (Membre 2 - Reseau & Graphe)
 * @brief   Contrat du module Reseau : structure du MLP 5-8-4-1 stockee
 *          sous forme de matrices d'adjacence ponderees (une par couche).
 */
#ifndef RESEAU_H
#define RESEAU_H

#include "csv.h"   /* pour NB_ENTREES et Normalisation */

#define N_IN   NB_ENTREES  /* 5 capteurs                 */
#define N_H1   8           /* couche cachee 1            */
#define N_H2   4           /* couche cachee 2            */
#define N_OUT  1           /* sortie : Conso             */
#define N_NEURONES (N_IN + N_H1 + N_H2 + N_OUT)  /* 18 sommets du graphe */

/* Numero du premier neurone de chaque couche dans le graphe global (0..17) */
#define DEBUT_IN   0
#define DEBUT_H1   (N_IN)
#define DEBUT_H2   (N_IN + N_H1)
#define DEBUT_OUT  (N_IN + N_H1 + N_H2)

/* Choix de la fonction d'activation */
typedef enum {
    ACT_SIGMOIDE = 0,   /* sigmoide partout (cachees + sortie)       */
    ACT_RELU     = 1    /* ReLU sur les cachees, sortie lineaire     */
} Activation;

/*
 * Le reseau = un graphe oriente pondere.
 * W1[i][j] = poids de l'arc "neurone i (entree)  -> neurone j (cachee 1)"
 * W2[i][j] = poids de l'arc "neurone i (cachee 1) -> neurone j (cachee 2)"
 * W3[i][j] = poids de l'arc "neurone i (cachee 2) -> neurone j (sortie)"
 */
typedef struct {
    /* --- parametres appris (89 au total) --- */
    double W1[N_IN][N_H1];  double b1[N_H1];
    double W2[N_H1][N_H2];  double b2[N_H2];
    double W3[N_H2][N_OUT]; double b3[N_OUT];

    /* --- memoire de la propagation avant (utilisee par la retropropagation) --- */
    double z1[N_H1], a1[N_H1];      /* somme ponderee / activation couche 1 */
    double z2[N_H2], a2[N_H2];      /* idem couche 2                        */
    double z3[N_OUT], sortie[N_OUT];/* idem sortie                          */

    /* --- erreurs locales (deltas) de chaque neurone --- */
    double d1[N_H1], d2[N_H2], d3[N_OUT];

    Activation activation;
} Reseau;

Reseau *reseau_creer(Activation act);
void    reseau_initialiser(Reseau *r);
void    reseau_liberer(Reseau *r);
int     reseau_nb_parametres(void);
void    reseau_afficher(const Reseau *r);
int     reseau_sauvegarder(const Reseau *r, const Normalisation *nz,
                           int nb_epoques, double eta, const char *chemin);
int     reseau_charger(Reseau *r, Normalisation *nz, const char *chemin);

/* --- Partie "theorie des graphes" --- */
void    graphe_construire_adjacence(const Reseau *r, double adj[N_NEURONES][N_NEURONES]);
void    graphe_afficher_infos(const Reseau *r);
void    graphe_parcours_bfs(const Reseau *r);
void    graphe_parcours_dfs(const Reseau *r, int depart);

#endif /* RESEAU_H */
