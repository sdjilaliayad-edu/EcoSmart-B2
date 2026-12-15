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
