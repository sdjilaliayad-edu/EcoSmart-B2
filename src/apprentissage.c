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
