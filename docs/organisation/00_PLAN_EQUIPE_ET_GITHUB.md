# 🏢 EcoSmart Building — Plan d'équipe & organisation GitHub

> [!IMPORTANT]
> **Projet :** réseau de neurones en C99 (MLP **5 → 8 → 4 → 1**) qui prédit la consommation d'un bâtiment (kWh) à partir de 5 capteurs.
> **Équipe :** 👑 **Roberto HERNANDEZ** (chef de projet) · 🕸️ **Seyf DJILALI AYAD** (réseau) · 🤖 **Enzo ______** (apprentissage automatique)
> **Note :** /40, coeff. 50 % → **Code 16 · Rapport 14 · Oral 10**
> **Objectif :** 40/40, c'est-à-dire RMSE < 15 kWh, 0 warning, 0 fuite mémoire, rapport ≥ 10 pages et un oral de 5 min chrono.

---

## 0. Comment utiliser ces fichiers

| Fichier | Pour qui | Contenu |
|---|---|---|
| `00_PLAN_EQUIPE_ET_GITHUB.md` | **Tout le monde, à lire en premier** | Rôles, contrat d'interface (.h), GitHub, planning, oral, checklist |
| `01_ROBERTO_Chef_de_projet_et_Donnees.md` | Roberto | Setup GitHub, module `csv.c`, `main.c`, Makefile, README, assemblage du rapport, archive |
| `02_SEYF_Reseau_et_Graphe.md` | Seyf | Module `reseau.c` : structures, matrices d'adjacence, BFS/DFS, sauvegarde/chargement |
| `03_ENZO_Apprentissage_automatique.md` | Enzo | Module `apprentissage.c` : forward, backprop, entraînement, métriques + CI GitHub Actions |

> [!TIP]
> Mettez ces 4 fichiers dans le dépôt, dans `docs/organisation/`. GitHub et Obsidian affichent les schémas automatiquement.
> Chaque fichier perso contient aussi un résumé du travail des deux autres : **le jury vous interrogera sur la partie d'un coéquipier**.

> [!WARNING]
> **Tout le code des guides a été compilé et testé** (0 warning, 0 fuite mémoire, RMSE = 11,7 kWh).
> **Ne copiez-collez pas bêtement.** Tapez-le, comprenez chaque ligne, mettez vos propres commentaires. Deux raisons :
> 1. À l'oral, le jury pose des questions **individuelles** (4 pts) : « pourquoi cette ligne ? »
> 2. Code identique à celui d'un autre groupe = **0/40 pour les deux groupes**. Votre code doit avoir votre style.

---

## 1. Le projet en 30 secondes

```mermaid
flowchart LR
    CSV[("📄 energie_batiment.csv<br/>520 lignes x 6 colonnes")]
    subgraph R["👑 ROBERTO — csv.c"]
        A1["Lecture + validation<br/>(malloc / realloc)"] --> A2["Mélange Fisher-Yates<br/>srand(42)"] --> A3["Séparation<br/>416 train / 104 test"] --> A4["Normalisation<br/>Min-Max [0,1]"]
    end
    subgraph S["🕸️ SEYF — reseau.c"]
        B1["Réseau 5→8→4→1<br/>= graphe orienté pondéré"] --> B2["Matrices W1 W2 W3<br/>+ biais = 89 paramètres"]
    end
    subgraph E["🤖 ENZO — apprentissage.c"]
        C1["Propagation avant"] --> C2["Erreur MSE"] --> C3["Rétropropagation<br/>mise à jour des poids"] --> C1
    end
    OUT[("📊 resultats/<br/>erreurs_epoques.csv<br/>poids_finaux.txt<br/>predictions_test.csv")]
    CSV --> A1
    A4 --> C1
    B2 --> C1
    C3 -->|3000 époques| OUT
    MAIN["👑 main.c — menu + mode --auto<br/>(intégration : Roberto)"] -.-> R & S & E
    classDef rob fill:#dbeafe,stroke:#2563eb,color:#000
    classDef sey fill:#dcfce7,stroke:#16a34a,color:#000
    classDef enz fill:#fef3c7,stroke:#d97706,color:#000
    class A1,A2,A3,A4,MAIN rob
    class B1,B2 sey
    class C1,C2,C3 enz
```

**En une phrase :** Roberto prépare les données, Seyf construit le « cerveau » vide (le graphe de poids), Enzo lui apprend à prédire, et `main.c` (Roberto) relie les trois.

---

## 2. Qui fait quoi

