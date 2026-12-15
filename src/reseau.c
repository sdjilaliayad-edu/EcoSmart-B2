/**
 * @file reseau.c
 * @author Seyf DJILALI AYAD (Membre 2 - Reseau & Graphe)
 * @brief Matrices du MLP, parcours du graphe et fichiers de poids.
 */
#include "reseau.h"

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE_LIGNE_MODELE 256
#define ENTETE_MODELE "# EcoSmart - poids finaux du reseau de neurones"

/** Remplit les n cases de ligne par des poids non nuls entre -borne et borne. */
void reseau_initialiser_ligne(double ligne[], int n, double borne)
{
    int j;

    for (j = 0; j < n; j++) {
        do {
            double tirage = (double)rand() / RAND_MAX;

            ligne[j] = (2.0 * tirage - 1.0) * borne;
        } while (ligne[j] == 0.0);
    }
}

/** Alloue et initialise un reseau. Renvoie NULL si l'allocation echoue. */
Reseau *reseau_creer(Activation act)
{
    Reseau *r = malloc(sizeof *r);

    if (r == NULL) {
        fprintf(stderr, "[RESEAU] Allocation impossible.\n");
        return NULL;
    }
    r->activation = act;
    reseau_initialiser(r);
    return r;
}

/** Reinitialise les parametres et les calculs, en gardant l'activation de r. */
void reseau_initialiser(Reseau *r)
{
    Reseau vide = {0};
    double borne1 = sqrt(6.0 / N_IN);
    double borne2 = sqrt(6.0 / N_H1);
    double borne3 = sqrt(6.0 / N_H2);
    int i;

    /* Les biais et les tableaux de calcul repartent de zero. */
    vide.activation = r->activation;
    *r = vide;
    for (i = 0; i < N_IN; i++) {
        reseau_initialiser_ligne(r->W1[i], N_H1, borne1);
    }
    for (i = 0; i < N_H1; i++) {
        reseau_initialiser_ligne(r->W2[i], N_H2, borne2);
    }
    for (i = 0; i < N_H2; i++) {
        reseau_initialiser_ligne(r->W3[i], N_OUT, borne3);
    }
}

/** Libere r, obtenu par reseau_creer. NULL est accepte. */
void reseau_liberer(Reseau *r)
{
    free(r);
}

/** Renvoie le nombre de poids entre deux couches. */
int graphe_nombre_arcs(void)
{
    return N_IN * N_H1 + N_H1 * N_H2 + N_H2 * N_OUT;
}

/** Renvoie le nombre de poids et de biais appris. */
int reseau_nb_parametres(void)
{
    return graphe_nombre_arcs() + N_H1 + N_H2 + N_OUT;
}

/** Copie les poids du reseau r dans la matrice globale adj. */
void graphe_construire_adjacence(const Reseau *r,
                                double adj[N_NEURONES][N_NEURONES])
{
    int i, j;

    for (i = 0; i < N_NEURONES; i++) {
        for (j = 0; j < N_NEURONES; j++) {
            adj[i][j] = 0.0;
        }
    }
    for (i = 0; i < N_IN; i++) {
        for (j = 0; j < N_H1; j++) {
            adj[DEBUT_IN + i][DEBUT_H1 + j] = r->W1[i][j];
        }
    }
    for (i = 0; i < N_H1; i++) {
        for (j = 0; j < N_H2; j++) {
            adj[DEBUT_H1 + i][DEBUT_H2 + j] = r->W2[i][j];
        }
    }
    for (i = 0; i < N_H2; i++) {
        for (j = 0; j < N_OUT; j++) {
            adj[DEBUT_H2 + i][DEBUT_OUT + j] = r->W3[i][j];
        }
    }
}

/**
 * Renvoie 1 si la position (u,v) porte un arc dans l'architecture.
 * Un poids appris peut devenir nul sans supprimer sa connexion.
 */
int graphe_arc_existe(int u, int v)
{
    if (u < DEBUT_H1) {
        return v >= DEBUT_H1 && v < DEBUT_H2;
    }
    if (u < DEBUT_H2) {
        return v >= DEBUT_H2 && v < DEBUT_OUT;
    }
    return u < DEBUT_OUT && v >= DEBUT_OUT;
}

