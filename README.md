# EcoSmart Building

EcoSmart Building est un projet en C99 qui estime la consommation horaire d’un bâtiment en kilowattheures. Un réseau de neurones `5 → 8 → 4 → 1` utilise cinq mesures : la température intérieure, la température extérieure, l’humidité, la luminosité et la présence.

Le dépôt contient le jeu de données d’origine et le programme complet : `src/csv.c` et `src/main.c` (Roberto), `src/reseau.c` (Seyf) et `src/apprentissage.c` (Enzo).

## Tester le module réseau

Sous Windows, avec GCC et MinGW Make, à la racine du projet :

```powershell
mingw32-make test-reseau
```

Sous Linux ou WSL :

```bash
make test-reseau
```

Sous Windows avec GCC seul :

```powershell
gcc -Iinclude -Wall -Wextra -Wpedantic -Werror -std=c99 tests/test_reseau.c src/reseau.c -o test_reseau.exe -lm
.\test_reseau.exe
```

Le test contrôle les 89 paramètres, vérifie la matrice d’adjacence, affiche les parcours BFS et DFS, puis sauvegarde et recharge `poids_demo.txt`. Les messages « Parametres ou bornes invalides » et « Modele incompatible ou incomplet » sont attendus pendant les tests d’erreur. Le test se termine par `OK`. Le fichier de démonstration contient des poids d’initialisation.

## Compiler et exécuter le programme

Sous Linux ou WSL, à la racine du projet :

```bash
make
./energie --auto
./energie
valgrind --leak-check=full --error-exitcode=1 ./energie --auto
```

Sous Windows, les commandes correspondantes sont `mingw32-make`, `.\energie.exe --auto` et `.\energie.exe`. Le mode `--auto` entraîne et évalue le modèle. Le lancement sans argument ouvre le menu interactif.

## Exemple de sortie

Résultat de `./energie --auto` sous Linux (graine 42, sigmoïde, taux 0,5, 3000 époques) :

```text
520 lignes chargees, 0 ignorees
Train : 416 lignes | Test : 104 lignes
Donnees pretes
--- Avant apprentissage ---
Attention : le reseau n'est pas encore entraine
RMSE = 260.17 kWh | MAE = 242.58 kWh | R2 = -6.649
Objectif RMSE < 15 kWh : pas atteint
--- Apprentissage ---
Entrainement : 3000 epoques, eta = 0.50
Epoque    1 | MSE train = 0.038324 | MSE test = 0.037109
...
Epoque 3000 | MSE train = 0.000348 | MSE test = 0.000491
Erreurs par epoque dans resultats/erreurs_epoques.csv
--- Apres apprentissage ---
RMSE = 11.53 kWh | MAE = 8.70 kWh | R2 = 0.985
Objectif RMSE < 15 kWh : atteint
Resultats dans le dossier resultats/
```

Le programme écrit `erreurs_epoques.csv`, `predictions_test.csv` et `poids_finaux.txt` dans `resultats/`. Sous Windows, `rand()` donne d’autres tirages : la RMSE est de 11,07 kWh.

## Vérification de la mémoire

`valgrind --leak-check=full ./energie --auto` ne trouve aucune fuite et aucune erreur (19 allocations, 19 libérations) :

![Capture valgrind : aucune fuite](docs/figures/valgrind.png)

Ce test est relancé à chaque push par `.github/workflows/build.yml`.

## Documentation

- [Guide du module réseau et de son intégration](docs/GUIDE_SEYF.md)
- [Sections 4 à 6 du rapport et préparation de l’oral](docs/RAPPORT_SEYF.md)
- [Schéma de l’architecture 5–8–4–1](docs/figures/architecture.png)
- [Graphe indexé des 18 neurones et des 76 arcs](docs/figures/graphe_indexe.png)
- [Graphe modifiable dans diagrams.net](docs/figures/graphe_indexe.drawio)
- [Plan d’équipe](docs/organisation/00_PLAN_EQUIPE_ET_GITHUB.md)
- [Répartition des contributions](CONTRIBUTIONS.md)
