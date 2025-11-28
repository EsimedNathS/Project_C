# 🚀 Shoot'Em Up - Projet C avec SFML

Un jeu de type shoot'em up complet développé en C avec la bibliothèque graphique SFML (CSFML).

## ✨ Fonctionnalités

### 🎮 Gameplay
- **Vaisseau joueur** contrôlable avec flèches directionnelles ou ZQSD
- **Système de tir** avec projectiles illimités
- **Ennemis** qui apparaissent et descendent automatiquement
- **Système de vies** (3 vies de départ)
- **Invincibilité temporaire** après avoir été touché (avec effet de clignotement)
- **Game Over** quand toutes les vies sont perdues
- **Difficulté progressive** : les ennemis deviennent plus rapides avec le score

### 🎨 Graphismes
- **Arrière-plan animé** avec 100 étoiles défilantes (effet de parallaxe)
- **Système de particules** : explosions avec 15-20 particules par ennemi détruit
- **Effets visuels** : fade-out, gravité sur les particules
- **Design moderne** : vaisseau et projectiles cyan/bleu électrique
- **HUD en temps réel** : affichage du score et des vies avec icônes cœur
- **Maximum 500 particules** simultanées pour des explosions spectaculaires

### 🔊 Audio
- **Sons générés procéduralement** (pas de fichiers externes requis)
- **Son de tir** laser électrique
- **Son d'explosion** pour chaque ennemi détruit
- **Son de dégâts** quand le joueur est touché
- **Activation/désactivation** des sons avec la touche M

### ⚡ Performances
- **Architecture optimisée** : recyclage des objets (pas d'allocation pendant le jeu)
- **60 FPS** constants
- Gère jusqu'à **50 projectiles + 20 ennemis + 500 particules + 100 étoiles** simultanément

## 📦 Installation de SFML (macOS)
## 🎮 Contrôles

### En jeu
- **Flèches directionnelles OU ZQSD** : Déplacer le vaisseau
- **Espace** : Tirer
- **M** : Activer/Désactiver les sons
- **ESC** : Quitter le jeu

## 📚 Étapes du développement

- [x] **Étape 1** : Initialisation du projet, fenêtre et boucle principale
- [x] **Étape 2** : Implémentation du vaisseau joueur
- [x] **Étape 3** : Gestion des tirs du joueur
- [x] **Étape 4** : Ajout des ennemis et collisions
- [x] **Étape 5** : Amélioration du gameplay (score, vies, difficulté)
- [x] **Étape 6** : Effets graphiques (explosions, particules, arrière-plan)
- [x] **Étape 7** : Effets sonores et optimisation finale
# Compiler le projet
make

# Compiler et lancer directement
make run

# Nettoyer les fichiers compilés
make clean
```

## 🎮 Utilisation

### Lancer le jeu
```bash
./shootemup
```

### Contrôles (à venir)
- **Échap** : Quitter le jeu
- **Flèches directionnelles** : Déplacer le vaisseau (prochaine étape)
- **Espace** : Tirer (à venir)

## 📚 Étapes du développement

- [x] **Étape 1** : Initialisation du projet, fenêtre et boucle principale
- [ ] **Étape 2** : Implémentation du vaisseau joueur
- [ ] **Étape 3** : Gestion des tirs du joueur
- [ ] **Étape 4** : Ajout des ennemis et collisions
- [ ] **Étape 5** : Amélioration du gameplay (score, vies)
- [ ] **Étape 6** : Effets graphiques (explosions, animations)
- [ ] **Étape 7** : Effets sonores et optimisation

## 📁 Structure du projet

```
Project_C/
## 📁 Structure du projet

```
Project_C/
├── src/                        # Code source organisé par modules
│   ├── core/                   # Cœur du jeu
│   │   └── main.c             # Fichier principal et boucle de jeu
│   ├── entities/              # Entités du jeu
│   │   ├── player.c           # Gestion du vaisseau joueur
│   │   ├── bullet.c           # Système de tir et projectiles
│   │   └── enemy.c            # Gestion des ennemis et collisions
│   ├── graphics/              # Effets graphiques
│   │   ├── particles.c        # Système de particules pour explosions
│   │   └── background.c       # Arrière-plan animé avec étoiles
│   ├── ui/                    # Interface utilisateur
│   │   └── hud.c              # Affichage score, vies, état audio
│   └── audio/                 # Système audio
│       └── audio.c            # Gestionnaire audio (afplay macOS)
├── include/                    # Headers organisés par modules
│   ├── entities/              # Headers des entités
│   ├── graphics/              # Headers des effets graphiques
│   ├── ui/                    # Headers de l'interface
│   └── audio/                 # Headers audio
├── sounds/                     # Fichiers audio
│   ├── shoot.aiff             # Son de tir
│   ├── explosion.aiff         # Son d'explosion
│   └── hit.aiff               # Son de dégâts
├── build/                      # Fichiers compilés (généré automatiquement)
├── Makefile                    # Configuration de compilation
└── README.md                   # Documentation complète

## 🎓 Concepts C utilisés

Ce projet illustre de nombreux concepts de programmation en C :

### Structures et types personnalisés
- `typedef struct` pour organiser les données (Player, Enemy, Bullet, etc.)
- Pointeurs de structures
- Tableaux de structures

### Gestion de la mémoire
- Allocation dynamique avec `malloc()`
- Libération avec `free()`
- Système de recyclage d'objets (pool d'objets)

### Organisation du code
- Séparation en modules (fichiers .h et .c)
- Fonctions avec préfixes (ex: `player_create`, `enemy_update`)
- Encapsulation des données

### Algorithmes
- Détection de collisions (distance euclidienne)
- Génération de nombres aléatoires
- Système de particules physiques
- Synthèse sonore procédurale

### Performance
- Éviter les allocations pendant le jeu
- Réutilisation d'objets (pooling)
- Optimisation de la boucle de jeu

## 🎯 Conseils pour jouer

1. **Restez mobile** : Les ennemis deviennent plus rapides avec le score
2. **Utilisez l'invincibilité** : Après avoir été touché, vous avez 2 secondes d'invincibilité (clignotement)
3. **Visez bien** : Chaque ennemi détruit rapporte 1 point
4. **Survivez** : Vous avez 3 vies, utilisez-les judicieusement !

## 🔧 Améliorations possibles

- [ ] Différents types d'ennemis
- [ ] Power-ups (vie supplémentaire, bouclier, tir multiple)
- [ ] Niveaux avec boss
- [ ] Sauvegarde du meilleur score
- [ ] Menu principal
- [ ] Musique de fond
- [ ] Plus d'effets visuels (traînées, distorsions)

## 📝 Crédits

Projet développé dans le cadre d'un cours de C.
- Bibliothèque graphique : SFML (CSFML)
- Sons : Générés procéduralement (synthèse audio)
- Code : 100% C

---

**Amusez-vous bien ! 🚀✨** Erreur "library not found"
Si vous avez une erreur lors de la compilation :
```bash
# Vérifier où CSFML est installé
brew --prefix csfml

# Adapter le Makefile avec le bon chemin si nécessaire
```

### CSFML non trouvé
```bash
# Réinstaller CSFML
brew reinstall csfml
```

## 📖 Ressources

- [Documentation SFML](https://www.sfml-dev.org/documentation/)
- [Documentation CSFML](https://www.sfml-dev.org/download/csfml/)