/** Affiche le nombre de sommets, d'arcs et les taux de remplissage. */
void graphe_afficher_infos(const Reseau *r)
{
    int arcs = graphe_nombre_arcs();
    int cases_globales = N_NEURONES * N_NEURONES;

    /* Les densites de cette architecture ne dependent pas des poids de r. */
    (void)r;
    printf("Graphe : %d sommets, %d arcs ponderes\n", N_NEURONES, arcs);
    printf("Matrice globale %dx%d : %d cases, remplie a %.1f %%\n",
           N_NEURONES, N_NEURONES, cases_globales, 100.0 * arcs / cases_globales);
    printf("Matrices par couche W1+W2+W3 : %d cases, remplies a 100.0 %%\n", arcs);
}

/** Affiche le nom du sommet id, compris entre 0 et N_NEURONES - 1. */
void graphe_afficher_neurone(int id)
{
    if (id < DEBUT_H1) {
        printf(" E%d", id - DEBUT_IN);
    } else if (id < DEBUT_H2) {
        printf(" H1_%d", id - DEBUT_H1);
    } else if (id < DEBUT_OUT) {
        printf(" H2_%d", id - DEBUT_H2);
    } else {
        printf(" S%d", id - DEBUT_OUT);
    }
}

/** Affiche le BFS multi-source, avec les entrees au niveau zero. */
void graphe_parcours_bfs(const Reseau *r)
{
    int file[N_NEURONES], niveau[N_NEURONES], vu[N_NEURONES] = {0};
    int tete = 0, queue = 0;
    int u, v;

    (void)r; /* Le parcours suit les connexions fixes du reseau r. */
    for (u = DEBUT_IN; u < DEBUT_H1; u++) {
        file[queue++] = u;
        vu[u] = 1;
        niveau[u] = 0;
    }
    printf("BFS (largeur) :");
    while (tete < queue) {
        u = file[tete++];
        graphe_afficher_neurone(u);
        printf("(n%d)", niveau[u]);

        for (v = 0; v < N_NEURONES; v++) {
            if (graphe_arc_existe(u, v) && !vu[v]) {
                vu[v] = 1;
                niveau[v] = niveau[u] + 1;
                file[queue++] = v;
            }
        }
    }
    putchar('\n');
}

/** Visite u puis ses successeurs dans l'ordre des indices. */
void graphe_dfs_recursif(int u, int vu[])
{
    int v;

    vu[u] = 1;
    graphe_afficher_neurone(u);
    for (v = 0; v < N_NEURONES; v++) {
        if (graphe_arc_existe(u, v) && !vu[v]) {
            graphe_dfs_recursif(v, vu);
        }
    }
}

/** Affiche le DFS de r a partir de depart, compris entre 0 et 17. */
void graphe_parcours_dfs(const Reseau *r, int depart)
{
    int vu[N_NEURONES] = {0};

    (void)r;
    if (depart < 0 || depart >= N_NEURONES) {
        fprintf(stderr, "[RESEAU] Sommet de depart invalide : %d.\n", depart);
        return;
    }
    printf("DFS (profondeur) depuis %d :", depart);
    graphe_dfs_recursif(depart, vu);
    putchar('\n');
}

/** Ecrit les n valeurs de ligne dans f, avec precision chiffres significatifs. */
void reseau_ecrire_ligne(FILE *f, const double ligne[], int n, int precision)
{
    int j;

    for (j = 0; j < n; j++) {
        if (j > 0) {
            fputc(' ', f);
        }
        fprintf(f, "%.*g", precision, ligne[j]);
    }
    fputc('\n', f);
}

