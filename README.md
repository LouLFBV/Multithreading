# Quoridor AI — Moteur C++ Multithreadé (MCTS)

Moteur de jeu et intelligence artificielle pour **Quoridor**, conçu en C++ moderne (C++20) pour la haute performance en tournoi. L'IA combine une recherche **MCTS (Monte Carlo Tree Search)** multithreadée avec un **pool de threads persistant**, des **arènes mémoire pré-allouées**, un **MCTS Solver** (propagation `Win`/`Loss`) et une représentation du plateau basée sur des **bitboards 64 bits**.

---

## Prérequis

- **CMake** (version 3.20+ recommandée)
- **Visual Studio 2022** ou **Visual Studio 2026** (avec le workload *Développement Desktop en C++* / MSVC x64)
- Un compilateur supportant **C++20**

---

## Compilation et installation

Le projet utilise des *CMake Presets* pour simplifier la génération de la solution Visual Studio.

### 1. Configurer le projet

Selon votre version de Visual Studio, lancez l'une des commandes suivantes à la racine du dépôt :

```bash
# Pour Visual Studio 2022
cmake --preset build-vs2022
```

ou

```bash
# Pour Visual Studio 2026
cmake --preset build-vs2026
```

### 2. Compiler en mode Release (recommandé pour le tournoi)

Pour bénéficier des optimisations complètes (indispensables pour maximiser le nombre de simulations MCTS par seconde) :

```bash
cmake --build --preset build-vs2022 --config Release
```

*(Remplacez `build-vs2022` par `build-vs2026` si vous utilisez VS 2026.)*

Vous pouvez également ouvrir directement le fichier `.sln` généré dans le dossier de build avec Visual Studio, sélectionner la configuration **`Release` | `x64`** et lancer la génération (`Ctrl + Maj + B`).

---

## Architecture du projet

Le flux de communication et de décision est orchestré autour des composants suivants :

- **`ProtocolParser` / `ProtocolWriter`** : assurent la communication avec l'arbitre via l'entrée/sortie standard (`std::cin` / `std::cout`).
  - Lecture des paramètres initiaux (nombre de cœurs, budget temps, identifiant du joueur) et des coups adverses (`P`, `H`, `V`) via `std::getline`.
  - Formatage et envoi des coups choisis par l'IA vers l'arbitre.
- **`AIController`** : chef d'orchestre entre la communication, la logique de jeu et le moteur de recherche. Il maintient la partie synchronisée et alloue le budget temps à chaque tour.
- **`Game` (Bitboards 64 bits)** : représente l'état du plateau (grille 9×9 pour les pions, 8×8 pour les murs), exécute les coups (`MakeMove`), génère les coups candidats (`GetCandidateMoves`) et analyse les plus courts chemins par **BFS** (`AnalyzePlayerPath`).
- **`MCTSEngine` & `MCTSNode`** :
  - **Pool de threads persistant** synchronisé par `std::mutex` et `std::condition_variable` (`searchEpoch_`, `activeWorkers_`) afin d'éviter la recréation des threads à chaque tour.
  - **Allocation par arène (`ThreadArena`)** pré-allouée par thread pour éliminer les allocations dynamiques coûteuses en cours de recherche.
  - **Sélection UCB1** avec gestion des pertes virtuelles (`virtualLoss_`) pour éviter que plusieurs threads n'explorent simultanément la même branche.
  - **MCTS Solver** : propagation des états prouvés (`ProvenState::Win` / `ProvenState::Loss`) et arrêt anticipé dès qu'une victoire forcée est trouvée à la racine.
  - **Playouts guidés** : simulations orientées par plus court chemin et murs de coupe (`cutH` / `cutV`), avec évaluation de position en cas de coupure.

---

## Validation et légalité des coups

La validité des coups est garantie **en amont** plutôt que revérifiée lors de leur exécution dans `Game::MakeMove` :
- **Coups adverses** : déjà contrôlés par l'arbitre qui fait autorité sur les règles.
- **Coups de notre IA** : filtrés dès leur génération dans `GetCandidateMoves` et `GetLegalsPawnMoves` (limites de la grille, sauts/diagonales, absence de chevauchement/croisement des murs et maintien d'un chemin valide pour les deux joueurs via BFS).

---

## Exécution

L'exécutable généré (en configuration `Release`) est conçu pour être lancé par l'arbitre de tournoi Quoridor qui lui transmet les commandes sur `std::cin` et lit ses coups sur `std::cout`.
