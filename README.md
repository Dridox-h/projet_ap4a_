Projet AP4A — Simulation de contrôle d'accès
==========================================

Résumé
------
Ce projet simule un système de contrôle d'accès (badges + lecteurs + serveur).
Il permet de :
- charger une configuration (badges, lecteurs, règles) depuis un fichier texte;
- simuler une journée (8h–20h) avec tentatives d'accès aléatoires;
- journaliser les accès autorisés et refusés dans deux fichiers distincts (a_logs.txt et d_logs.txt);
- afficher des statistiques à la fin de la simulation.

Format du fichier de configuration
----------------------------------
Le fichier de config (`src/config.txt`) est texte simple, encodage UTF-8.
Lignes supportées (sans guillemets) :
- `badge:<ID>`
  - Définit un badge (ID libre, ex. PROF001, ETU001)
- `lecteur:<TYPE>;<ID>;<EMPLACEMENT>;<NOM>`
  - TYPE = `B` (Bâtiment) ou `S` (Salle)
  - ID = entier (ex. 1, 2...)
  - EMPLACEMENT, NOM = chaînes (peuvent contenir espaces)
  - Exemple : `lecteur:B;1;Entrée principale;Bâtiment A`
- `rule:<LECTEUR_ID>;<BADGE_ID>`
  - Associe le badge au lecteur (autorisation)
  - Exemple : `rule:1;PROF001`
- Commentaires : lignes commençant par `#` ou lignes vides sont ignorées

Exemple
-------
```
# Badges
badge:PROF001
badge:ETU001

# Lecteurs
lecteur:B;1;Entrée principale;Bâtiment A
lecteur:S;3;1er étage;Salle 101

# Règles
rule:1;PROF001
rule:3;PROF001
rule:1;ETU001
```

Compilation et exécution (PowerShell / MinGW)
--------------------------------------------
la compilation se fait dans cmakefile avec : 

cd build
cmake ..
cmake --build .

fichier généré dans build/Debugs/

./controle_acces.exe

Fichiers de logs
----------------
- `a_logs.txt` : contient les lignes horodatées pour chaque accès autorisé.
- `d_logs.txt` : contient les lignes horodatées pour chaque accès refusé.

Format d'une ligne de log :
```
YYYY-MM-DD HH:MM:SS - Badge <ID> -> Lecteur #<ID> : AUTORISÉ
YYYY-MM-DD HH:MM:SS - Badge <ID> -> Lecteur #<ID> : REFUSÉ
```

