# Jeu du Pendu en C
---

## Description

Ce projet est une implémentation du jeu du pendu en C utilisant la communication interprocessus (**IPC**) entre un processus père et un processus fils. On utilisera aussi la mémoire partagée, les pipes et les signaux.

## Compilation et exécution
### **1. Compilation**
Utilisez `make` pour compiler le projet :
```
make
```
### **2. Exécution**
Pour exécuter le programme, utilisez `./pendu [liste des options]`  
Pour affichez la liste des options :  
```
./pendu -h
ou
./pendu --help
```
**Liste des options :**
- Afficher l'aide
- Afficher les règles du jeu
- Afficher le nom des étudiants
- Définir le nombre du vies *
- Choisir le fichier de mots **  


 
*Vous pouvez choisir un nombre de vies allant de 1 à 10   
**Pour sélectionner le fichier de mot souhaité : `./pendu -w cheminFichier/nomFichier.csv`

## **Règles du jeu**

Une fois le jeu lancé, le nombre de vie est affiché, et vous pouvez entrer une lettre.
- Si celle-ci est correcte alors les occurrences de cette lettre apparaissent et le nombre d'erreurs restantes s'affiche.

- Si celle-ci est incorrecte, le pendu s'actualise et le nombre d'erreurs restantes diminue de 1.

Les lettres testées s'afficheront en dessous.  
Vous pourrez ensuite continuer.

- Si vous épuisez toutes vos vies, le pendu sera complet et vous avez **perdu**.

- Si vous découvrez toutes les lettres du mot, vous avez **gagné**.

## **Description du code**
### **1. Les fichiers**

- **pendu.c** - Programme principal
- **fonctions.c** - Fichier contenant toutes les fonctions (hors processus)
- **proc.c** - Fichier contenant toutes les fonctions gérant les processus et la mémoire partagée
- **pendu.h** - Fichier contenant les macros et les signatures de toutes les fonctions du programme
- **makefile** - Fichier permettant d'automatiser la compilation du projet
- **/programmes**
  - gagne.c
  - perd.c
  - gagne - Exécutable pour afficher la victoire
  - perd - Exécutable pour afficher la défaite
  - pendu - Fichier clé de la mémoire partagée
  - mots.csv - Fichier de mots par défault contenant 40 mots

### **2. Fichier `pendu.c`**
- **Fonction `choisirMot()` :**  
Cette fonction permet d'ouvrir le fichier sélectionné (ou par défault), de choisir choisir un mot de façon aléatoire et de le renvoyer.

- **Fonction `main()` :**  
Le programme principal initialise le nombre de vies et le fichier de mots avec leur valeurs par défault, ensuite il gère le cas où il y a des options. Puis il initialise la capture des signaux et lance le début du jeu avec l'appel `start(vies);`

### **3. Fichier `fonctions.c`**
- **Procédure `afficherAide()` :**  
Cette procédure affiche l'aide pour l'utilisation des options

- **Procédure `afficherRegles()` :**  
Cette procédure affiche les règles du jeu du pendu

- **Procédure `afficherNoms()` :**  
Cette procédure affiche les noms des étudiants ayant réalisé ce projet

- **Procédure `signalFinPartie()` :**  
Cette procédure sert à gérer la fin de partie en attribuant la gestion de signaux de `SIGUSR1` et `SIGUSR2`

- **Procédure `gagne()` et `perd()` :**  
Ces deux procédures servent à exécuter le programme `gagne` ou `perd` pour afficher la fin de partie

- **Fonction `start()` :**  
Cette fonction permet d'initialiser le fichier clé de la mémoire partagée et de gérer le cas du processus actuel, pour savoir si c'est le père ou le fils

- **Fonction `recupererLettre()` :**  
Cette fonction va retourner la lettre qui a été tapé

- **Procédure `afficherEtat()` :**  
Cette procédure va afficher l'état actuel du jeu avec le mot actuel, le nombre d'erreurs restantes et les lettres testées.

- **Procédure `afficherPendu()` :**  
Cette procédure va afficher le pendu en fonction du nombre de vies restantes

### **4. Fichier `proc.c`**
- **Procédure `creerPipe()` :**  
Cette procédure va créer un pipe (canal de communication inter-processus) en utilisant pipe(fd)

- **Procédure `pipePere()` :**  
Le but de cette procédure est de gérer le coté père du pipe, en envoyant des lettres aux fils et en mettant à jour l'affichage du jeu

- **Procédure `pipeFils()` :**  
Cette procédure gére le coté fils du pipe, lit les lettres envoyées par le père et met à jour la mémoire partagée

- **Procédure `initFichierFtok()` :**  
Initialise un fichier servant de clé pour l'accès à la mémoire partagée (plus sécurisé qu'un simple entier)

- **Fonction `creationMemoireFils()` :**  
Cette fonction va créer et initialiser la mémoire partagée avec le mot à deviner et les vies restantes

- **Fonction `connexionMemoirePere()` :**  
Cette fonction permet au père de se connecter à la mémoire partagée pour récupérer et mettre à jour l'état du jeu

- **Procédure `reset()` :**  
Cette procédure libère la mémoire partagée et termine le processus


## **Auteurs**
Ce projet a été réalisé par :
>- **CAZENAVE Victor**
>- **CASTERAN Nolan**
  
---