Le sujet impose **3 rôles** et exige que **chacun programme**. Votre répartition correspond exactement :

| | 👑 **Roberto** | 🕸️ **Seyf** | 🤖 **Enzo** |
|---|---|---|---|
| **Rôle officiel** | Chef de projet + **Membre 1 : Données** | **Membre 2 : Réseau & connexions** | **Membre 3 : Apprentissage** (forward + backprop) |
| **Pourquoi lui** | Coordination + module le plus court → temps pour piloter | « Partie réseau » = le réseau en tant que graphe | « Automatisation » = **apprentissage automatique** (machine learning) + automatisation des tests (CI) |
| **Fichiers code** | `include/csv.h`, `src/csv.c`, `src/main.c`, `Makefile`, `README.md`, `CONTRIBUTIONS.md` | `include/reseau.h`, `src/reseau.c` | `include/apprentissage.h`, `src/apprentissage.c`, `.github/workflows/build.yml` |
| **Rapport (parties)** | 1 Contexte · 2 Données · 7 Organisation · 9 Conclusion · **mise en page finale** | 4 Structures · 5 BFS/DFS · 6 Choix du MLP · **schéma du réseau** · annexe poids | 3 Modélisation maths · 8 Résultats · annexe courbe d'erreur |
| **Oral** | Slides 1-2 + conclusion | Slides 3-4 | Slides 5-6 + **démo live** |
| **En plus** | Dépôt GitHub, planning, issues, revue des PR, archive finale | Schémas (draw.io), tableaux de poids | Pipeline CI, réglage des hyperparamètres, courbes |

### 2.1 Où vont les 40 points et qui en est responsable

| Livrable | Critère | Pts | Responsable | En soutien |
|---|---|:-:|---|---|
| Code | Lecture CSV robuste, 80/20, normalisation sans fuite d'information | 2 | 👑 Roberto | |
| Code | Structures, matrices d'adjacence, initialisation, modules | 3 | 🕸️ Seyf | Roberto (modules) |
| Code | Propagation avant + rétropropagation correctes | 4 | 🤖 Enzo | |
| Code | Entraînement, RMSE/MAE/R², prédiction au clavier, fichiers résultats | 3 | 🤖 Enzo | Roberto (clavier), Seyf (sauvegarde) |
| Code | Qualité : 0 warning, commentaires, mémoire, README, Makefile | 2 | 👑 Roberto | Tous |
| Code | **RMSE < 15 kWh** | 2 | 🤖 Enzo | |
| Rapport | Contexte, problématique, analyse des données | 2 | 👑 Roberto | |
| Rapport | Modélisation mathématique + schémas | 3 | 🤖 Enzo | Seyf (schémas) |
| Rapport | Structures de données, BFS/DFS, justification BPF | 3 | 🕸️ Seyf | |
| Rapport | Choix du modèle Deep Learning | 1 | 🕸️ Seyf | |
| Rapport | Résultats, courbe, sur-apprentissage, corrélation ≠ causalité | 3 | 🤖 Enzo | Roberto (paradoxe) |
| Rapport | Forme : structure, figures légendées, sources, ≥ 10 pages | 2 | 👑 Roberto | |
| Oral | Clarté, 5 min | 2 | Tous | Roberto chronomètre les répétitions |
| Oral | Démo fonctionnelle | 2 | 🤖 Enzo | Roberto (vidéo plan B) |
| Oral | Supports | 1 | 👑 Roberto | |
| Oral | **Réponses aux questions (individuel)** | 4 | Chacun | Lire la section « travail des autres » |
| Oral | Parole équilibrée | 1 | Tous | |

---

## 3. 📜 Le contrat d'interface : les 3 fichiers `.h`

C'est **la clé du travail en parallèle**. On fixe les `.h` au **jour 1**. Chacun code ensuite son `.c` sans attendre les autres, parce que tout le monde sait déjà quelles fonctions existent et ce qu'elles font.

> [!CAUTION]
> **Règle d'or :** on ne modifie pas un `.h` sans prévenir les deux autres sur le groupe, et sans une PR relue.
> Chaque `.h` est écrit et commité **par son propriétaire** (preuve de contribution).

### 3.1 Qui appelle quoi

