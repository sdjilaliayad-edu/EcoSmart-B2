/**
 * @file reseau.c
 * @author Seyf DJILALI AYAD (Membre 2 - Reseau & Graphe)
 * @brief Matrices du MLP, parcours du graphe et fichiers de poids.
 */
#include "reseau.h"

#include <errno.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BORNE_BIAIS 0.1
#define TAILLE_JETON 64
#define ENTETE_MODELE "# EcoSmart - poids finaux du reseau de neurones"

static const char *const noms_variables[NB_ENTREES + 1] = {
    "TempInt", "TempExt", "Humid", "Luminosite", "Presence", "Conso"
};

/** Renvoie un poids non nul tire uniformement dans [-borne, borne]. */
static double aleatoire_non_nul(double borne)
{
    double valeur;

    do {
        valeur = (2.0 * ((double)rand() / RAND_MAX) - 1.0) * borne;
    } while (valeur == 0.0);
    return valeur;
}

/** Remplit une ligne de taille n sans franchir les limites du tableau. */
static void initialiser_ligne(double ligne[], int n, double borne)
{
    int j;

    for (j = 0; j < n; j++) {
        ligne[j] = aleatoire_non_nul(borne);
    }
}

/** Renvoie la borne He (ReLU) ou Xavier (sigmoide) de la couche. */
static double borne_poids(Activation act, int entrees, int sorties)
{
    if (act == ACT_RELU) {
        return sqrt(6.0 / entrees);
    }
    return sqrt(6.0 / (entrees + sorties));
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
    Activation act = r->activation;
    double borne1 = borne_poids(act, N_IN, N_H1);
    double borne2 = borne_poids(act, N_H1, N_H2);
    double borne3 = borne_poids(act, N_H2, N_OUT);
    int i;

    *r = (Reseau){.activation = act};
    for (i = 0; i < N_IN; i++) {
        initialiser_ligne(r->W1[i], N_H1, borne1);
    }
    for (i = 0; i < N_H1; i++) {
        initialiser_ligne(r->W2[i], N_H2, borne2);
    }
    for (i = 0; i < N_H2; i++) {
        initialiser_ligne(r->W3[i], N_OUT, borne3);
    }
    initialiser_ligne(r->b1, N_H1, BORNE_BIAIS);
    initialiser_ligne(r->b2, N_H2, BORNE_BIAIS);
    initialiser_ligne(r->b3, N_OUT, BORNE_BIAIS);
}

/** Libere r, obtenu par reseau_creer. NULL est accepte. */
void reseau_liberer(Reseau *r)
{
    free(r);
}

/** Renvoie le nombre de poids entre deux couches. */
static int nombre_arcs(void)
{
    return N_IN * N_H1 + N_H1 * N_H2 + N_H2 * N_OUT;
}

/** Renvoie le nombre de poids et de biais appris. */
int reseau_nb_parametres(void)
{
    return nombre_arcs() + N_H1 + N_H2 + N_OUT;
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
static int arc_existe(int u, int v)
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
    int arcs = nombre_arcs();
    int cases_globales = N_NEURONES * N_NEURONES;

    /* Les densites de cette architecture ne dependent pas des poids de r. */
    (void)r;
    printf("Graphe : %d sommets, %d arcs ponderes\n", N_NEURONES, arcs);
    printf("Matrice globale %dx%d : %d cases, remplie a %.1f %%\n",
           N_NEURONES, N_NEURONES, cases_globales, 100.0 * arcs / cases_globales);
    printf("Matrices par couche W1+W2+W3 : %d cases, remplies a 100.0 %%\n", arcs);
}

/** Affiche le nom du sommet id, compris entre 0 et N_NEURONES - 1. */
static void afficher_neurone(int id)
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
        afficher_neurone(u);
        printf("(n%d)", niveau[u]);

        for (v = 0; v < N_NEURONES; v++) {
            if (arc_existe(u, v) && !vu[v]) {
                vu[v] = 1;
                niveau[v] = niveau[u] + 1;
                file[queue++] = v;
            }
        }
    }
    putchar('\n');
}