/** Ecrit les six blocs de poids et de biais de r, dans l'ordre du format. */
void reseau_ecrire_parametres(FILE *f, const Reseau *r, int precision)
{
    int i;

    fprintf(f, "W1 %d %d\n", N_IN, N_H1);
    for (i = 0; i < N_IN; i++) {
        reseau_ecrire_ligne(f, r->W1[i], N_H1, precision);
    }
    fprintf(f, "B1 1 %d\n", N_H1);
    reseau_ecrire_ligne(f, r->b1, N_H1, precision);

    fprintf(f, "W2 %d %d\n", N_H1, N_H2);
    for (i = 0; i < N_H1; i++) {
        reseau_ecrire_ligne(f, r->W2[i], N_H2, precision);
    }
    fprintf(f, "B2 1 %d\n", N_H2);
    reseau_ecrire_ligne(f, r->b2, N_H2, precision);

    fprintf(f, "W3 %d %d\n", N_H2, N_OUT);
    for (i = 0; i < N_H2; i++) {
        reseau_ecrire_ligne(f, r->W3[i], N_OUT, precision);
    }
    fprintf(f, "B3 1 %d\n", N_OUT);
    reseau_ecrire_ligne(f, r->b3, N_OUT, precision);
}

/** Affiche l'architecture, l'activation et les parametres de r. */
void reseau_afficher(const Reseau *r)
{
    printf("Reseau %d-%d-%d-%d | activation : %s | %d parametres\n",
           N_IN, N_H1, N_H2, N_OUT,
           r->activation == ACT_RELU ? "ReLU" : "Sigmoide",
           reseau_nb_parametres());
    reseau_ecrire_parametres(stdout, r, 6);
}

/** Renvoie 1 si les bornes sont finies et dans le bon ordre. */
int reseau_bornes_valides(double min, double max)
{
    return min >= -DBL_MAX && max <= DBL_MAX && min <= max;
}

/** Renvoie 1 si les n valeurs de ligne sont dans les limites du type double. */
int reseau_ligne_valide(const double ligne[], int n)
{
    int j;

    for (j = 0; j < n; j++) {
        if (!reseau_bornes_valides(ligne[j], ligne[j])) {
            return 0;
        }
    }
    return 1;
}

/** Renvoie 1 si les poids et les biais de r peuvent etre sauvegardes. */
int reseau_parametres_valides(const Reseau *r)
{
    int i;

    for (i = 0; i < N_IN; i++) {
        if (!reseau_ligne_valide(r->W1[i], N_H1)) {
            return 0;
        }
    }
    for (i = 0; i < N_H1; i++) {
        if (!reseau_ligne_valide(r->W2[i], N_H2)) {
            return 0;
        }
    }
    for (i = 0; i < N_H2; i++) {
        if (!reseau_ligne_valide(r->W3[i], N_OUT)) {
            return 0;
        }
    }
    return reseau_ligne_valide(r->b1, N_H1)
           && reseau_ligne_valide(r->b2, N_H2)
           && reseau_ligne_valide(r->b3, N_OUT);
}

/** Sauvegarde r, nz et ses hyperparametres dans chemin. Renvoie 0 ou -1. */
int reseau_sauvegarder(const Reseau *r, const Normalisation *nz,
                       int nb_epoques, double eta, const char *chemin)
{
    const char noms[NB_ENTREES][11] = {
        "TempInt", "TempExt", "Humid", "Luminosite", "Presence"
    };
    FILE *f;
    int i, erreur;

    if ((r->activation != ACT_SIGMOIDE && r->activation != ACT_RELU)
        || nb_epoques < 0 || !(eta > 0.0 && eta <= DBL_MAX)
        || !reseau_parametres_valides(r)
        || !reseau_bornes_valides(nz->min_y, nz->max_y)) {
        fprintf(stderr, "[RESEAU] Parametres ou bornes invalides.\n");
        return -1;
    }
    for (i = 0; i < NB_ENTREES; i++) {
        if (!reseau_bornes_valides(nz->min_x[i], nz->max_x[i])) {
            fprintf(stderr, "[RESEAU] Bornes invalides pour %s.\n", noms[i]);
            return -1;
        }
    }
    f = fopen(chemin, "w");
    if (f == NULL) {
        perror(chemin);
        return -1;
    }

    fprintf(f, "%s\n", ENTETE_MODELE);
    fprintf(f, "ARCHITECTURE %d %d %d %d\n", N_IN, N_H1, N_H2, N_OUT);
    fprintf(f, "ACTIVATION %d\nEPOQUES %d\nETA %.*g\nPARAMETRES %d\n",
            (int)r->activation, nb_epoques, DECIMAL_DIG, eta,
            reseau_nb_parametres());
    reseau_ecrire_parametres(f, r, DECIMAL_DIG);
    fprintf(f, "NORMALISATION\n");
    for (i = 0; i < NB_ENTREES; i++) {
        fprintf(f, "%s %.*g %.*g\n", noms[i],
                DECIMAL_DIG, nz->min_x[i], DECIMAL_DIG, nz->max_x[i]);
    }
    fprintf(f, "Conso %.*g %.*g\n", DECIMAL_DIG, nz->min_y, DECIMAL_DIG, nz->max_y);

    erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        fprintf(stderr, "[RESEAU] Erreur d'ecriture dans %s.\n", chemin);
        return -1;
    }
    return 0;
}