```mermaid
flowchart TD
    subgraph M["👑 main.c"]
        main["main()<br/>menu / --auto"]
    end
    subgraph C["👑 csv.c"]
        c1[csv_charger] 
        c2[dataset_melanger]
        c3[dataset_separer]
        c4[normalisation_calculer]
        c5[normalisation_appliquer]
        c6[normaliser_entree]
        c7[denormaliser_y]
        c8[dataset_liberer]
    end
    subgraph R["🕸️ reseau.c"]
        r1[reseau_creer]
        r2[reseau_sauvegarder]
        r3[reseau_charger]
        r4[graphe_parcours_bfs / dfs]
        r5[reseau_liberer]
    end
    subgraph A["🤖 apprentissage.c"]
        a1[entrainer]
        a2[evaluer]
        a3[predire_kwh]
        a4[propagation_avant]
        a5[retropropagation]
        a6[calculer_mse]
    end
    main --> c1 & c2 & c3 & c4 & c5 & c8
    main --> r1 & r2 & r3 & r4 & r5
    main --> a1 & a2 & a3
    a1 --> c2
    a1 --> a4 & a5 & a6
    a2 --> a4 & c7
    a3 --> c6 & a4 & c7
    classDef rob fill:#dbeafe,stroke:#2563eb,color:#000
    classDef sey fill:#dcfce7,stroke:#16a34a,color:#000
    classDef enz fill:#fef3c7,stroke:#d97706,color:#000
    class main,c1,c2,c3,c4,c5,c6,c7,c8 rob
    class r1,r2,r3,r4,r5 sey
    class a1,a2,a3,a4,a5,a6 enz
```

### 3.2 `include/csv.h` (👑 Roberto)

```c
/**
 * @file    csv.h
 * @author  Roberto HERNANDEZ (Membre 1 - Donnees)
 * @brief   Contrat du module Donnees : lecture du CSV, melange,
 *          separation apprentissage/test et normalisation Min-Max.
 */
#ifndef CSV_H
#define CSV_H

#define NB_ENTREES        5     /* TempInt, TempExt, Humid, Luminosite, Presence */
#define TAILLE_LIGNE      256   /* taille max d'une ligne du CSV                */
#define CAPACITE_INITIALE 64    /* taille de depart du tableau dynamique        */
#define RATIO_TRAIN       0.8   /* 80 % apprentissage / 20 % test               */
#define GRAINE            42    /* graine fixe => resultats reproductibles      */

/* Une ligne du CSV : 5 entrees (capteurs) + 1 sortie (Conso en kWh) */
typedef struct {
    double x[NB_ENTREES];
    double y;
} Echantillon;

/* Tableau dynamique d'echantillons (grandit avec realloc) */
typedef struct {
    Echantillon *tab;      /* tableau alloue avec malloc/realloc */
    int          n;        /* nombre de cases remplies           */
    int          capacite; /* nombre de cases allouees           */
} Dataset;

/* Bornes Min-Max calculees sur le jeu d'APPRENTISSAGE uniquement */
typedef struct {
    double min_x[NB_ENTREES];
    double max_x[NB_ENTREES];
    double min_y;
    double max_y;
} Normalisation;

int    csv_charger(const char *chemin, Dataset *ds);
void   dataset_liberer(Dataset *ds);
void   dataset_melanger(Echantillon *tab, int n);
int    dataset_separer(const Dataset *ds, double ratio, Dataset *train, Dataset *test);
void   normalisation_calculer(const Dataset *train, Normalisation *nz);
void   normalisation_appliquer(Dataset *ds, const Normalisation *nz);
void   normaliser_entree(const double brut[NB_ENTREES], double norm[NB_ENTREES],
                         const Normalisation *nz);
double denormaliser_y(double y_norm, const Normalisation *nz);

#endif /* CSV_H */
```

### 3.3 `include/reseau.h` (🕸️ Seyf)

```c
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
```

### 3.4 `include/apprentissage.h` (🤖 Enzo)

