# EcoSmart Building — Réseau et représentation des connexions

## Figure pour la partie 3 · Architecture

![Architecture du réseau 5–8–4–1](figures/architecture.png)

**Figure 1.** Les cinq mesures entrent dans un réseau à deux couches cachées, composées respectivement de huit et quatre neurones. Le dernier neurone fournit une prédiction ramenée en kilowattheures après dénormalisation. Chaque matrice comporte une ligne par neurone source et une colonne par neurone destination.

## 4. Structures de données

Le réseau forme un graphe orienté pondéré. Chaque neurone est un sommet, et chaque connexion entre deux neurones est un arc portant un poids réel. Les arcs joignent exclusivement des couches successives et vont toujours vers la couche suivante. Le graphe est donc acyclique. Il comporte **18 sommets et 76 arcs**. Les trois couches après l’entrée comportent 13 biais, soit **89 paramètres** au total.

Les matrices `W1[5][8]`, `W2[8][4]` et `W3[4][1]` représentent les connexions entre couches adjacentes. La convention `W[i][j]` désigne le poids du neurone source `i` vers le neurone destination `j`. Par exemple, `W2[3][1]` relie les sommets globaux 8 et 14. La matrice globale contient donc la case `adj[8][14] = W2[3][1]`.

| Représentation | Stockage des poids | Accès et usage |
|---|---|---|
| Matrice globale `18 × 18` | 324 cases, dont 76 correspondent à un arc, soit 23,5 % | Accès direct par deux indices. Les 248 cases restantes sont inutilisées par le réseau. |
| Trois matrices de couches | 76 cases, toutes affectées à des connexions | Accès en `O(1)`. Les dimensions fixes et les lignes contiguës facilitent le calcul des sommes. |
| Listes d’adjacence | Un élément par arc avec un indice destination, un poids et un lien | Recherche d’un voisin en `O(deg(u))` au pire. Cette représentation devient intéressante si les connexions sont rares ou évoluent pendant l’exécution. |

La structure C `Reseau` conserve les poids, les biais, les sommes pondérées, les activations et les termes de correction de chaque couche. Elle est allouée par `malloc`, passée aux fonctions par pointeur et libérée par `free`. L’activation est représentée par une énumération. Le module de données utilise `Echantillon` pour une ligne, `Dataset` pour un tableau dynamique d’exemples et `Normalisation` pour les bornes Min–Max.

Le module réseau peut construire la matrice globale pour vérifier la position des connexions. Les parcours déterminent l’existence d’un arc à partir de la topologie. Un poids égal à zéro traduit une contribution de valeur nulle dans le calcul, tandis que sa connexion reste présente dans l’architecture.

## 5. Parcours BFS et DFS et choix du BPF

Le **BFS** utilise une file FIFO. Les cinq entrées sont marquées et placées dans la file au niveau zéro. À chaque retrait, les voisins non encore marqués reçoivent le niveau suivant et sont ajoutés en fin de file. Dans ce réseau, toutes les entrées sont ainsi visitées avant la première couche cachée, puis viennent la seconde et la sortie.

Le **DFS** explore récursivement chaque branche jusqu’à son extrémité et revient ensuite au dernier point de bifurcation. Dans un graphe orienté général, une variante peut reconnaître un cycle en distinguant les sommets encore dans la pile de récursion des sommets déjà traités. Le parcours de démonstration affiche l’ordre de visite. Ici, chaque entrée ouvre (8 × 4) chemins vers la sortie, soit 160 chemins sur les cinq entrées.

Extrait du test autonome :

```text
BFS (largeur) : E0(n0) E1(n0) E2(n0) E3(n0) E4(n0) H1_0(n1) H1_1(n1)
  H1_2(n1) H1_3(n1) H1_4(n1) H1_5(n1) H1_6(n1) H1_7(n1) H2_0(n2)
  H2_1(n2) H2_2(n2) H2_3(n2) S0(n3)
DFS (profondeur) depuis 0 : E0 H1_0 H2_0 S0 H2_1 H2_2 H2_3
  H1_1 H1_2 H1_3 H1_4 H1_5 H1_6 H1_7
```

La propagation avant respecte les dépendances des couches. Pour calculer `H2_0`, il faut les activations des huit neurones de la première couche cachée, alors que le DFS atteint `H2_0` dès sa première branche. L’ordre par couches observé avec le BFS convient donc à la propagation avant. Le programme effectue ce calcul avec des boucles sur les matrices de poids. La rétropropagation suit les couches en sens inverse, calcule tous les termes d’erreur à partir des poids courants, puis met à jour les paramètres.

Avec des listes de voisins, BFS et DFS ont un coût temporel de `O(V+E)`. Dans l’implémentation de démonstration, la boucle teste chaque destination possible pour un sommet visité. Le coût maximal est donc `O(V²)`, avec une mémoire auxiliaire en `O(V)`. La prédiction parcourt directement les trois matrices de couches.

## 6. Modèle d’apprentissage retenu

Un perceptron multicouche (MLP) entraîné par rétropropagation convient à cette tâche de régression. Chaque exemple est décrit par cinq valeurs tabulaires. Les couches et les activations non linéaires permettent de représenter les effets combinés des mesures. Par exemple, la consommation peut augmenter par temps froid sous l’effet du chauffage, et l’influence de la luminosité peut varier selon l’occupation du bâtiment.

Le plan d’équipe prévoit la sigmoïde comme activation par défaut et une cible normalisée. L’interface permet aussi l’utilisation de ReLU dans les couches cachées avec une sortie linéaire. Les réglages définitifs et la comparaison avec la régression linéaire sont à documenter à partir des résultats du programme intégré.

Un CNN exploite des voisinages spatiaux, par exemple dans une image. Ici, chaque colonne décrit une mesure distincte. Un RNN ou un LSTM deviendrait envisageable avec des séries horodatées et ordonnées. Le CSV fourni ne comporte pas de colonne d’horodatage.

## Annexe · Indexation des sommets

![Graphe orienté indexé de 0 à 17](figures/graphe_indexe.png)

**Figure 2.** Indices 0 à 4 pour les entrées, 5 à 12 pour la première couche cachée, 13 à 16 pour la seconde et 17 pour la sortie. Le trajet orange illustre la première branche du DFS depuis le sommet 0. Compléter l’annexe avec les six blocs de valeurs issus de `resultats/poids_finaux.txt` après entraînement.

## Oral · Diapositives 3 et 4

**Diapositive 3 · Architecture.** Le réseau reçoit cinq mesures. Il comporte deux couches cachées de huit et quatre neurones, puis une sortie. Chaque flèche représente une connexion entre deux couches. Les matrices stockent 76 poids et nous ajoutons 13 biais, soit 89 paramètres. L’initialisation aléatoire permet aux neurones d’une même couche d’apprendre des relations différentes.

**Diapositive 4 · Choix de représentation et parcours.** La matrice globale contient 324 cases, alors que les trois matrices de couches utilisent 76 cases et donnent accès directement à chaque poids. Le BFS montre l’ordre dans lequel les couches doivent être traitées lors de la propagation avant. Le DFS atteint la sortie avant d’avoir exploré toutes les dépendances. Lors de l’entraînement, la rétropropagation calcule les termes d’erreur de la sortie vers les premières couches.
