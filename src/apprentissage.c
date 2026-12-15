/*apprentissage.c*/
/*Auteur : Enzo (Membre 3 - Apprentissage automatique) */
/*Role : propagation avant, retropropagation, entrainement, evaluation et prediction */

#include <stdio.h>
#include <math.h>
#include "apprentissage.h"


/*Fonction d'activation d'un neurone */
/*Parametres : z la somme ponderee, act le choix (sigmoide ou ReLU) */
/*Retour : la valeur du neurone */
double activation(double z, Activation act){

    if (act == ACT_RELU){
        if (z > 0){
            return z;
        }
        return 0;
    }
    return 1.0 / (1.0 + exp(-z));
}


/*Derivee de l'activation, utilisee par la retropropagation */
/*Parametres : z la somme ponderee, a = activation(z) deja calcule, act le choix */
/*Retour : la derivee (pour la sigmoide : a * (1 - a)) */
double activation_derivee(double z, double a, Activation act){

    if (act == ACT_RELU){
        if (z > 0){
            return 1;
        }
        return 0;
    }
    return a * (1.0 - a);
}


/*Propagation avant : calcule la prediction couche par couche */
/*Chaque neurone fait : z = biais + somme(poids * valeur d'avant), puis activation(z) */
/*Parametres : r le reseau (garde les z et les a), x les 5 entrees normalisees */
/*Retour : rien, la prediction est dans r->sortie[0] */
void propagation_avant(Reseau *r, const double x[N_IN]){

    /*entrees -> couche cachee 1 */
    for (int j = 0; j < N_H1; j++){
        r->z1[j] = r->b1[j];
        for (int i = 0; i < N_IN; i++){
            r->z1[j] += x[i] * r->W1[i][j];
        }
        r->a1[j] = activation(r->z1[j], r->activation);
    }

    /*couche cachee 1 -> couche cachee 2 */
    for (int j = 0; j < N_H2; j++){
        r->z2[j] = r->b2[j];
        for (int i = 0; i < N_H1; i++){
            r->z2[j] += r->a1[i] * r->W2[i][j];
        }
        r->a2[j] = activation(r->z2[j], r->activation);
    }

    /*couche cachee 2 -> sortie */
    for (int j = 0; j < N_OUT; j++){
        r->z3[j] = r->b3[j];
        for (int i = 0; i < N_H2; i++){
            r->z3[j] += r->a2[i] * r->W3[i][j];
        }
        if (r->activation == ACT_RELU){
            r->sortie[j] = r->z3[j];        /*sortie lineaire avec ReLU */
        }
        else {
            r->sortie[j] = activation(r->z3[j], r->activation);
        }
    }
}


/*Retropropagation : corrige les poids et les biais pour un exemple */
/*Il faut avoir appele propagation_avant avec le meme x juste avant */
/*Parametres : r le reseau, x les entrees, y la vraie valeur normalisee, eta le taux */
/*Retour : rien, les poids de r sont modifies */
void retropropagation(Reseau *r, const double x[N_IN], double y, double eta){

    /*1) tous les deltas d'abord, de la sortie vers l'entree */
    for (int k = 0; k < N_OUT; k++){
        r->d3[k] = r->sortie[k] - y;
        if (r->activation == ACT_SIGMOIDE){
            r->d3[k] *= activation_derivee(r->z3[k], r->sortie[k], r->activation);
        }
    }

    for (int j = 0; j < N_H2; j++){
        double somme = 0;
        for (int k = 0; k < N_OUT; k++){
            somme += r->W3[j][k] * r->d3[k];
        }
        r->d2[j] = somme * activation_derivee(r->z2[j], r->a2[j], r->activation);
    }

    for (int i = 0; i < N_H1; i++){
        double somme = 0;
        for (int j = 0; j < N_H2; j++){
            somme += r->W2[i][j] * r->d2[j];
        }
        r->d1[i] = somme * activation_derivee(r->z1[i], r->a1[i], r->activation);
    }

    /*2) ensuite seulement on corrige : W = W - eta * valeur de depart * delta d'arrivee */
    for (int j = 0; j < N_H1; j++){
        for (int i = 0; i < N_IN; i++){
            r->W1[i][j] -= eta * x[i] * r->d1[j];
        }
        r->b1[j] -= eta * r->d1[j];
    }

    for (int j = 0; j < N_H2; j++){
        for (int i = 0; i < N_H1; i++){
            r->W2[i][j] -= eta * r->a1[i] * r->d2[j];
        }
        r->b2[j] -= eta * r->d2[j];
    }

    for (int j = 0; j < N_OUT; j++){
        for (int i = 0; i < N_H2; i++){
            r->W3[i][j] -= eta * r->a2[i] * r->d3[j];
        }
        r->b3[j] -= eta * r->d3[j];
    }
}


/*Erreur quadratique moyenne du reseau sur un dataset normalise */
/*Parametres : r le reseau, ds les donnees (train ou test) */
/*Retour : la MSE (0 si le dataset est vide) */
double calculer_mse(Reseau *r, const Dataset *ds){

    double somme = 0;

    if (ds->n == 0){
        return 0;
    }
    for (int i = 0; i < ds->n; i++){
        propagation_avant(r, ds->tab[i].x);
        double ecart = r->sortie[0] - ds->tab[i].y;
        somme += ecart * ecart;
    }
    return somme / ds->n;
}