```c
/**
 * @file    apprentissage.h
 * @author  Enzo ________ (Membre 3 - Apprentissage automatique)
 * @brief   Contrat du module Apprentissage : propagation avant,
 *          retropropagation, boucle d'entrainement, evaluation, prediction.
 */
#ifndef APPRENTISSAGE_H
#define APPRENTISSAGE_H

#include "csv.h"
#include "reseau.h"

/* Hyperparametres retenus (testes : RMSE ~ 11.7 kWh sur le test) */
#define ACTIVATION_DEFAUT   ACT_SIGMOIDE
#define NB_EPOQUES          3000
#define TAUX_APPRENTISSAGE  0.5
#define AFFICHAGE_TOUS_LES  250
#define SEUIL_RMSE_KWH      15.0   /* objectif de la grille de notation */

typedef struct {
    int    nb_epoques;   /* nombre de passages sur le jeu d'apprentissage */
    double eta;          /* taux d'apprentissage                          */
    int    affichage;    /* afficher la MSE toutes les N epoques          */
} Hyperparametres;

typedef struct {
    double rmse;   /* racine de l'erreur quadratique moyenne (kWh) */
    double mae;    /* erreur absolue moyenne (kWh)                 */
    double r2;     /* coefficient de determination (1 = parfait)   */
} Metriques;

double    activation(double z, Activation act);
double    activation_derivee(double z, double a, Activation act);
void      propagation_avant(Reseau *r, const double x[N_IN]);
void      retropropagation(Reseau *r, const double x[N_IN], double y, double eta);
double    calculer_mse(Reseau *r, const Dataset *ds);
void      demo_une_iteration(Reseau *r, const Echantillon *e, double eta);
int       entrainer(Reseau *r, Dataset *train, const Dataset *test,
                    const Hyperparametres *hp, const char *fichier_erreurs);
Metriques evaluer(Reseau *r, const Dataset *test, const Normalisation *nz,
                  const char *fichier_predictions);
double    predire_kwh(Reseau *r, const double brut[N_IN], const Normalisation *nz);

#endif /* APPRENTISSAGE_H */
```

---

## 4. 📁 Arborescence du dépôt (imposée par le sujet + bonus)

```
B2_Groupe<N>_EcoSmart/
├── Makefile                      👑 Roberto
├── README.md                     👑 Roberto   (compilation, exécution, sortie, capture valgrind)
├── CONTRIBUTIONS.md              👑 Roberto   (rempli par les 3)
├── .gitignore                    👑 Roberto
├── .github/
│   ├── workflows/build.yml       🤖 Enzo      (CI : compile + teste + valgrind à chaque push)
│   └── pull_request_template.md  👑 Roberto
├── include/
│   ├── csv.h                     👑 Roberto
│   ├── reseau.h                  🕸️ Seyf
│   └── apprentissage.h           🤖 Enzo
├── src/
│   ├── main.c                    👑 Roberto (+ les 3 pour l'intégration)
│   ├── csv.c                     👑 Roberto
│   ├── reseau.c                  🕸️ Seyf
│   └── apprentissage.c           🤖 Enzo
├── data/
│   └── energie_batiment.csv      (= Donnees_CSV_projet.csv renommé)
├── resultats/
│   ├── .gitkeep                  ⚠️ indispensable : sinon fopen("resultats/...") échoue
│   ├── erreurs_epoques.csv       ┐
│   ├── poids_finaux.txt          ├ générés par ./energie --auto
│   └── predictions_test.csv      ┘
└── docs/
    ├── organisation/             (ces 4 guides)
    ├── rapport.pdf               (export final)
    └── slides.pdf
```

---

## 5. 🐙 Organisation GitHub

### 5.1 Les branches : une par membre (exigé par le sujet)

```mermaid
gitGraph
    commit id: "squelette (Roberto)"
    branch roberto-donnees
    commit id: "feat(csv): lecture"
    commit id: "feat(csv): normalisation"
    checkout main
    branch seyf-reseau
    commit id: "feat(reseau): struct"
    commit id: "feat(reseau): init 89 params"
    checkout main
    branch enzo-apprentissage
    commit id: "feat(app): activations"
    commit id: "ci: build.yml"
    checkout main
    merge roberto-donnees
    merge seyf-reseau
    merge enzo-apprentissage tag: "v0.1-semaine1"
    checkout enzo-apprentissage
    merge main
    commit id: "feat(app): forward"
    commit id: "feat(app): backprop"
    checkout seyf-reseau
    merge main
    commit id: "feat(reseau): BFS DFS"
    checkout main
    merge seyf-reseau
    merge enzo-apprentissage tag: "v0.2-semaine2"
    commit id: "feat(main): --auto" tag: "v1.0-final"
```

| Branche | Propriétaire | Règle |
|---|---|---|
| `main` | Personne (protégée) | Toujours compilable. **On ne pousse jamais directement dessus**, on passe par une Pull Request. |
| `roberto-donnees` | Roberto | `csv.c`, `main.c`, Makefile, README |
| `seyf-reseau` | Seyf | `reseau.c` |
| `enzo-apprentissage` | Enzo | `apprentissage.c`, CI |

### 5.2 La routine de chaque jour de travail (pour les 3)