/** Visite u puis ses successeurs dans l'ordre des indices. */
static void dfs_recursif(int u, int vu[])
{
    int v;

    vu[u] = 1;
    afficher_neurone(u);
    for (v = 0; v < N_NEURONES; v++) {
        if (arc_existe(u, v) && !vu[v]) {
            dfs_recursif(v, vu);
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
    dfs_recursif(depart, vu);
    putchar('\n');
}

/** Ecrit un bloc numerique nomme de taille lignes x colonnes dans f. */
static void ecrire_bloc(FILE *f, const char *nom, int lignes, int colonnes,
                        const double bloc[lignes][colonnes], int precision)
{
    int i, j;

    fprintf(f, "%s %d %d\n", nom, lignes, colonnes);
    for (i = 0; i < lignes; i++) {
        for (j = 0; j < colonnes; j++) {
            fprintf(f, "%s%.*g", j == 0 ? "" : " ", precision, bloc[i][j]);
        }
        fputc('\n', f);
    }
}

/** Ecrit les six blocs de poids et de biais de r, dans l'ordre du format. */
static void ecrire_parametres(FILE *f, const Reseau *r, int precision)
{
    ecrire_bloc(f, "W1", N_IN, N_H1, r->W1, precision);
    ecrire_bloc(f, "B1", 1, N_H1, &r->b1, precision);
    ecrire_bloc(f, "W2", N_H1, N_H2, r->W2, precision);
    ecrire_bloc(f, "B2", 1, N_H2, &r->b2, precision);
    ecrire_bloc(f, "W3", N_H2, N_OUT, r->W3, precision);
    ecrire_bloc(f, "B3", 1, N_OUT, &r->b3, precision);
}

/** Affiche l'architecture, l'activation et les parametres de r. */
void reseau_afficher(const Reseau *r)
{
    printf("Reseau %d-%d-%d-%d | activation : %s | %d parametres\n",
           N_IN, N_H1, N_H2, N_OUT,
           r->activation == ACT_RELU ? "ReLU" : "Sigmoide",
           reseau_nb_parametres());
    ecrire_parametres(stdout, r, 6);
}

/** Renvoie 1 si les bornes sont finies et dans le bon ordre. */
static int bornes_valides(double min, double max)
{
    return isfinite(min) && isfinite(max) && min <= max;
}

/** Renvoie 1 si toutes les cases du bloc sont des nombres finis. */
static int bloc_fini(int lignes, int colonnes, const double bloc[lignes][colonnes])
{
    int i, j;

    for (i = 0; i < lignes; i++) {
        for (j = 0; j < colonnes; j++) {
            if (!isfinite(bloc[i][j])) {
                return 0;
            }
        }
    }
    return 1;
}

/** Sauvegarde r, nz et ses hyperparametres dans chemin. Renvoie 0 ou -1. */
int reseau_sauvegarder(const Reseau *r, const Normalisation *nz,
                       int nb_epoques, double eta, const char *chemin)
{
    FILE *f;
    int i, erreur;

    if ((r->activation != ACT_SIGMOIDE && r->activation != ACT_RELU)
        || nb_epoques < 0 || !isfinite(eta) || eta <= 0.0
        || !bloc_fini(N_IN, N_H1, r->W1) || !bloc_fini(1, N_H1, &r->b1)
        || !bloc_fini(N_H1, N_H2, r->W2) || !bloc_fini(1, N_H2, &r->b2)
        || !bloc_fini(N_H2, N_OUT, r->W3) || !bloc_fini(1, N_OUT, &r->b3)
        || !bornes_valides(nz->min_y, nz->max_y)) {
        fprintf(stderr, "[RESEAU] Parametres ou bornes invalides.\n");
        return -1;
    }
    for (i = 0; i < NB_ENTREES; i++) {
        if (!bornes_valides(nz->min_x[i], nz->max_x[i])) {
            fprintf(stderr, "[RESEAU] Bornes invalides pour %s.\n", noms_variables[i]);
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
    ecrire_parametres(f, r, DECIMAL_DIG);
    fprintf(f, "NORMALISATION\n");
    for (i = 0; i < NB_ENTREES; i++) {
        fprintf(f, "%s %.*g %.*g\n", noms_variables[i],
                DECIMAL_DIG, nz->min_x[i], DECIMAL_DIG, nz->max_x[i]);
    }
    fprintf(f, "%s %.*g %.*g\n", noms_variables[NB_ENTREES],
            DECIMAL_DIG, nz->min_y, DECIMAL_DIG, nz->max_y);

    erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        fprintf(stderr, "[RESEAU] Erreur d'ecriture dans %s.\n", chemin);
        return -1;
    }
    return 0;
}

/** Renvoie 1 si le prochain mot du flux f correspond a attendu. */
static int lire_etiquette(FILE *f, const char *attendu)
{
    char mot[TAILLE_JETON];

    return fscanf(f, "%63s", mot) == 1 && strcmp(mot, attendu) == 0;
}

/** Lit un entier non negatif verifie, et renvoie 1 en cas de succes. */
static int lire_entier(FILE *f, int *valeur)
{
    char mot[TAILLE_JETON], *fin;
    long nombre;

    if (fscanf(f, "%63s", mot) != 1 || strlen(mot) == sizeof mot - 1) {
        return 0;
    }
    errno = 0;
    nombre = strtol(mot, &fin, 10);
    if (fin == mot || *fin != '\0' || errno == ERANGE || nombre < 0 || nombre > INT_MAX) {
        return 0;
    }
    *valeur = (int)nombre;
    return 1;
}

/** Lit un reel fini et renvoie 1 en cas de succes. */
static int lire_reel(FILE *f, double *valeur)
{
    char mot[TAILLE_JETON], *fin;
    double nombre;

    if (fscanf(f, "%63s", mot) != 1 || strlen(mot) == sizeof mot - 1) {
        return 0;
    }
    nombre = strtod(mot, &fin);
    if (fin == mot || *fin != '\0' || !isfinite(nombre)) {
        return 0;
    }
    *valeur = nombre;
    return 1;
}

/** Lit le bloc attendu et verifie ses dimensions. Renvoie 1 si tout est lu. */
static int lire_bloc(FILE *f, const char *nom, int lignes, int colonnes,
                     double bloc[lignes][colonnes])
{
    int i, j, n, m;

    if (!lire_etiquette(f, nom) || !lire_entier(f, &n) || n != lignes
        || !lire_entier(f, &m) || m != colonnes) {
        return 0;
    }
    for (i = 0; i < lignes; i++) {
        for (j = 0; j < colonnes; j++) {
            if (!lire_reel(f, &bloc[i][j])) {
                return 0;
            }
        }
    }
    return 1;
}

/** Valide l'architecture et lit l'activation et les hyperparametres. */
static int lire_entete(FILE *f, int *act, int *epoques, double *eta)
{
    char ligne[96];
    int n_in, n_h1, n_h2, n_out, parametres;

    if (fgets(ligne, sizeof ligne, f) == NULL) {
        return 0;
    }
    ligne[strcspn(ligne, "\r\n")] = '\0';
    return strcmp(ligne, ENTETE_MODELE) == 0
        && lire_etiquette(f, "ARCHITECTURE")
        && lire_entier(f, &n_in) && n_in == N_IN
        && lire_entier(f, &n_h1) && n_h1 == N_H1
        && lire_entier(f, &n_h2) && n_h2 == N_H2
        && lire_entier(f, &n_out) && n_out == N_OUT
        && lire_etiquette(f, "ACTIVATION")
        && lire_entier(f, act) && (*act == ACT_SIGMOIDE || *act == ACT_RELU)
        && lire_etiquette(f, "EPOQUES") && lire_entier(f, epoques)
        && lire_etiquette(f, "ETA") && lire_reel(f, eta) && *eta > 0.0
        && lire_etiquette(f, "PARAMETRES")
        && lire_entier(f, &parametres) && parametres == reseau_nb_parametres();
}

/** Lit les bornes de normalisation et verifie la fin du fichier. */
static int lire_normalisation(FILE *f, Normalisation *nz)
{
    int i;
    char surplus;

    if (!lire_etiquette(f, "NORMALISATION")) {
        return 0;
    }
    for (i = 0; i < NB_ENTREES; i++) {
        if (!lire_etiquette(f, noms_variables[i])
            || !lire_reel(f, &nz->min_x[i]) || !lire_reel(f, &nz->max_x[i])
            || !bornes_valides(nz->min_x[i], nz->max_x[i])) {
            return 0;
        }
    }
    return lire_etiquette(f, noms_variables[NB_ENTREES])
        && lire_reel(f, &nz->min_y) && lire_reel(f, &nz->max_y)
        && bornes_valides(nz->min_y, nz->max_y)
        && fscanf(f, " %c", &surplus) == EOF && !ferror(f);
}

/** Recharge r et nz depuis chemin. Renvoie -1 sans les modifier si invalide. */
int reseau_charger(Reseau *r, Normalisation *nz, const char *chemin)
{
    Reseau modele = {0};
    Normalisation normalisation;
    int act, epoques, valide;
    double eta;
    FILE *f = fopen(chemin, "r");

    if (f == NULL) {
        perror(chemin);
        return -1;
    }
    valide = lire_entete(f, &act, &epoques, &eta)
        && lire_bloc(f, "W1", N_IN, N_H1, modele.W1)
        && lire_bloc(f, "B1", 1, N_H1, &modele.b1)
        && lire_bloc(f, "W2", N_H1, N_H2, modele.W2)
        && lire_bloc(f, "B2", 1, N_H2, &modele.b2)
        && lire_bloc(f, "W3", N_H2, N_OUT, modele.W3)
        && lire_bloc(f, "B3", 1, N_OUT, &modele.b3)
        && lire_normalisation(f, &normalisation);
    if (fclose(f) != 0 || !valide) {
        fprintf(stderr, "[RESEAU] Modele incompatible ou incomplet : %s.\n", chemin);
        return -1;
    }
    modele.activation = (Activation)act;
    *r = modele;
    *nz = normalisation;
    printf("[RESEAU] Modele charge (%d epoques, eta = %.6g).\n", epoques, eta);
    return 0;
}
