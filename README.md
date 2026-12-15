# EcoSmart Building

EcoSmart Building est un projet en C99 qui estime la consommation horaire d’un bâtiment en kilowattheures. Un réseau de neurones `5 → 8 → 4 → 1` utilise cinq mesures : la température intérieure, la température extérieure, l’humidité, la luminosité et la présence.

Le dépôt contient le jeu de données d’origine et les interfaces des trois modules. La branche de Seyf contient le réseau, son test et les schémas. La compilation du programme complet nécessite aussi `src/csv.c` et `src/main.c` (Roberto), ainsi que `src/apprentissage.c` (Enzo).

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

## Exécuter le programme après intégration

Sous Linux ou WSL, à la racine du projet :

```bash
make
./energie --auto
./energie
valgrind --leak-check=full --error-exitcode=1 ./energie --auto
```

Sous Windows, les commandes correspondantes sont `mingw32-make`, `.\energie.exe --auto` et `.\energie.exe`. Le mode `--auto` entraîne et évalue le modèle. Le lancement sans argument ouvre le menu interactif.

## Documentation

- [Guide du module réseau et de son intégration](docs/GUIDE_SEYF.md)
- [Sections 4 à 6 du rapport et préparation de l’oral](docs/RAPPORT_SEYF.md)
- [Schéma de l’architecture 5–8–4–1](docs/figures/architecture.png)
- [Graphe indexé des 18 neurones et des 76 arcs](docs/figures/graphe_indexe.png)
- [Graphe modifiable dans diagrams.net](docs/figures/graphe_indexe.drawio)
- [Plan d’équipe](docs/organisation/00_PLAN_EQUIPE_ET_GITHUB.md)
- [Répartition des contributions](CONTRIBUTIONS.md)
