/**
 * @file test_reseau.c
 * @brief Verification autonome du module de Seyf, sans entrainement.
 */
#include "reseau.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/** Verifie les n parametres de chaque ligne et la reproductibilite. */
static void verifier_ligne(const double a[], const double b[], int n, double borne)
{
    int i;

    for (i = 0; i < n; i++) {
        assert(a[i] != 0.0 && fabs(a[i]) <= borne);
        assert(a[i] == b[i]);
    }
}

/** Verifie les 76 poids et les 13 biais pour l'activation indiquee. */
static void verifier_initialisation(Activation act)
{
    Reseau *a, *b;
    double l1, l2, l3;
    int i;

    srand(GRAINE);
    a = reseau_creer(act);
    srand(GRAINE);
    b = reseau_creer(act);
    assert(a != NULL && b != NULL);
    assert(a->activation == act && b->activation == act);
    l1 = sqrt(6.0 / (act == ACT_RELU ? N_IN : N_IN + N_H1));
    l2 = sqrt(6.0 / (act == ACT_RELU ? N_H1 : N_H1 + N_H2));
    l3 = sqrt(6.0 / (act == ACT_RELU ? N_H2 : N_H2 + N_OUT));
    for (i = 0; i < N_IN; i++) {
        verifier_ligne(a->W1[i], b->W1[i], N_H1, l1);
    }
    for (i = 0; i < N_H1; i++) {
        verifier_ligne(a->W2[i], b->W2[i], N_H2, l2);
    }
    for (i = 0; i < N_H2; i++) {
        verifier_ligne(a->W3[i], b->W3[i], N_OUT, l3);
    }
    verifier_ligne(a->b1, b->b1, N_H1, 0.1);
    verifier_ligne(a->b2, b->b2, N_H2, 0.1);
    verifier_ligne(a->b3, b->b3, N_OUT, 0.1);
    reseau_liberer(a);
    reseau_liberer(b);
}

/** Verifie les trois blocs de la matrice globale et toutes les autres cases. */
static void verifier_adjacence(const Reseau *r)
{
    double adj[N_NEURONES][N_NEURONES];
    int u, v, arcs = 0;

    graphe_construire_adjacence(r, adj);
    for (u = 0; u < N_NEURONES; u++) {
        for (v = 0; v < N_NEURONES; v++) {
            double attendu = 0.0;

            if (u < 5 && v >= 5 && v < 13) {
                attendu = r->W1[u][v - 5];
            } else if (u >= 5 && u < 13 && v >= 13 && v < 17) {
                attendu = r->W2[u - 5][v - 13];
            } else if (u >= 13 && u < 17 && v == 17) {
                attendu = r->W3[u - 13][0];
            }
            assert(adj[u][v] == attendu);
            arcs += adj[u][v] != 0.0;
        }
    }
    assert(arcs == 76);
}

/** Compare les 89 parametres de deux reseaux. */
static void comparer_parametres(const Reseau *a, const Reseau *b)
{
    int i, j;

    assert(a->activation == b->activation);
    for (i = 0; i < N_IN; i++) {
        for (j = 0; j < N_H1; j++) {
            assert(a->W1[i][j] == b->W1[i][j]);
        }
    }
    for (i = 0; i < N_H1; i++) {
        for (j = 0; j < N_H2; j++) {
            assert(a->W2[i][j] == b->W2[i][j]);
        }
        assert(a->b1[i] == b->b1[i]);
    }
    for (i = 0; i < N_H2; i++) {
        for (j = 0; j < N_OUT; j++) {
            assert(a->W3[i][j] == b->W3[i][j]);
        }
        assert(a->b2[i] == b->b2[i]);
    }
    assert(a->b3[0] == b->b3[0]);
}

/** Compare les douze valeurs qui permettent de refaire la normalisation. */
static void comparer_normalisation(const Normalisation *a, const Normalisation *b)
{
    int i;

    for (i = 0; i < NB_ENTREES; i++) {
        assert(a->min_x[i] == b->min_x[i] && a->max_x[i] == b->max_x[i]);
    }
    assert(a->min_y == b->min_y && a->max_y == b->max_y);
}

/** Verifie la sauvegarde, le chargement exact et le rejet d'un fichier tronque. */
int main(void)
{
    const Normalisation bornes = {{18, -5, 20, 0, 0}, {26, 40, 86, 914, 1}, 83, 603};
    Normalisation chargees = {0};
    Reseau *r;
    Reseau copie = {0};
    FILE *f;
    int retour;

    assert(reseau_nb_parametres() == 89);
    verifier_initialisation(ACT_SIGMOIDE);
    verifier_initialisation(ACT_RELU);

    srand(GRAINE);
    r = reseau_creer(ACT_RELU);
    assert(r != NULL);
    verifier_adjacence(r);

    /* Une connexion a poids zero doit rester visible dans les parcours. */
    r->W1[0][0] = 0.0;
    graphe_afficher_infos(r);
    graphe_parcours_bfs(r);
    graphe_parcours_dfs(r, 0);

    retour = reseau_sauvegarder(r, &bornes, 0, 0.01, "poids_demo.txt");
    assert(retour == 0);

    r->W1[0][0] = NAN;
    retour = reseau_sauvegarder(r, &bornes, 0, 0.01, "poids_demo.txt");
    assert(retour == -1);
    r->W1[0][0] = 0.0;
    retour = reseau_charger(&copie, &chargees, "poids_demo.txt");
    assert(retour == 0);
    comparer_parametres(r, &copie);
    comparer_normalisation(&bornes, &chargees);

    f = fopen("modele_invalide.txt", "w");
    assert(f != NULL);
    fputs("# EcoSmart - poids finaux du reseau de neurones\nARCHITECTURE 5 8 4 1\n", f);
    retour = fclose(f);
    assert(retour == 0);
    retour = reseau_charger(&copie, &chargees, "modele_invalide.txt");
    assert(retour == -1);
    comparer_parametres(r, &copie);
    comparer_normalisation(&bornes, &chargees);
    remove("modele_invalide.txt");

    reseau_liberer(r);
    puts("OK : 89 parametres, adjacence et sauvegarde/rechargement.");
    return 0;
}
