# Guide d’intégration du module réseau

## Du CSV à la prédiction

EcoSmart estime la consommation horaire d’un bâtiment à partir de cinq mesures. Le fichier `data/energie_batiment.csv` contient 520 exemples. Chaque ligne associe les mesures à la consommation observée.

| Colonne | Unité | Plage observée dans le CSV |
|---|---|---|
| `TempInt` | °C | 18 à 26 |
| `TempExt` | °C | −5 à 40 |
| `Humid` | % | 20 à 86 |
| `Luminosite` | lux | 0 à 914 |
| `Presence` | indicateur binaire | 0 ou 1 |
| `Conso` | kWh | 83 à 603 |

1. **Préparation.** Roberto lit et valide les lignes du CSV. Le mélange de Fisher–Yates utilise une graine fixe. Le programme conserve 416 exemples pour l’entraînement et 104 pour le test. Les bornes de normalisation Min–Max sont calculées sur l’entraînement et appliquées aux deux ensembles, y compris à la cible.
2. **Initialisation.** Le module de Seyf alloue un `Reseau` de taille `5 → 8 → 4 → 1` et initialise ses poids et ses biais. Il réserve également les tableaux nécessaires aux calculs d’Enzo.
3. **Prédiction.** Pour chaque neurone, Enzo calcule `z[j] = b[j] + Σ a[i] × W[i][j]`, puis applique la fonction d’activation. Le plan prévoit une activation sigmoïde par défaut. Le mode ReLU prévoit une activation ReLU dans les couches cachées et une sortie linéaire.
4. **Apprentissage.** La rétropropagation calcule tous les gradients à partir des poids courants, puis les paramètres sont mis à jour. Le plan propose comme point de départ 3 000 époques et un taux d’apprentissage de 0,5 avec la sigmoïde.
5. **Évaluation.** Les prédictions sont ramenées en kWh avec `y = min_y + y_norm × (max_y − min_y)`. Le jeu de test donne la RMSE, la MAE et le coefficient R². Le programme produit `erreurs_epoques.csv`, `predictions_test.csv` et `poids_finaux.txt`.

## Module de Seyf

| Fonction ou type | Rôle |
|---|---|
| `Reseau` | Stocke les poids, les biais, les sommes pondérées, les activations et les termes d’erreur. |
| `reseau_creer`, `reseau_liberer` | Allouent et libèrent une instance du réseau. |
| `reseau_initialiser`, `reseau_afficher` | Initialisent ou affichent les poids et les biais. Les poids sont tirés entre `-sqrt(6/n)` et `+sqrt(6/n)`, où `n` est le nombre d’entrées du neurone. Les biais partent de zéro. |
| `graphe_construire_adjacence` | Construit la matrice globale `18 × 18` en plaçant les trois blocs de poids aux indices correspondants. |
| `graphe_parcours_bfs`, `graphe_parcours_dfs` | Illustrent la visite par niveaux et l’exploration en profondeur. |
| `reseau_sauvegarder`, `reseau_charger` | Écrivent et relisent les paramètres appris, les bornes Min–Max et les réglages de l’entraînement. |

`W1[2][4]` désigne la connexion de l’entrée `Humid` au neurone d’indice local 4 de la première couche cachée. Son indice global est `5 + 4 = 9`. On retrouve donc ce poids dans `adj[2][9]`. Le réseau totalise **76 poids et 13 biais**, soit 89 paramètres.

### Interfaces et vérifications

- Enzo utilise les tableaux `W1/W2/W3`, `b1/b2/b3`, `z1/a1/z2/a2/z3/sortie` et `d1/d2/d3`. La prédiction normalisée se trouve dans `r->sortie[0]`.
- Roberto appelle `reseau_sauvegarder(r, &nz, hp.nb_epoques, hp.eta, "resultats/poids_finaux.txt")` après un entraînement réussi. Lors d’un chargement, `r` et `nz` doivent déjà désigner des objets valides. Une nouvelle prédiction nécessite un nouvel appel à la propagation avant.
- Un poids peut atteindre zéro pendant l’apprentissage. Les parcours suivent les connexions définies par l’architecture.
- Le code utilise une file de 18 cases pour BFS, car la topologie est fixe et chaque sommet est marqué dès son ajout. DFS utilise la récursion. La détection de cycles dans un graphe général demanderait une distinction entre les sommets en cours de visite et les sommets traités.
- Lancer `mingw32-make test-reseau` sous Windows ou `make test-reseau` sous Linux/WSL. Refaire le test après toute modification des interfaces communes.

## Travail d’équipe sur GitHub

Les interfaces et le CSV sont communs aux trois membres. Chacun part de `main`, travaille sur sa branche et ouvre une pull request vers `main`. Les branches prévues sont `roberto-donnees`, `seyf-reseau` et `enzo-apprentissage`. Après avoir enregistré son travail dans un commit, chacun peut mettre sa branche à jour avec `git fetch origin` puis `git merge origin/main`. Toute modification d’un fichier `.h` commun se discute avec les deux autres membres.

Pour repartir du dépôt GitHub :

```bash
git clone https://github.com/sdjilaliayad-edu/EcoSmart-B2.git
cd EcoSmart-B2
git fetch origin
git switch --track origin/seyf-reseau
```

Le dernier ordre s’applique si la branche locale `seyf-reseau` n’existe pas encore. Le code de Seyf est disponible dans la [pull request réseau](https://github.com/sdjilaliayad-edu/EcoSmart-B2/pull/1). Roberto a ouvert la [pull request données](https://github.com/sdjilaliayad-edu/EcoSmart-B2/pull/2). Pour le détail des responsabilités et du déroulé, voir le [plan d’équipe](organisation/00_PLAN_EQUIPE_ET_GITHUB.md).

## Rendu

Après intégration, vérifier la compilation, un entraînement avec `--auto`, une prédiction au clavier et les trois fichiers de résultats. Le rapport final comporte au moins dix pages de contenu. Il comprend la courbe d’erreur, la comparaison d’au moins dix prédictions aux valeurs réelles et les mesures obtenues sur le test. Les chiffres du dossier d’analyse et du plan sont des repères. Le rapport doit reprendre les valeurs mesurées sur la version intégrée de l’équipe.

Le rendu comporte aussi le code, le CSV, les résultats et le support de présentation en PDF. Le nom de l’archive suit la convention `B2_Groupe<N>_HERNANDEZ_DJILALIAYAD_<NomEnzo>.zip`. Les résultats d’entraînement étant générés localement, les ajouter à l’archive de rendu.