```bash
# 1. Je me mets à jour avec le travail des autres
git checkout main
git pull
git checkout seyf-reseau          # (ma branche)
git merge main                    # je récupère ce qui a été fusionné

# 2. Je code... puis je compile et je teste
make clean && make
./energie --auto                  # (quand le programme est complet)

# 3. Je commite PETIT et SOUVENT (1 fonction = 1 commit)
git add src/reseau.c include/reseau.h
git commit -m "feat(reseau): initialisation aleatoire des 89 parametres"
git push                          # la 1re fois : git push -u origin seyf-reseau

# 4. Quand une étape est finie → Pull Request sur GitHub (voir 5.4)
```

> [!TIP]
> **Commits nominatifs :** chacun configure son nom AVANT le premier commit, sinon GitHub ne vous les attribue pas.
> ```bash
> git config --global user.name  "Seyf DJILALI AYAD"
> git config --global user.email "email-du-compte-github@exemple.com"
> ```

### 5.3 Convention des messages de commit

Format : `type(module): ce que fait le commit` (en minuscules, sans accents, < 72 caractères)

| Type | Quand | Exemple |
|---|---|---|
| `feat` | Nouvelle fonction | `feat(csv): melange Fisher-Yates avec srand(42)` |
| `fix` | Correction de bug | `fix(app): deltas calcules avant mise a jour des poids` |
| `test` | Test ajouté | `test(reseau): verification sauvegarde puis rechargement` |
| `docs` | README, commentaires, rapport | `docs(readme): ajout capture valgrind` |
| `refactor` | Réorganisation sans changer le comportement | `refactor(main): extraction de preparer_donnees` |
| `ci` | Automatisation GitHub Actions | `ci: compilation -Werror + valgrind` |
| `build` | Makefile | `build: cible valgrind dans le Makefile` |

> [!NOTE]
> **Objectif : au moins 10 commits par personne, répartis sur les 3 semaines.** Un historique « 1 énorme commit la veille » est un signal d'alarme pour le correcteur (la note est modulée selon la contribution prouvée).

### 5.4 Pull Requests et relecture

```mermaid
flowchart LR
    A["Je finis une étape<br/>sur ma branche"] --> B["git push"] --> C["GitHub : New Pull Request<br/>ma-branche → main"]
    C --> D{"CI verte ?<br/>(compile, 0 warning)"}
    D -- non --> A
    D -- oui --> E["1 coéquipier relit<br/>et commente"]
    E --> F{"Approuvé ?"}
    F -- non --> A
    F -- oui --> G["Merge dans main ✅"] --> H["Les 2 autres :<br/>git merge main"]
```

**Qui relit qui (tournant)** : Roberto relit Seyf, Seyf relit Enzo, Enzo relit Roberto. Comme ça, **chacun lit le code d'un autre**, ce qui est la meilleure préparation aux questions croisées du jury.

Modèle de PR (Roberto le crée dans `.github/pull_request_template.md`) :

```markdown
## Ce que fait cette PR
- 

## Fonctions ajoutées / modifiées
- 

## Comment j'ai testé
- [ ] `make clean && make` : 0 warning
- [ ] `./energie --auto` (ou test unitaire) : résultat = ...
- [ ] Pas de fuite (valgrind / -fsanitize=address)

## Questions pour le relecteur
- 
```

### 5.5 Issues, étiquettes et tableau Kanban

**Étiquettes :** `code` · `rapport` · `oral` · `bug` · `semaine-1` · `semaine-2` · `semaine-3`
**Jalons (Milestones) :** `Semaine 1 – Données`, `Semaine 2 – Réseau`, `Semaine 3 – Final`
**Tableau (GitHub Projects) :** colonnes `À faire` → `En cours` → `En relecture` → `Terminé`

Issues à créer au jour 1 (Roberto) :

