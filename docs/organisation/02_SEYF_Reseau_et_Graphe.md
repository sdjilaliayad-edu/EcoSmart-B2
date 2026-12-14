# 🕸️ SEYF — Membre 2 « Réseau & représentation des connexions »

> [!IMPORTANT]
> **Ta mission en 3 lignes**
> 1. **Construire le « cerveau vide »** : la structure `Reseau` (5 → 8 → 4 → 1), ses matrices d'adjacence `W1`, `W2`, `W3`, ses biais, et l'initialisation aléatoire des **89 paramètres**.
> 2. **Montrer que c'est un graphe** : matrice d'adjacence globale, parcours **BFS** et **DFS** (c'est le Cours 5, tu sais déjà le faire).
> 3. **Sauvegarder / recharger** le modèle (`poids_finaux.txt`), et rédiger les parties **4, 5, 6** du rapport + **les schémas du réseau**.

> 📎 Lis d'abord `00_PLAN_EQUIPE_ET_GITHUB.md` (rôles, contrat `.h`, planning, GitHub).

---

## 🗺️ Ta place dans le projet

```mermaid
flowchart LR
    ROB["👑 Roberto<br/>données normalisées"] --> ENZO
    subgraph SEYF["🕸️ TOI — reseau.c"]
        C["reseau_creer<br/>malloc"] --> I["reseau_initialiser<br/>89 valeurs aléatoires"]
        G["graphe_* <br/>adjacence 18x18, BFS, DFS"]
        SV["reseau_sauvegarder<br/>reseau_charger"]
    end
    I --> ENZO["🤖 Enzo<br/>lit et MODIFIE tes W1 W2 W3<br/>pendant l'apprentissage"]
    ENZO --> SV
    SV --> F[("resultats/poids_finaux.txt")]
    classDef me fill:#16a34a,stroke:#14532d,color:#fff
    classDef other fill:#f3f4f6,stroke:#9ca3af,color:#000
    class C,I,G,SV me
    class ROB,ENZO other
```

| Livrable | Fichier | Points liés |
|---|---|---|
| Structures + matrices + init + modules | `include/reseau.h`, `src/reseau.c` | **3 pts** code |
| Sauvegarde / rechargement | `reseau_sauvegarder`, `reseau_charger` | une partie des 3 pts « fichiers résultats » + bonus |
| Rapport 4, 5, 6 | Structures, BFS/DFS + BPF, choix du MLP | **3 + 1 pts** |
| Schémas | schéma 5→8→4→1 (partie 3) + schéma indexé (annexe) | aide les 3 pts « modélisation » |
| Oral | Slides 3 et 4 | ta part des 10 pts |

---

## 🧠 Comprendre avant de coder (5 min)

### Un réseau de neurones EST un graphe

| Théorie des graphes (Cours 5) | Réseau de neurones |
|---|---|
| Sommet | Neurone |
| Arc orienté u → v | Connexion du neurone u (couche k) vers v (couche k + 1) |
| Poids de l'arc | Poids synaptique `W[u][v]` (un réel, appris) |
| Graphe orienté **pondéré**, **sans cycle** (DAG) | Réseau *feedforward* |
| Matrice d'adjacence `adj[MAX][MAX]` | `W1[5][8]`, `W2[8][4]`, `W3[4][1]` |

```mermaid
flowchart LR
    subgraph E["Entrée (5)"]
        E0((TempInt)) 
        E1((TempExt))
        E2((Humid))
        E3((Lum))
        E4((Presence))
    end
    subgraph H1["Cachée 1 (8)"]
        h0((h1_0)) 
        h1((h1_1))
        hd((...))
        h7((h1_7))
    end
    subgraph H2["Cachée 2 (4)"]
        k0((h2_0))
        k1((h2_1))
        k2((h2_2))
        k3((h2_3))
    end
    subgraph S["Sortie (1)"]
        o((Conso))
    end
    E0 & E1 & E2 & E3 & E4 -->|"W1 [5][8]<br/>40 poids"| h0 & h1 & hd & h7
    h0 & h1 & hd & h7 -->|"W2 [8][4]<br/>32 poids"| k0 & k1 & k2 & k3
    k0 & k1 & k2 & k3 -->|"W3 [4][1]<br/>4 poids"| o
```

**Comptage des 89 paramètres :** `40 + 8` (W1 + b1) `+ 32 + 4` (W2 + b2) `+ 4 + 1` (W3 + b3) `= 89`.

### Pourquoi 3 matrices « par couche » et pas une grande matrice 18×18 ? (résultat réel de ton code)

```
Graphe : 18 sommets, 76 arcs ponderes
Matrice globale 18x18 : 324 cases, remplie a 23.5 %
Matrices par couche W1+W2+W3 : 76 cases, remplies a 100.0 %
```

| Représentation | Mémoire | Remplissage | Accès à un poids | Verdict pour ce projet |
|---|---|---|---|---|
| Matrice globale 18×18 | 324 doubles | 23,5 % (76 % de zéros inutiles) | O(1) | ❌ gaspillage |
| **3 matrices par couche** | **76 doubles** | **100 %** (réseau *fully connected*) | **O(1)**, cases contiguës en mémoire | ✅ **choix retenu** |
| Listes d'adjacence (Cours 4 + 5) | 76 nœuds + 76 pointeurs + 18 têtes | — | O(degré) : il faut parcourir la liste | ✅ seulement si le réseau était **épars** (*pruning*) ou **dynamique** (neurones ajoutés/supprimés) |

---

## 📦 SEMAINE 1 — Structure et initialisation

### Étape 1 — `reseau.h` (ton 1er commit)

Commite exactement le `reseau.h` du fichier 00 (§3.3), avec **toi** en `@author`. Points à savoir expliquer :
- `#define N_IN NB_ENTREES` → on ne répète pas « 5 », il vient de `csv.h` (une seule source de vérité) ;
- `typedef enum { ACT_SIGMOIDE, ACT_RELU } Activation;` → **exigé** : l'activation se choisit par `enum` ;
- `z1, a1, z2, a2, z3, sortie` → Enzo en a besoin : la propagation avant les **mémorise**, la rétropropagation les **relit** ;
- `d1, d2, d3` → les erreurs locales (δ) calculées par Enzo.

```bash
git checkout -b seyf-reseau
git add include/reseau.h
git commit -m "feat(reseau): structure Reseau 5-8-4-1 et enum Activation #5"
git push -u origin seyf-reseau
```

### Étape 2 — Créer et libérer

```c
/**
 * Alloue un reseau sur le tas et initialise ses poids.
 * @param act  fonction d'activation choisie
 * @return     pointeur vers le reseau, ou NULL si malloc echoue
 */
Reseau *reseau_creer(Activation act)
{
    Reseau *r = malloc(sizeof(Reseau));
    if (r == NULL) {
        fprintf(stderr, "[RESEAU] allocation impossible\n");
        return NULL;
    }
    r->activation = act;
    reseau_initialiser(r);
    return r;
}
```
```c
/**
 * Libere la memoire du reseau.
 * @param r  reseau a liberer (NULL accepte)
 */
void reseau_liberer(Reseau *r)
{
    free(r);
}
```
```c
/**
 * Nombre total de parametres appris (poids + biais).
 * @return 5*8 + 8 + 8*4 + 4 + 4*1 + 1 = 89
 */
int reseau_nb_parametres(void)
{
    return N_IN * N_H1 + N_H1 + N_H1 * N_H2 + N_H2 + N_H2 * N_OUT + N_OUT;
}
```

> [!NOTE]
> Le `Reseau` fait ≈ 2 Ko (tableaux statiques **dans** la struct). On l'alloue quand même avec `malloc` : on la passe partout par pointeur (`Reseau *r`, accès `r->W1[i][j]`, Cours 3), et Valgrind peut vérifier qu'elle est bien libérée.

### Étape 3 — Initialiser les 89 paramètres

```c
/**
 * Tire un reel aleatoire NON NUL dans [-borne ; +borne].
 * @param borne  demi-largeur de l'intervalle
 * @return       valeur aleatoire
 */
static double aleatoire_non_nul(double borne)
{
    double v;
    do {
        v = ((double)rand() / RAND_MAX) * 2.0 * borne - borne;
    } while (v == 0.0);
    return v;
}
```
```c
/**
 * Remplit une matrice lignes x cols (stockee a plat) avec des valeurs aleatoires.
 */
static void remplir_aleatoire(double *m, int lignes, int cols, double borne)
{
    int k;
    for (k = 0; k < lignes * cols; k++) {
        m[k] = aleatoire_non_nul(borne);
    }
}
```
```c
/**
 * Initialise les 89 parametres avec de petites valeurs aleatoires non nulles.
 * - Sigmoide : bornes de Xavier  sqrt(6 / (n_entrees + n_sorties))
 * - ReLU     : bornes de He      sqrt(6 / n_entrees)
 * Des poids tous egaux (ex : 0) rendraient tous les neurones identiques :
 * c'est le probleme de symetrie, le reseau n'apprendrait rien.
 * @param r  reseau a initialiser
 */
void reseau_initialiser(Reseau *r)
{
    double l1, l2, l3;

    if (r->activation == ACT_RELU) {
        l1 = sqrt(6.0 / N_IN);
        l2 = sqrt(6.0 / N_H1);
        l3 = sqrt(6.0 / N_H2);
    } else {
        l1 = sqrt(6.0 / (N_IN + N_H1));
        l2 = sqrt(6.0 / (N_H1 + N_H2));
        l3 = sqrt(6.0 / (N_H2 + N_OUT));
    }
    remplir_aleatoire(&r->W1[0][0], N_IN, N_H1, l1);
    remplir_aleatoire(&r->W2[0][0], N_H1, N_H2, l2);
    remplir_aleatoire(&r->W3[0][0], N_H2, N_OUT, l3);
    remplir_aleatoire(r->b1, 1, N_H1, 0.1);
    remplir_aleatoire(r->b2, 1, N_H2, 0.1);
    remplir_aleatoire(r->b3, 1, N_OUT, 0.1);
}
```

> [!TIP]
> **Astuce `&r->W1[0][0]`** (Cours 2, « tableaux et pointeurs ») : un tableau 2D est stocké **ligne après ligne, de façon contiguë**. `&W1[0][0]` est donc l'adresse de la 1re case, et `m[i * cols + j]` désigne `W1[i][j]`. Une seule fonction `remplir_aleatoire` suffit pour les 6 tableaux.

> [!CAUTION]
> **`(double)rand() / RAND_MAX`** : sans le `(double)`, c'est une **division entière** qui vaut presque toujours 0, et tous les poids seraient égaux. C'est un piège cité dans le dossier d'analyse.

**Pourquoi jamais 0 ?** Si tous les poids sont égaux, tous les neurones d'une couche calculent la même chose et reçoivent la même correction : ils restent identiques pour toujours. C'est le **problème de symétrie** : 8 neurones qui valent 1 seul.

**Pourquoi ces bornes ?** (Xavier pour la sigmoïde, He pour ReLU) Des poids trop grands saturent la sigmoïde (dérivée ≈ 0, l'apprentissage s'arrête). Des poids trop petits donnent un signal qui s'éteint au fil des couches.

**Tests :**
- [ ] `reseau_nb_parametres()` renvoie **89**
- [ ] Aucun poids n'est égal à 0, tous sont dans les bornes
- [ ] Avec `srand(42)`, deux exécutions donnent **les mêmes** poids

```bash
git commit -am "feat(reseau): creation, liberation et initialisation des 89 parametres #6"
```

### Étape 4 — Affichage

```c
/**
 * Ecrit une matrice (stockee a plat) dans un flux, avec son nom et sa taille.
 */
static void ecrire_matrice(FILE *f, const char *nom, const double *m, int lignes, int cols)
{
    int i, j;
    fprintf(f, "%s %d %d\n", nom, lignes, cols);
    for (i = 0; i < lignes; i++) {
        for (j = 0; j < cols; j++) {
            fprintf(f, "%10.6f ", m[i * cols + j]);
        }
        fprintf(f, "\n");
    }
}
```
```c
/**
 * Ecrit les 6 blocs de parametres (W1, B1, W2, B2, W3, B3) dans un flux.
 */
static void ecrire_parametres(FILE *f, const Reseau *r)
{
    ecrire_matrice(f, "W1", &r->W1[0][0], N_IN, N_H1);
    ecrire_matrice(f, "B1", r->b1, 1, N_H1);
    ecrire_matrice(f, "W2", &r->W2[0][0], N_H1, N_H2);
    ecrire_matrice(f, "B2", r->b2, 1, N_H2);
    ecrire_matrice(f, "W3", &r->W3[0][0], N_H2, N_OUT);
    ecrire_matrice(f, "B3", r->b3, 1, N_OUT);
}
```
```c
/**
 * Affiche toutes les matrices de poids et les biais a l'ecran.
 * @param r  reseau a afficher
 */
void reseau_afficher(const Reseau *r)
{
    printf("Reseau %d-%d-%d-%d | activation : %s | %d parametres\n",
           N_IN, N_H1, N_H2, N_OUT,
           r->activation == ACT_RELU ? "ReLU" : "Sigmoide", reseau_nb_parametres());
    ecrire_parametres(stdout, r);
}
```
Astuce : `ecrire_matrice` prend un `FILE *`. Avec `stdout`, elle affiche à l'écran ; avec un fichier, elle sauvegarde. **Une seule fonction pour les deux usages.**

→ **PR `seyf-reseau → main`**, relue par Roberto. **Fin S1 ✅**

---

## 🕸️ SEMAINE 2 — Le réseau vu comme un graphe (BFS / DFS)

Numérotation des 18 sommets :

| Couche | Sommets | Macro |
|---|---|---|
| Entrée | 0 à 4 (E0…E4) | `DEBUT_IN = 0` |
| Cachée 1 | 5 à 12 (H1_0…H1_7) | `DEBUT_H1 = 5` |
| Cachée 2 | 13 à 16 (H2_0…H2_3) | `DEBUT_H2 = 13` |
| Sortie | 17 (S0) | `DEBUT_OUT = 17` |

### Étape 5 — La matrice d'adjacence globale

```c
/**
 * Construit la matrice d'adjacence GLOBALE 18 x 18 du graphe :
 * adj[u][v] = poids de l'arc u -> v, 0 s'il n'y a pas d'arc.
 * @param r    reseau source
 * @param adj  matrice remplie
 */
void graphe_construire_adjacence(const Reseau *r, double adj[N_NEURONES][N_NEURONES])
{
    int i, j;

    for (i = 0; i < N_NEURONES; i++) {
        for (j = 0; j < N_NEURONES; j++) {
            adj[i][j] = 0.0;
        }
    }
    for (i = 0; i < N_IN; i++)
        for (j = 0; j < N_H1; j++)
            adj[DEBUT_IN + i][DEBUT_H1 + j] = r->W1[i][j];
    for (i = 0; i < N_H1; i++)
        for (j = 0; j < N_H2; j++)
            adj[DEBUT_H1 + i][DEBUT_H2 + j] = r->W2[i][j];
    for (i = 0; i < N_H2; i++)
        for (j = 0; j < N_OUT; j++)
            adj[DEBUT_H2 + i][DEBUT_OUT + j] = r->W3[i][j];
}
```
```c
/**
 * Affiche les chiffres cles du graphe (sommets, arcs, densite) qui
 * justifient le choix "une matrice dense par couche".
 * @param r  reseau
 */
void graphe_afficher_infos(const Reseau *r)
{
    double adj[N_NEURONES][N_NEURONES];
    int u, v, arcs = 0;
    int cases_globales = N_NEURONES * N_NEURONES;
    int cases_couches = N_IN * N_H1 + N_H1 * N_H2 + N_H2 * N_OUT;

    graphe_construire_adjacence(r, adj);
    for (u = 0; u < N_NEURONES; u++)
        for (v = 0; v < N_NEURONES; v++)
            if (adj[u][v] != 0.0) arcs++;

    printf("Graphe : %d sommets, %d arcs ponderes\n", N_NEURONES, arcs);
    printf("Matrice globale %dx%d : %d cases, remplie a %.1f %%\n",
           N_NEURONES, N_NEURONES, cases_globales, 100.0 * arcs / cases_globales);
    printf("Matrices par couche W1+W2+W3 : %d cases, remplies a %.1f %%\n",
           cases_couches, 100.0 * arcs / cases_couches);
}
```

### Étape 6 — BFS (file FIFO, Cours 5)

On place **les 5 entrées dans la file au départ** (BFS multi-source) : l'ordre de visite est alors exactement celui de la propagation avant.

```c
/**
 * Donne un nom lisible a un sommet du graphe (E0..E4, H1_0.., H2_0.., S0).
 */
static void nom_neurone(int id, char *buf, size_t taille)
{
    if (id < DEBUT_H1)       snprintf(buf, taille, "E%d", id);
    else if (id < DEBUT_H2)  snprintf(buf, taille, "H1_%d", id - DEBUT_H1);
    else if (id < DEBUT_OUT) snprintf(buf, taille, "H2_%d", id - DEBUT_H2);
    else                     snprintf(buf, taille, "S%d", id - DEBUT_OUT);
}
```
```c
/**
 * Parcours en LARGEUR (file FIFO) en partant de TOUTES les entrees a la fois.
 * L'ordre obtenu est exactement l'ordre de la propagation avant :
 * couche d'entree, puis cachee 1, puis cachee 2, puis sortie.
 * @param r  reseau
 */
void graphe_parcours_bfs(const Reseau *r)
{
    double adj[N_NEURONES][N_NEURONES];
    int file[N_NEURONES], niveau[N_NEURONES], vu[N_NEURONES] = {0};
    int tete = 0, queue = 0, u, v;
    char nom[16];

    graphe_construire_adjacence(r, adj);
    for (u = 0; u < N_IN; u++) {            /* toutes les entrees au niveau 0 */
        file[queue++] = u;
        vu[u] = 1;
        niveau[u] = 0;
    }
    printf("BFS (largeur) :");
    while (tete < queue) {
        u = file[tete++];
        nom_neurone(u, nom, sizeof nom);
        printf(" %s(n%d)", nom, niveau[u]);
        for (v = 0; v < N_NEURONES; v++) {
            if (adj[u][v] != 0.0 && !vu[v]) {
                vu[v] = 1;
                niveau[v] = niveau[u] + 1;
                file[queue++] = v;
            }
        }
    }
    printf("\n");
}
```

### Étape 7 — DFS (récursion = pile, Cours 5)

```c
/**
 * Fonction recursive du DFS.
 */
static void dfs_recursif(double adj[N_NEURONES][N_NEURONES], int u, int vu[])
{
    int v;
    char nom[16];

    vu[u] = 1;
    nom_neurone(u, nom, sizeof nom);
    printf(" %s", nom);
    for (v = 0; v < N_NEURONES; v++) {
        if (adj[u][v] != 0.0 && !vu[v]) {
            dfs_recursif(adj, v, vu);
        }
    }
}
```
```c
/**
 * Parcours en PROFONDEUR (recursion = pile) depuis un sommet.
 * Montre que le DFS atteint la sortie avant d'avoir visite tous les
 * neurones caches : il ne respecte pas l'ordre des couches.
 * @param r       reseau
 * @param depart  numero du sommet de depart (0..17)
 */
void graphe_parcours_dfs(const Reseau *r, int depart)
{
    double adj[N_NEURONES][N_NEURONES];
    int vu[N_NEURONES] = {0};

    graphe_construire_adjacence(r, adj);
    printf("DFS (profondeur) depuis %d :", depart);
    dfs_recursif(adj, depart, vu);
    printf("\n");
}
```

**Sorties réelles (à mettre dans le rapport, partie 5) :**
```
BFS (largeur) : E0(n0) E1(n0) E2(n0) E3(n0) E4(n0) H1_0(n1) H1_1(n1) H1_2(n1) H1_3(n1)
                H1_4(n1) H1_5(n1) H1_6(n1) H1_7(n1) H2_0(n2) H2_1(n2) H2_2(n2) H2_3(n2) S0(n3)
DFS (profondeur) depuis 0 : E0 H1_0 H2_0 S0 H2_1 H2_2 H2_3 H1_1 H1_2 H1_3 H1_4 H1_5 H1_6 H1_7
```

```mermaid
flowchart LR
    subgraph BFS["✅ BFS = ordre de la propagation avant"]
        direction LR
        b1["Niveau 0<br/>E0..E4"] --> b2["Niveau 1<br/>H1_0..H1_7"] --> b3["Niveau 2<br/>H2_0..H2_3"] --> b4["Niveau 3<br/>S0"]
    end
    subgraph DFS["❌ DFS : arrive à la sortie trop tôt"]
        direction LR
        d1["E0"] --> d2["H1_0"] --> d3["H2_0"] --> d4["S0 ⚠️<br/>calculée alors que<br/>H1_1..H1_7 et<br/>H2_1..H2_3 inconnus"]
    end
```

**L'argument clé pour le rapport :** pour calculer `H2_0`, il faut la sortie des **8** neurones de la cachée 1. Le DFS descend `E0 → H1_0 → H2_0 → S0` avant d'avoir visité `H1_1…H1_7` : il « calcule » la sortie avec des valeurs manquantes. Le BFS, lui, termine une couche avant de passer à la suivante. **La propagation avant est un BFS niveau par niveau.** La rétropropagation est le même BFS, **à l'envers** (de la sortie vers l'entrée).