/** Lit une ligne de f et enleve le retour a la ligne. Renvoie 1 si elle est complete. */
int reseau_lire_texte(FILE *f, char ligne[TAILLE_LIGNE_MODELE])
{
    int n;

    if (fgets(ligne, TAILLE_LIGNE_MODELE, f) == NULL) {
        return 0;
    }
    n = strlen(ligne);
    if (n > 0 && ligne[n - 1] == '\n') {
        n--;
    } else if (!feof(f)) {
        return 0;
    }
    if (n > 0 && ligne[n - 1] == '\r') {
        n--;
    }
    ligne[n] = '\0';
    return 1;
}

/** Lit une ligne avec un nom et un nombre. Renvoie 1 si les champs correspondent. */
int reseau_lire_info(FILE *f, const char *nom, double *valeur)
{
    char ligne[TAILLE_LIGNE_MODELE], etiquette[16], surplus;

    return reseau_lire_texte(f, ligne)
           && sscanf(ligne, "%15s %lf %c", etiquette, valeur, &surplus) == 2
           && strcmp(etiquette, nom) == 0;
}

/** Lit une ligne avec un nom et deux nombres. Renvoie 1 si les champs correspondent. */
int reseau_lire_couple(FILE *f, const char *nom, double *a, double *b)
{
    char ligne[TAILLE_LIGNE_MODELE], etiquette[16], surplus;

    return reseau_lire_texte(f, ligne)
           && sscanf(ligne, "%15s %lf %lf %c", etiquette, a, b, &surplus) == 3
           && strcmp(etiquette, nom) == 0;
}

/** Verifie le nom et les dimensions de la prochaine matrice ou du prochain biais. */
int reseau_lire_dimensions(FILE *f, const char *nom, int lignes, int colonnes)
{
    double n, m;

    return reseau_lire_couple(f, nom, &n, &m) && n == lignes && m == colonnes;
}

/** Lit les n poids ou biais d'une ligne de f. Renvoie 1 si la ligne est valide. */
int reseau_lire_ligne(FILE *f, double valeurs[], int n)
{
    char ligne[TAILLE_LIGNE_MODELE], surplus;
    int lus;

    if (!reseau_lire_texte(f, ligne)) {
        return 0;
    }
    /* Les trois tailles du reseau sont 8, 4 et 1. %c detecte un champ en trop. */
    if (n == N_H1) {
        lus = sscanf(ligne, "%lf %lf %lf %lf %lf %lf %lf %lf %c",
                     &valeurs[0], &valeurs[1], &valeurs[2], &valeurs[3],
                     &valeurs[4], &valeurs[5], &valeurs[6], &valeurs[7], &surplus);
    } else if (n == N_H2) {
        lus = sscanf(ligne, "%lf %lf %lf %lf %c",
                     &valeurs[0], &valeurs[1], &valeurs[2], &valeurs[3], &surplus);
    } else {
        lus = sscanf(ligne, "%lf %c", &valeurs[0], &surplus);
    }
    return lus == n && reseau_ligne_valide(valeurs, n);
}

