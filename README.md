# MiShell

## Description
MiShell est un shell minimaliste implémenté en C pour un projet de programmation système. Il prend en charge l'exécution de commandes de base, les pipes et les redirections en nombre limité, et des commandes personnalisées pour l'analyse système dans un environnement Linux.

## Équipe
Groupe 25 - 4 membres :
- Boulahya Nada
- Brumant Melvyn
- Kulesza Marion
- Tournadre Louis

## Structure du Projet
Ce projet suit une structure classique de projet C :
- `src/` : Fichiers de code source (.c)
- `include/` : Fichiers d'en-tête (.h)
- `build/` : Fichiers objets (.o)
- `Makefile` : Script de compilation
- `README.md` : Ce fichier
- `GP/` : Fichiers de gestion de projet (ex. diagramme de Gantt)

## Installation et Compilation
1. Assurez-vous d'avoir `gcc` et `make` installés.
2. Clonez ou naviguez vers le répertoire du projet.
3. Exécutez `make` pour compiler l'exécutable (`mishell`).
4. Utilisez `make clean` pour supprimer les fichiers objets, `make fclean` pour supprimer l'exécutable, ou `make re` pour recompiler.

## Utilisation
- Lancez `./mishell` pour démarrer le shell.
- Entrez des commandes comme dans un shell standard.
- Quittez avec `fin` ou Ctrl-D.

## Fonctionnalités
### A. Le Mini-Shell
- Support des pipes (`|`) et redirections (`>`, `<`) en utilisant `pipe()`, `dup2()`, et `fork/exec`.
- Sortie propre via la commande `fin` ou Ctrl-D.
- Exécution de commandes externes via `fork/exec`.
- [BONUS] Gestion appropriée des processus (avant-plan/arrière-plan) avec `wait/waitpid`.

### B. Commandes via fork+exec
- `myps` : `ps` avec PID, PPID, UID, VSZ, RSS, CMD, et totaux.
- `mypstree` : `pstree -p`.
- `mynetstat` : `netstat -tunap`.
- `myarp` : `arp -n`.
- `myexe` : Recherche d'exécutables ELF (commande personnalisée).

### C. Commandes Implémentées
- `myinfo` : Infos système depuis `/proc` (hostname, kernel, arch ; uptime ; moyennes de charge).
- `myenv -p <PID>` : Liste les variables d'environnement d'un processus depuis `/proc/<PID>/environ`.
- `mymaps -p <PID>` : [À implémenter].
- `mydump -p <PID> --start 0x... --end 0x... -o fichier` : [À implémenter].

### D. Commandes Optionnelles (Bonus, 1 obligatoire pour les groupes de 4)
- `mylof -p <PID>` : [À décrire].
- `mydelexe` : [À décrire].

## Planning prévu
Voir gantt.md

## Planning effectif (à remplir au fur et à mesure)
### Étape 1 - Lancement du projet / mini-shell opérationnel
### Étape 2 - Réalisation des commandes de la catégorie B
### Étape 3 - Réalisation des commandes de la catégorie C et le cas échéant D
### Étape 4 - Construction du scénario de démonstration et préparation de la soutenance
- Développer un scénario crédible pour la démonstration de forensics (ex. VMs isolées, processus suspects simulés). Discuter avec les enseignants.

## Prérequis
- Environnement Linux.
- Accès à `/proc` pour les infos système.
- Bibliothèques C standard.
- Pour la démo : Configuration isolée (VMs ou CyberRange).
