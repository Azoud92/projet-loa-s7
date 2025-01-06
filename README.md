# Projet de Langages à Objets Avancés 2024

## Auteurs
Projet réalisé par **Evan JOFFRIN** (22102052) et **Ali EL JAMAI** (22104439).

# Compilation
Il suffit simplement de lancer la commande :
```bash
make
```

# Exécution du jeu
Après avoir compilé, vous pouvez lancer le jeu via :
```bash
./game
```

# Configuration
- Pour débloquer tous les niveaux d'un coup, il faut éditer le fichier `/data/progression.json` et mettre toutes les valeurs à `true`.
- Pour tester le système de pagination des niveaux, vous pouvez éditer la constante `NB_LEVELS_PER_PAGE` définie dans `src/Main.cpp`, en choisissant le nombre de niveaux à afficher par page.

# Le jeu
Une fois dans le jeu, vous avez par défaut accès au niveau 1.
Pour débloquer les niveaux suivants, il faut débloquer chaque niveau un par un.