/*Montre une seule correction sur un exemple : l'erreur doit baisser */
/*Parametres : r le reseau (ses poids sont modifies), e l'exemple normalise, eta le taux */
/*Retour : rien, affiche les resultats */
void demo_une_iteration(Reseau *r, const Echantillon *e, double eta){

    double ecart;

    propagation_avant(r, e->x);
    ecart = r->sortie[0] - e->y;
    printf("Valeur reelle (normalisee) : %.4f\n", e->y);
    printf("Avant correction : prediction = %.4f | erreur = %.6f\n", r->sortie[0], ecart * ecart);

    retropropagation(r, e->x, e->y, eta);
    printf("Delta de sortie = %.6f\n", r->d3[0]);

    propagation_avant(r, e->x);
    ecart = r->sortie[0] - e->y;
    printf("Apres correction : prediction = %.4f | erreur = %.6f\n", r->sortie[0], ecart * ecart);
}


/*Entraine le reseau : a chaque epoque on passe une fois sur toutes les lignes du train */
/*Parametres : r le reseau, train et test normalises (train est remelange), */
/*             hp les reglages, fichier_erreurs le csv des MSE a ecrire */
/*Retour : 0 si ok, -1 si le fichier ne s'ouvre pas */
int entrainer(Reseau *r, Dataset *train, const Dataset *test,
              const Hyperparametres *hp, const char *fichier_erreurs){

    FILE *f = fopen(fichier_erreurs, "w");
    if (f == NULL){
        printf("Impossible d'ouvrir %s\n", fichier_erreurs);
        return -1;
    }
    fprintf(f, "epoque;mse_train;mse_test\n");

    for (int ep = 1; ep <= hp->nb_epoques; ep++){

        dataset_melanger(train->tab, train->n);

        for (int i = 0; i < train->n; i++){
            propagation_avant(r, train->tab[i].x);
            retropropagation(r, train->tab[i].x, train->tab[i].y, hp->eta);
        }

        /*le test sert seulement a mesurer, jamais a corriger les poids */
        double mse_train = calculer_mse(r, train);
        double mse_test = calculer_mse(r, test);
        fprintf(f, "%d;%.6f;%.6f\n", ep, mse_train, mse_test);

        if (ep == 1 || (hp->affichage > 0 && ep % hp->affichage == 0)){
            printf("Epoque %4d | MSE train = %.6f | MSE test = %.6f\n", ep, mse_train, mse_test);
        }
    }

    fclose(f);
    return 0;
}


/*Evalue le reseau sur le test, en kWh */
/*Parametres : r le reseau, test le jeu de test normalise, nz les bornes, */
/*             fichier_predictions le csv a ecrire (NULL = pas de fichier) */
/*Retour : RMSE, MAE et R2 (tout a 0 si le test est vide) */
Metriques evaluer(Reseau *r, const Dataset *test, const Normalisation *nz,
                  const char *fichier_predictions){

    Metriques m = {0, 0, 0};
    double somme_carres = 0;    /*somme des ecarts au carre */
    double somme_abs = 0;       /*somme des ecarts sans le signe */
    double somme_total = 0;     /*ecarts a la moyenne, pour le R2 */
    double moyenne = 0;

    if (test->n == 0){
        return m;
    }

    FILE *f = NULL;
    if (fichier_predictions != NULL){
        f = fopen(fichier_predictions, "w");
        if (f == NULL){
            printf("Impossible d'ouvrir %s\n", fichier_predictions);
        }
    }
    if (f != NULL){
        fprintf(f, "reel;predit;ecart\n");
    }

    for (int i = 0; i < test->n; i++){
        moyenne += denormaliser_y(test->tab[i].y, nz);
    }
    moyenne = moyenne / test->n;

    for (int i = 0; i < test->n; i++){
        propagation_avant(r, test->tab[i].x);
        double reel = denormaliser_y(test->tab[i].y, nz);
        double predit = denormaliser_y(r->sortie[0], nz);
        double ecart = predit - reel;

        somme_carres += ecart * ecart;
        somme_abs += fabs(ecart);
        somme_total += (reel - moyenne) * (reel - moyenne);

        if (f != NULL){
            fprintf(f, "%.1f;%.1f;%.1f\n", reel, predit, ecart);
        }
    }

    if (f != NULL){
        fclose(f);
    }

    m.rmse = sqrt(somme_carres / test->n);
    m.mae = somme_abs / test->n;
    if (somme_total > 0){
        m.r2 = 1.0 - somme_carres / somme_total;
    }
    return m;
}


/*Predit la consommation pour 5 valeurs de capteurs */
/*Parametres : r le reseau entraine, brut les 5 valeurs non normalisees, nz les bornes */
/*Retour : la consommation predite en kWh */
double predire_kwh(Reseau *r, const double brut[N_IN], const Normalisation *nz){

    double x[N_IN];

    normaliser_entree(brut, x, nz);
    propagation_avant(r, x);
    return denormaliser_y(r->sortie[0], nz);
}