/** Lit les trois matrices et leurs biais dans r. Renvoie 1 si tout est lu. */
int reseau_lire_parametres(FILE *f, Reseau *r)
{
    int i;

    if (!reseau_lire_dimensions(f, "W1", N_IN, N_H1)) {
        return 0;
    }
    for (i = 0; i < N_IN; i++) {
        if (!reseau_lire_ligne(f, r->W1[i], N_H1)) {
            return 0;
        }
    }
    if (!reseau_lire_dimensions(f, "B1", 1, N_H1)
        || !reseau_lire_ligne(f, r->b1, N_H1)
        || !reseau_lire_dimensions(f, "W2", N_H1, N_H2)) {
        return 0;
    }
    for (i = 0; i < N_H1; i++) {
        if (!reseau_lire_ligne(f, r->W2[i], N_H2)) {
            return 0;
        }
    }
    if (!reseau_lire_dimensions(f, "B2", 1, N_H2)
        || !reseau_lire_ligne(f, r->b2, N_H2)
        || !reseau_lire_dimensions(f, "W3", N_H2, N_OUT)) {
        return 0;
    }
    for (i = 0; i < N_H2; i++) {
        if (!reseau_lire_ligne(f, r->W3[i], N_OUT)) {
            return 0;
        }
    }
    return reseau_lire_dimensions(f, "B3", 1, N_OUT)
           && reseau_lire_ligne(f, r->b3, N_OUT);
}

/** Verifie l'architecture et lit l'activation, le nombre d'epoques et le taux eta. */
int reseau_lire_entete(FILE *f, double *act, double *epoques, double *eta)
{
    char ligne[TAILLE_LIGNE_MODELE], surplus;
    double entrees, cachee1, cachee2, sorties, parametres;

    return reseau_lire_texte(f, ligne) && strcmp(ligne, ENTETE_MODELE) == 0
           && reseau_lire_texte(f, ligne)
           && sscanf(ligne, "ARCHITECTURE %lf %lf %lf %lf %c",
                     &entrees, &cachee1, &cachee2, &sorties, &surplus) == 4
           && entrees == N_IN && cachee1 == N_H1 && cachee2 == N_H2 && sorties == N_OUT
           && reseau_lire_info(f, "ACTIVATION", act)
           && (*act == ACT_SIGMOIDE || *act == ACT_RELU)
           && reseau_lire_info(f, "EPOQUES", epoques)
           && *epoques >= 0.0 && *epoques <= INT_MAX && *epoques == (int)*epoques
           && reseau_lire_info(f, "ETA", eta) && *eta > 0.0 && *eta <= DBL_MAX
           && reseau_lire_info(f, "PARAMETRES", &parametres)
           && parametres == reseau_nb_parametres();
}

/** Lit les bornes de normalisation dans nz et verifie la fin du fichier. */
int reseau_lire_normalisation(FILE *f, Normalisation *nz)
{
    const char noms[NB_ENTREES][11] = {
        "TempInt", "TempExt", "Humid", "Luminosite", "Presence"
    };
    char ligne[TAILLE_LIGNE_MODELE], surplus;
    int i;

    if (!reseau_lire_texte(f, ligne) || strcmp(ligne, "NORMALISATION") != 0) {
        return 0;
    }
    for (i = 0; i < NB_ENTREES; i++) {
        if (!reseau_lire_couple(f, noms[i], &nz->min_x[i], &nz->max_x[i])
            || !reseau_bornes_valides(nz->min_x[i], nz->max_x[i])) {
            return 0;
        }
    }
    if (!reseau_lire_couple(f, "Conso", &nz->min_y, &nz->max_y)
        || !reseau_bornes_valides(nz->min_y, nz->max_y)) {
        return 0;
    }
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        if (sscanf(ligne, " %c", &surplus) == 1) {
            return 0;
        }
    }
    return !ferror(f);
}

/** Recharge r et nz depuis chemin. Renvoie -1 sans les modifier si invalide. */
int reseau_charger(Reseau *r, Normalisation *nz, const char *chemin)
{
    Reseau modele = {0};
    Normalisation normalisation;
    double act, epoques, eta;
    int valide;
    FILE *f = fopen(chemin, "r");

    if (f == NULL) {
        perror(chemin);
        return -1;
    }
    valide = reseau_lire_entete(f, &act, &epoques, &eta)
             && reseau_lire_parametres(f, &modele)
             && reseau_lire_normalisation(f, &normalisation);
    if (fclose(f) != 0 || !valide) {
        fprintf(stderr, "[RESEAU] Modele incompatible ou incomplet : %s.\n", chemin);
        return -1;
    }
    modele.activation = (Activation)act;
    *r = modele;
    *nz = normalisation;
    printf("[RESEAU] Modele charge (%d epoques, eta = %.6g).\n", (int)epoques, eta);
    return 0;
}
