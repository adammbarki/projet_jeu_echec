# Jeu d'échecs en C

Jeu d'échecs développé en langage **C** avec la librairie **`libtableaunoir`**, réalisé dans le cadre d'un **projet scolaire**.

## Présentation et fonctionnalités

Le projet couvre les éléments suivants :

- **Plateau et pièces** : ensemble complet des pièces blanches et noires (pions, tours, cavaliers, fous, dames et rois) avec affichage du tour du joueur.
- **États et règles de partie** : gestion visuelle de la mise en échec, de l'échec et mat, du pat et de la promotion des pions.
- **Habillage sonore** : musique d'écran d'accueil et effets sonores pour les coups joués, les mises en échec, les coups invalides et la fin de partie.

## Technologies utilisées

- **Langage C**
- **Librairie `libtableaunoir`**
- **Makefile** (`make`)

## Structure du projet

```text
.
└── src/
    ├── Makefile              # Compilation du projet
    ├── echec.c               # Code source principal
    ├── echec                 # Exécutable compilé
    ├── echecc                # Exécutable compilé
    ├── echecr                # Exécutable compilé
    └── data/
        ├── image/            # 21 fichiers PNG (pièces, fonds, tour, échec, mat, pat, promotion)
        └── son/              # 5 fichiers audio MP3
            ├── ecran_accueil.mp3
            ├── coup.mp3
            ├── echec.mp3
            ├── erreur.mp3
            └── Gameover.mp3
```

## Prérequis et compilation

### Prérequis

- Un compilateur C (par exemple `gcc`) et l'utilitaire `make`
- La librairie **`libtableaunoir`** installée sur la machine 

### Compiler et lancer le jeu

1. Cloner le dépôt :
   ```bash
   git clone [https://github.com/adammbarki/projet_jeu_echec.git](https://github.com/adammbarki/projet_jeu_echec.git)
   cd projet_jeu_echec/src
   ```
2. Compiler avec le `Makefile` :
   ```bash
   make
   ```
3. Lancer l'exécutable généré (à adapter selon le nom produit par le `Makefile` parmi `echec`) :
   ```bash
   ./echec
   ```

## Cadre et crédits

- **Auteur** : Adam Mbarki ([@adammbarki](https://github.com/adammbarki)) 
- **Contexte** : projet scolaire réalisé à but pédagogique avec la librairie `libtableaunoir` 
