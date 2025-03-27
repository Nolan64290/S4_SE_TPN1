#include "pendu.h"

// Fonctions pour afficher les options :
void afficherAide(){
    printf("Usage : ./pendu [OPTIONS]...\n");
    printf("Jeu du pendu via IPC.\n\n");
    printf("Options :\n");
    printf("   -h, --help         \t\tAffiche cette aide et quitte.\n");
    printf("   -r, --rules        \t\tAffiche les regles du jeu.\n");
    printf("   -s, --student      \t\tAffiche le nom des etudiants ayant realise le projet.\n");
    printf("   -l, --lives [nb]   \t\tDefinit le nombre maximal d'erreurs (par defaut 6, max 10).\n");
    printf("   -w, --wordlist [fichier]  \tDefinit le fichier contenant la liste des mots a utiliser.\n");
    exit(0);
}
void afficherRegles() {
    printf("Regles du jeu du pendu :\n");
    printf("   1. Le joueur doit deviner un mot en proposant des lettres.\n");
    printf("   2. A chaque erreur, une partie du pendu apparait.\n");
    printf("   3. Le jeu se termine si le mot est trouve ou si le pendu est complete.\n");
    printf("\n   Bonne chance !!  ;-)\n");
    exit(0);
}
void afficherNoms() {
    printf("Projet realise par :\n   - Etudiant 1 : CASENAVE Victor\n   - Etudiant 2 : CASTERAN Nolan\n");
    exit(0);
}

// Fonction choix du mot dans un fichier csv
char* choisir_mot(){
    // Lecture du fichier csv pour connaitre le nombre de mots
    FILE* fp = fopen("fichier_mots.csv", "r");
    if(fp == NULL){
        perror("Erreur lors de l'ouverture du fichier");
        return 1;
    }
    int nbr_mots = 0;
    char ligne[MAX_LENGTH];
    while(fgets(ligne, sizeof(ligne), fp)){
        nbr_mots++;
    }
    if(nbr_mots==0){
        printf("Fichier vide !\n");
        fclose(fp);
        exit(0);
    }
    // Seconde lecture du csv pour copier les mots dans le tableau
    rewind(fp);
    char** mots = malloc(nbr_mots*sizeof(char*));
    int i=0;
    while(fgets(ligne, sizeof(ligne), fp) && i<nbr_mots){
        ligne[strcspn(ligne, "\n")] = 0;
        mots[i] = strdup(ligne);
        i++;
    }
    fclose(fp);
    // Sélection aléatoire d'un mot dans le tableau
    srand(time(NULL));
    int index = rand() % nbr_mots;
    printf("Mot : %s\n", mots[index]);
    // Libération du tableau de mots
    char* mot_choisi = strdup(mots[index]);
    for(int j=0; j<nbr_mots; j++){
        free(mots[j]);
    }

    return mot_choisi;
}

// Fonction pour lancer le programme gagne ou perd
void gagne() {
    execl("./programmes/gagne", "./gagne", (char *)NULL);
    perror("Erreur execlp pour ./gagne");
    exit(0);
}
void perd() {
    execl("./programmes/perd", "./perd", (char *)NULL);
    perror("Erreur execlp pour ./perd");
    exit(0);
}

//===================================================================================
// Début du programme :
//===================================================================================
int main(int argc, char *argv[]){

    int vies = VIES_DEFAULT;
    char* fichier_mots;

    // Code qui gère les options lors de l'exécution du programme :
    //=============================================================
    for(int i=1; i<argc; i++){
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0){
            afficherAide();
        } else if (strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--rules") == 0){
            afficherRegles();
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--student") == 0){
            afficherNoms();
        } else if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--lives") == 0){
            if (i+1 < argc){
                vies = atoi(argv[++i]);
                if (vies < 1 || vies > VIES_MAX) {
                    printf("Erreur : Le nombre de vies doit etre entre 1 et %d.\n", VIES_MAX);
                    exit(0);
                }
            } else {
                printf("Erreur : Option -l / --lives requiert un argument numerique.\n");
                exit(0);
            }
        } else if (strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--wordlist") == 0){
            if (i+1 < argc){
                fichier_mots = argv[++i];
            } else {
                printf("Erreur : Option -w / --wordlist requiert un fichier.\n");
                exit(0);
            }
        } else {
            printf("Option inconnue : %s\n", argv[i]);
        }
    }

    // Lancement du jeu :
    //===================

    // Affichage des paramètres
    printf("\nLancement du jeu du pendu :\n===========================\n\n");
    printf("Nombre de vies : %d\n", vies);  

    start();


    return 0;
}