```bash
git commit -am "feat(reseau): matrice d'adjacence globale, parcours BFS et DFS #12"
```

### Étape 8 — Sauvegarder le modèle (`poids_finaux.txt`)

Le sujet exige : W1, b1, W2, b2, W3, b3 **+ min/max de normalisation + hyperparamètres**, en texte lisible, une matrice par bloc.

```c
/**
 * Sauvegarde poids, biais, bornes de normalisation et hyperparametres.
 * @param r           reseau entraine
 * @param nz          bornes Min-Max (indispensables pour predire plus tard)
 * @param nb_epoques  nombre d'epoques effectuees
 * @param eta         taux d'apprentissage utilise
 * @param chemin      fichier de sortie (ex : resultats/poids_finaux.txt)
 * @return            0 si succes, -1 si le fichier ne peut pas etre ouvert
 */
int reseau_sauvegarder(const Reseau *r, const Normalisation *nz,
                       int nb_epoques, double eta, const char *chemin)
{
    int k;
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        perror(chemin);
        return -1;
    }
    fprintf(f, "# EcoSmart - poids finaux du reseau de neurones\n");
    fprintf(f, "ARCHITECTURE %d %d %d %d\n", N_IN, N_H1, N_H2, N_OUT);
    fprintf(f, "ACTIVATION %d\n", (int)r->activation);
    fprintf(f, "EPOQUES %d\n", nb_epoques);
    fprintf(f, "ETA %f\n", eta);
    fprintf(f, "PARAMETRES %d\n", reseau_nb_parametres());
    ecrire_parametres(f, r);
    fprintf(f, "NORMALISATION\n");
    for (k = 0; k < NB_ENTREES; k++) {
        fprintf(f, "%s %f %f\n", NOMS_VARIABLES[k], nz->min_x[k], nz->max_x[k]);
    }
    fprintf(f, "%s %f %f\n", NOMS_VARIABLES[NB_ENTREES], nz->min_y, nz->max_y);
    fclose(f);
    return 0;
}
```