| # | Issue | Assigné | Jalon |
|---|---|---|---|
| 1 | Squelette dépôt + Makefile + .gitignore + CSV | Roberto | S1 |
| 2 | `csv.h` + lecture CSV robuste (malloc/realloc) | Roberto | S1 |
| 3 | Mélange Fisher-Yates + séparation 80/20 | Roberto | S1 |
| 4 | Normalisation / dénormalisation Min-Max | Roberto | S1 |
| 5 | `reseau.h` + struct Reseau + création/libération | Seyf | S1 |
| 6 | Initialisation aléatoire des 89 paramètres | Seyf | S1 |
| 7 | `apprentissage.h` + fonctions d'activation (enum) | Enzo | S1 |
| 8 | CI GitHub Actions (compilation -Werror) | Enzo | S1 |
| 9 | Rapport parties 1 et 2 | Roberto | S1 |
| 10 | Propagation avant 5→8→4→1 | Enzo | S2 |
| 11 | MSE + rétropropagation + démo 1 itération | Enzo | S2 |
| 12 | Matrice d'adjacence globale + BFS + DFS | Seyf | S2 |
| 13 | Sauvegarde `poids_finaux.txt` | Seyf | S2 |
| 14 | `main.c` : menu interactif | Roberto | S2 |
| 15 | Rapport parties 3 et 4 | Enzo + Seyf | S2 |
| 16 | Rapport parties 5 et 6 | Seyf | S2 |
| 17 | Boucle multi-époques + `erreurs_epoques.csv` | Enzo | S3 |
| 18 | Évaluation RMSE / MAE / R² + `predictions_test.csv` | Enzo | S3 |
| 19 | Rechargement d'un modèle (bonus) | Seyf | S3 |
| 20 | Mode `--auto` + prédiction au clavier + scénarios | Roberto | S3 |
| 21 | README + CONTRIBUTIONS + valgrind | Roberto | S3 |
| 22 | Rapport parties 7, 8, 9 + annexes | Tous | S3 |
| 23 | Slides PDF + vidéo plan B + 3 répétitions | Tous | S3 |
| 24 | Archive finale `B2_Groupe<N>_..._.zip` | Roberto | S3 |

> [!TIP]
> Dans un message de commit, écrivez `#12` pour lier le commit à l'issue 12 (ex. `feat(reseau): parcours BFS #12`). Dans une PR, écrivez `Closes #12` pour fermer l'issue automatiquement au merge. C'est une **preuve de contribution** très lisible pour le correcteur.

### 5.6 Tags de fin de semaine (= livrables hebdomadaires)

```bash
git checkout main && git pull
git tag -a v0.1-semaine1 -m "Livrable semaine 1 : donnees + init reseau"
git push origin v0.1-semaine1
```
`v0.1-semaine1` → `v0.2-semaine2` → `v1.0-final`. Le correcteur peut télécharger chaque version.

### 5.7 Résoudre un conflit (ça arrivera sur `main.c`)

```bash
git merge main                 # → "CONFLICT in src/main.c"
# Ouvrir src/main.c : chercher les blocs <<<<<<< ======= >>>>>>>
# Garder le bon code, supprimer les marqueurs, puis :
make && ./energie --auto       # vérifier que ça marche encore
git add src/main.c
git commit -m "fix(main): resolution conflit fusion"
```
**Prévention :** seul Roberto modifie `main.c`. Si quelqu'un a besoin d'y ajouter un appel, il le demande sur le groupe ou propose une PR courte.

---

## 6. 📅 Planning sur 3 semaines

> [!NOTE]
> Les dates ci-dessous partent du lundi 23/11. **Adaptez-les** aux dates de rendu données par l'enseignant.

```mermaid
gantt
    title Planning EcoSmart - 3 semaines
    dateFormat YYYY-MM-DD
    axisFormat %d/%m
    section Équipe
    Réunion lancement + contrat .h          :crit, j1, 2026-11-23, 1d
    Livrable S1 (tag v0.1)                  :milestone, m1, 2026-11-29, 0d
    Livrable S2 (tag v0.2)                  :milestone, m2, 2026-12-06, 0d
    Répétitions oral x3                     :crit, rep, 2026-12-10, 3d
    Rendu final + soutenance                :milestone, m3, 2026-12-13, 0d
    section 👑 Roberto
    Setup GitHub + squelette                :r0, 2026-11-23, 1d
    csv.c lecture + validation              :r1, 2026-11-24, 2d
    Mélange + 80/20 + normalisation         :r2, after r1, 2d
    Rapport P1 + P2                         :r3, 2026-11-26, 4d
    main.c menu + intégration               :r4, 2026-11-30, 5d
    Mode auto + README + CONTRIBUTIONS      :r5, 2026-12-07, 3d
    Assemblage rapport + slides + archive   :crit, r6, 2026-12-08, 5d
    section 🕸️ Seyf
    reseau.h + struct + création            :s1, 2026-11-24, 2d
    Initialisation 89 paramètres            :s2, after s1, 2d
    Adjacence globale + BFS + DFS           :s3, 2026-11-30, 3d
    Sauvegarde poids_finaux.txt             :s4, after s3, 2d
    Rapport P4 P5 P6 + schémas              :s5, 2026-11-30, 7d
    Rechargement modèle + annexes poids     :s6, 2026-12-07, 3d
    section 🤖 Enzo
    apprentissage.h + activations + CI      :e1, 2026-11-24, 4d
    Propagation avant + MSE                 :e2, 2026-11-30, 2d
    Rétropropagation + démo 1 itération     :crit, e3, after e2, 3d
    Rapport P3                              :e4, 2026-12-02, 4d
    Entraînement + évaluation + réglages    :crit, e5, 2026-12-07, 3d
    Rapport P8 + courbes                    :e6, 2026-12-08, 4d
```