Extrait du fichier produit :
```
# EcoSmart - poids finaux du reseau de neurones
ARCHITECTURE 5 8 4 1
ACTIVATION 0
EPOQUES 3000
ETA 0.500000
PARAMETRES 89
W1 5 8
  0.069636  -0.404127   0.209166  -0.170894   0.647407   0.740244   0.383966  -0.411909
  ...
B1 1 8
...
NORMALISATION
TempInt 18.000000 26.000000
...
Conso 83.000000 603.000000
```
(Les valeurs exactes dépendent de l'exécution. Les min/max affichés sont ceux du train.)

→ **PR**, relue par Roberto. **Fin S2 ✅**

---

## 🏁 SEMAINE 3 — Rechargement (bonus) + annexes

### Étape 9 — Recharger un modèle

```c
/**
 * Lit un bloc "NOM lignes cols" suivi de lignes*cols nombres.
 * @return 0 si le bloc a le bon nom et la bonne taille, -1 sinon
 */
static int lire_matrice(FILE *f, const char *nom_attendu, double *m, int lignes, int cols)
{
    char nom[16];
    int l, c, k;

    if (fscanf(f, " %15s %d %d", nom, &l, &c) != 3) return -1;
    if (strcmp(nom, nom_attendu) != 0 || l != lignes || c != cols) {
        fprintf(stderr, "[RESEAU] bloc %s inattendu (attendu %s %dx%d)\n",
                nom, nom_attendu, lignes, cols);
        return -1;
    }
    for (k = 0; k < lignes * cols; k++) {
        if (fscanf(f, "%lf", &m[k]) != 1) return -1;
    }
    return 0;
}
```
```c
/**
 * Recharge un modele sauvegarde par reseau_sauvegarder.
 * @param r       reseau deja alloue (ecrase)
 * @param nz      bornes de normalisation (ecrasees)
 * @param chemin  fichier a lire
 * @return        0 si succes, -1 si fichier absent ou mal forme
 */
int reseau_charger(Reseau *r, Normalisation *nz, const char *chemin)
{
    char ligne[TAILLE_LIGNE], nom[32];
    int a, b, c, d, act, epoques, params, k, ok = 0;
    double eta;
    FILE *f = fopen(chemin, "r");

    if (f == NULL) {
        perror(chemin);
        return -1;
    }
    if (fgets(ligne, sizeof ligne, f) == NULL                       /* commentaire */
        || fscanf(f, " ARCHITECTURE %d %d %d %d", &a, &b, &c, &d) != 4
        || a != N_IN || b != N_H1 || c != N_H2 || d != N_OUT
        || fscanf(f, " ACTIVATION %d", &act) != 1
        || fscanf(f, " EPOQUES %d", &epoques) != 1
        || fscanf(f, " ETA %lf", &eta) != 1
        || fscanf(f, " PARAMETRES %d", &params) != 1) {
        fprintf(stderr, "[RESEAU] en-tete invalide dans %s\n", chemin);
        fclose(f);
        return -1;
    }
    r->activation = (act == ACT_RELU) ? ACT_RELU : ACT_SIGMOIDE;

    ok |= lire_matrice(f, "W1", &r->W1[0][0], N_IN, N_H1);
    ok |= lire_matrice(f, "B1", r->b1, 1, N_H1);
    ok |= lire_matrice(f, "W2", &r->W2[0][0], N_H1, N_H2);
    ok |= lire_matrice(f, "B2", r->b2, 1, N_H2);
    ok |= lire_matrice(f, "W3", &r->W3[0][0], N_H2, N_OUT);
    ok |= lire_matrice(f, "B3", r->b3, 1, N_OUT);
    if (ok == 0 && fscanf(f, " %31s", nom) != 1) ok = -1;           /* NORMALISATION */
    for (k = 0; k < NB_ENTREES && ok == 0; k++) {
        if (fscanf(f, " %31s %lf %lf", nom, &nz->min_x[k], &nz->max_x[k]) != 3) ok = -1;
    }
    if (ok == 0 && fscanf(f, " %31s %lf %lf", nom, &nz->min_y, &nz->max_y) != 3) ok = -1;
    fclose(f);

    if (ok != 0) {
        fprintf(stderr, "[RESEAU] fichier %s incomplet\n", chemin);
        return -1;
    }
    printf("[RESEAU] modele charge (%d epoques, eta = %.3f)\n", epoques, eta);
    return 0;
}
```

`fscanf(f, " ARCHITECTURE %d ...")` : l'espace au début du format **saute les retours à la ligne et les espaces**. Le mot `ARCHITECTURE` doit être présent tel quel, sinon `fscanf` renvoie moins de 4 et on détecte un fichier corrompu.

**Test aller-retour (indispensable) :**
```c
/* tests/test_reseau.c : sauvegarde puis recharge, compare tous les poids */
Reseau *a = reseau_creer(ACT_SIGMOIDE), *b = reseau_creer(ACT_SIGMOIDE);
Normalisation nz = {{18,-5,20,0,0},{26,40,86,914,1},83,603}, nz2;
reseau_sauvegarder(a, &nz, 3000, 0.5, "resultats/test.txt");
reseau_charger(b, &nz2, "resultats/test.txt");
/* verifier : fabs(a->W1[i][j] - b->W1[i][j]) < 1e-5 pour tout i,j (idem W2, W3, b*) */
reseau_liberer(a); reseau_liberer(b);
```
Test réel : le modèle rechargé (option 8 du menu) prédit **352,6 kWh** pour le scénario de référence, comme le modèle d'origine.

### Étape 10 — Annexes du rapport (à toi)
- [ ] **Schéma complet du réseau avec les indices** (draw.io / diagrams.net) : 18 cercles, arcs étiquetés `W1[i][j]`, numéros de sommets 0 à 17.
- [ ] **Tableaux des poids finaux** W1 (5×8), b1, W2 (8×4), b2, W3 (4×1), b3, copiés depuis `poids_finaux.txt` **produit par la CI** (chiffres officiels, voir fichier 00 §8).

---

## 📝 Le rapport : tes parties

### Partie 4 — Structures de données (≈ 1 page, 3 pts avec la partie 5)
1. Le réseau comme **graphe orienté pondéré acyclique** : 18 sommets, 76 arcs (tableau de correspondance graphe ↔ réseau ci-dessus).
2. **Matrices d'adjacence** `W1[5][8]`, `W2[8][4]`, `W3[4][1]` : `W[i][j]` = poids de l'arc i → j. Montrer le code de la `struct Reseau`.
3. **Comparaison matrice / liste d'adjacence** : tableau ci-dessus avec **tes chiffres mesurés** (324 cases à 23,5 % contre 76 cases à 100 %). Accès O(1) contre O(degré), localité mémoire (cases contiguës, parcours rapide), simplicité du produit matrice × vecteur.
4. **Quand la liste serait meilleure** : réseau **épars** (élagage, *pruning*, de 90 % des poids) ou **dynamique** (ajout/suppression de neurones à l'exécution). C'est le cas « à discuter » du sujet.
5. Les autres structures C : `Echantillon`, `Dataset` (tableau dynamique `realloc`), `Normalisation`, `Contexte`, `enum Activation`.

### Partie 5 — BFS / DFS et choix BPF (≈ 1 page)
1. Principe BFS (file FIFO, niveau par niveau, O(n + m)) et DFS (pile/récursion, une branche jusqu'au bout, O(n + m)), comme dans le Cours 5.
2. **Ce que chacun permettrait sur ce graphe :** BFS → calculer les **niveaux** (couches) et l'ordre d'évaluation ; DFS → détecter des **cycles** (preuve que le réseau est bien acyclique, donc *feedforward*), trouver tous les chemins entrée → sortie (5 × 8 × 4 × 1 = **160 chemins**).
3. **Tes sorties réelles** BFS / DFS et le schéma « BFS vs DFS » ci-dessus.
4. **Justification BPF** (*Back Propagation Feedforward*) : la propagation avant = BFS couche par couche (dépendances respectées) ; la rétropropagation = BFS inversé (de la sortie vers l'entrée) ; avec les matrices, chaque « niveau » devient un **produit matrice × vecteur**.

### Partie 6 — Modèle Deep Learning retenu (≈ 0,5-1 page, 1 pt)
- **MLP** entraîné par rétropropagation : adapté aux **données tabulaires** indépendantes (5 nombres → 1 nombre), problème de **régression**.
- **CNN** : convolutions sur des pixels voisins → utile pour des **images**, pas pour 5 capteurs sans structure spatiale.
- **RNN / LSTM** : mémoire du passé → utile pour des **séries temporelles** ordonnées. Nos 520 lignes sont tirées au hasard dans l'année, sans ordre. **Amélioration future** avec un historique horaire continu (prédire h+1 à partir des 24 dernières heures).

### Pour la partie 3 (Enzo l'écrit, toi tu fais le schéma)
Le schéma « Figure X – Architecture 5-8-4-1 » avec les noms des capteurs, le nombre de neurones, les matrices et les biais.

---

## 🎤 Ton oral (≈ 1 min 40)

**Slide 3 (1:30–2:20)** : « Notre réseau est un graphe orienté pondéré : 18 neurones et 76 connexions. Chaque connexion a un poids, appris pendant l'entraînement. On le stocke avec trois matrices d'adjacence, W1 de 5 par 8, W2 de 8 par 4 et W3 de 4 par 1, plus les biais : 89 paramètres. Au départ, ils sont tirés au hasard, jamais à zéro : sinon tous les neurones resteraient identiques. »

**Slide 4 (2:20–3:10)** : « Pourquoi des matrices et pas des listes d'adjacence ? Le réseau est complet entre deux couches : nos matrices sont remplies à 100 %, avec un accès direct en O(1). Une liste n'aurait d'intérêt que pour un réseau creux ou qui change de forme. Côté parcours : un DFS atteint la sortie avant d'avoir calculé toute la couche cachée, ce qui est impossible. La propagation avant est un parcours en largeur : couche par couche. Enfin, nous avons choisi un perceptron multicouche : un CNN sert aux images, un LSTM aux séries temporelles, que nous n'avons pas ici. »

---

## 🤝 Comprendre le travail des autres

**👑 Roberto (csv.c + main.c)** : il lit le CSV ligne par ligne (`fgets` + `sscanf` qui doit renvoyer 6), rejette les lignes invalides, stocke tout dans un **tableau dynamique** qui double avec `realloc` quand il est plein. Ensuite : mélange **Fisher-Yates** (`srand(42)` → reproductible), **416 lignes** d'apprentissage et **104** de test, puis **normalisation Min-Max** `(x − min)/(max − min)` avec les min/max du **train seulement** (sinon fuite d'information). `main.c` regroupe tout l'état dans une struct `Contexte` (aucune variable globale), propose un menu et un mode `--auto`.

**🤖 Enzo (apprentissage.c)** : propagation avant `z = b + Σ W·a`, `a = σ(z)`, en utilisant **tes** matrices. Erreur MSE. Rétropropagation : δ de sortie = (prédit − réel) × σ'(z), puis δ des couches cachées = (Σ W × δ suivant) × σ'(z). **Tous les δ sont calculés avant de toucher aux poids**, puis `W -= η × a × δ`. Il fait 3000 époques avec η = 0,5. Résultat : RMSE 11,7 kWh (objectif < 15), R² 0,984. Il a aussi mis en place la CI GitHub Actions (compilation sans warning, test RMSE, valgrind à chaque push).

---

## ❓ Questions probables du jury

| Question | Réponse |
|---|---|
| Pourquoi 89 paramètres ? | 5×8 + 8 + 8×4 + 4 + 4×1 + 1 = 40 + 8 + 32 + 4 + 4 + 1. |
| Que contient `W2[3][1]` ? | Le poids de l'arc entre le neurone 3 de la cachée 1 et le neurone 1 de la cachée 2 (sommets 8 → 14 dans le graphe global). |
| Matrice ou liste d'adjacence ? | Matrice : réseau dense (100 % rempli), dimensions fixes, accès O(1), cases contiguës. La liste n'a d'intérêt que pour un réseau épars ou dynamique. |
| Pourquoi ne pas initialiser à 0 ? | Symétrie : tous les neurones d'une couche calculeraient et apprendraient la même chose. |
| Pourquoi `(double)rand() / RAND_MAX` ? | Sans conversion, c'est une division entière qui vaut 0 (sauf si rand() == RAND_MAX). |
| Que montre ton BFS ? | Qu'en partant des entrées, on visite les neurones exactement couche par couche : c'est l'ordre de la propagation avant. |
| Pourquoi pas DFS ? | Le DFS atteint la sortie via un seul chemin, avant d'avoir calculé tous les neurones dont elle dépend. |
| Le graphe a-t-il des cycles ? | Non : les arcs vont toujours d'une couche k vers k + 1. C'est un DAG, donc *feedforward*. Un DFS pourrait le prouver (aucun arc arrière). |
| Pourquoi sauvegarder les min/max avec les poids ? | Pour prédire une nouvelle valeur, il faut la normaliser avec **les mêmes** bornes qu'à l'entraînement, puis dénormaliser la sortie. |
| Comment détectes-tu un fichier de poids corrompu ? | Chaque `fscanf` est vérifié (nombre de valeurs lues), ainsi que le nom et la taille de chaque bloc ; en cas d'erreur, on renvoie -1. |
| Différence CNN / RNN / MLP ? | CNN : images (voisinage spatial). RNN/LSTM : séquences temporelles (mémoire). MLP : données tabulaires indépendantes, notre cas. |
| Pourquoi `&r->W1[0][0]` ? | Un tableau 2D est contigu en mémoire : on peut le parcourir comme un tableau 1D de lignes × colonnes cases. |

## ⚠️ Pièges
- Inverser les indices : la convention est **`W[i][j]` = de i (couche précédente) vers j (couche suivante)**. Enzo utilise la même dans le forward et la backprop.
- Oublier de vérifier le retour de `malloc` et `fopen` (exigé).
- Initialiser les biais à 0 **et** les poids avec la même valeur → symétrie.
- Modifier `reseau.h` sans prévenir (Roberto et Enzo l'utilisent).
- Oublier les min/max dans `poids_finaux.txt` (exigé par le sujet).