### Ce qui doit être FINI à la fin de chaque semaine (« Definition of Done »)

| | Code (dans `main`, CI verte) | Rapport | Oral |
|---|---|---|---|
| **S1 Données** | ✅ CSV lu (520 lignes, lignes invalides signalées) ✅ mélange + 416/104 ✅ normalisation sur train ✅ réseau alloué + 89 poids aléatoires non nuls ✅ activations | P1 Contexte, P2 Données + répartition des rôles | — |
| **S2 Réseau** | ✅ forward 5→8→4→1 ✅ MSE ✅ backprop 1 itération affichée (l'erreur baisse) ✅ BFS/DFS ✅ sauvegarde ✅ menu | P3 Maths, P4 Structures, P5 BFS/DFS, P6 MLP + analyse avant apprentissage | Plan des slides |
| **S3 Final** | ✅ 3000 époques ✅ RMSE < 15 ✅ 3 fichiers résultats ✅ prédiction clavier ✅ README ✅ CONTRIBUTIONS ✅ valgrind propre | P7, P8, P9 + annexes ; **≥ 10 pages** relues | Slides PDF, vidéo plan B, 3 répétitions chronométrées |

---

## 7. 🗓️ Rituels d'équipe (15 min suffisent)

| Quand | Quoi | Qui anime |
|---|---|---|
| **Lundi** (15 min) | Revue du tableau Kanban, objectifs de la semaine, blocages | Roberto |
| **Mercredi** (message écrit) | « Hier j'ai fait / aujourd'hui je fais / je bloque sur » dans le groupe | Chacun |
| **Vendredi** (20 min) | Merge des PR, `make` + `--auto` sur `main`, tag de la semaine, envoi du livrable | Roberto |
| **Dès qu'on bloque > 30 min** | On demande dans le groupe (ne restez pas seul 3 h sur un bug) | — |

---

## 8. 🎯 Résultats de référence (mesurés sur notre code)

| Configuration (seed 42, 416 train / 104 test) | RMSE test | MAE | R² | Points perf. |
|---|:-:|:-:|:-:|:-:|
| Avant apprentissage (poids aléatoires) | 243 kWh | 225 | −5,68 | — |
| Régression linéaire (dossier d'analyse) | 41,0 | 25,4 | 0,847 | 0 |
| ReLU, η = 0,01, 3000 époques (conseil du dossier) | 15,4 | 11,4 | 0,973 | 1 ❌ |
| ReLU, η = 0,05, 3000 époques | 13,0 | 10,0 | 0,981 | 2 |
| **Sigmoïde, η = 0,5, 3000 époques ← NOTRE CHOIX** | **11,7** | **9,1** | **0,984** | **2 ✅** |
| Limite théorique (bruit de 4 %) | ≈ 8 | ≈ 6 | ≈ 0,99 | — |

> [!WARNING]
> **Windows et Linux ne donnent pas les mêmes nombres aléatoires** (`rand()` est différent). Sous Windows vous aurez des chiffres un peu différents (testé sur 8 graines : la sigmoïde avec η = 0,5 donne entre 10,8 et 16,9 kWh, et moins de 15 dans 7 cas sur 8).
> 👉 **Les chiffres officiels du rapport sont ceux de la CI GitHub (Linux)**. On les télécharge dans l'onglet *Actions* → *Artifacts* → `resultats`. Comme ça, tout le monde a les mêmes chiffres.

---

## 9. 🎤 Oral : 5 minutes strictes (coupé à 5:30) + 10 min de questions

| Temps | Qui | Slide | Contenu |
|---|---|---|---|
| 0:00–0:30 | 👑 Roberto | 1 | Titre, équipe et rôles, la question métier : « combien mon bâtiment devrait-il consommer ? » |
| 0:30–1:30 | 👑 Roberto | 2 | Les 5 capteurs, 520 lignes, courbe en « V », **paradoxe de la luminosité**, préparation (80/20, Min-Max sur le train) |
| 1:30–2:20 | 🕸️ Seyf | 3 | Le réseau = graphe orienté pondéré, schéma 5→8→4→1, matrices W1[5][8], W2[8][4], W3[4][1], 89 paramètres |
| 2:20–3:10 | 🕸️ Seyf | 4 | Matrice vs liste d'adjacence (100 % vs 23,5 %), BFS = propagation couche par couche, DFS impossible, MLP (pas CNN/RNN) |
| 3:10–3:50 | 🤖 Enzo | 5 | Forward → MSE → rétropropagation → mise à jour, courbe de MSE par époque |
| 3:50–4:40 | 🤖 Enzo | 6 | **Démo live** : `./energie --auto` puis 1 prédiction au clavier ; RMSE 11,7 vs 41 (linéaire) |
| 4:40–5:00 | 👑 Roberto | 7 | Conclusion : réponse à la question métier, limites, pistes (LSTM, détection d'anomalies) |

**Démo :** terminal déjà ouvert dans le bon dossier, police agrandie (taille ≥ 20), `make` déjà fait. **Plan B :** une vidéo d'1 minute (Win + G sous Windows, ou OBS) sur une clé USB **et** sur le PC.

> [!TIP]
> **Questions croisées :** le jury interroge chacun sur sa partie **puis sur celle d'un autre**. Chaque guide perso contient une section *« Comprendre le travail des autres »* et une liste de questions et réponses. La veille, faites-vous mutuellement passer les questions.

---

## 10. ✅ Checklist de dépôt final (Roberto coche, les 2 autres vérifient)

- [ ] Archive nommée `B2_Groupe<N>_HERNANDEZ_DJILALIAYAD_<NomEnzo>.zip`
- [ ] `docs/rapport.pdf` : **≥ 10 pages de contenu** (hors page de garde, sommaire, sources, annexes), sommaire paginé, figures numérotées et légendées, police 11 ou 12
- [ ] `docs/slides.pdf` : 6 à 8 slides
- [ ] Code complet + `Makefile` + `README.md` + `CONTRIBUTIONS.md`
- [ ] `data/energie_batiment.csv`
- [ ] `resultats/` rempli **par le programme** (3 fichiers)
- [ ] Lien du dépôt GitHub dans le README + enseignant invité comme collaborateur
- [ ] Testé sur une machine propre : `git clone` → `make` → `./energie --auto` ✅
- [ ] `make` : **0 warning** · valgrind : **0 fuite**
- [ ] Aucune lib d'IA, uniquement `stdio.h`, `stdlib.h`, `string.h`, `math.h`
- [ ] Rendu **avant** l'heure limite (−2 pts par jour de retard)

| ⚠️ Pénalité | Conséquence | Comment l'éviter |
|---|---|---|
| Code qui ne compile pas | Code plafonné à **6/16** | CI obligatoire sur chaque PR + test « machine propre » |
| Bibliothèque d'IA | **0/16** | Seulement la lib standard + `math.h` |
| Plagiat entre groupes | **0/40** | Réécrire avec son style ; dépôt **privé** |
| Rapport < 10 pages | −2 pts | Compter les pages au plus tard le mercredi de S3 |
| Membre sans contribution visible | Note individuelle baissée | Branches + commits nominatifs + `CONTRIBUTIONS.md` |
| Retard | −2 pts / jour | Rendu la veille au soir |

---

## 11. 💻 Environnement de travail sous Windows

`make` et `valgrind` n'existent pas nativement sous Windows. La solution la plus simple est **WSL** (Ubuntu dans Windows) :

```powershell
# PowerShell en administrateur, une seule fois, puis redémarrer
wsl --install
```
```bash
# Dans le terminal Ubuntu
sudo apt update && sudo apt install -y build-essential valgrind git
cd /mnt/c/Users/<vous>/Documents      # vos fichiers Windows sont ici
git clone https://github.com/<compte>/B2_Groupe<N>_EcoSmart.git
cd B2_Groupe<N>_EcoSmart && make && ./energie
```
**Éditeur conseillé :** VS Code + extension « WSL » (vous codez sous Windows, ça compile sous Linux).
**Si vous restez sur Code::Blocks :** *Project → Build options → Search directories → Compiler* : ajouter `include` ; *Linker settings → Other linker options* : `-lm` ; *Compiler settings → Other options* : `-Wall -Wextra -std=c99`. **Mais avant chaque PR, vérifiez avec `make`** (c'est ce que le correcteur utilise).
