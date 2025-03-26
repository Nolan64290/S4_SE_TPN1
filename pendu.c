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

// Fonction lecture du CSV
int lire_csv(char *file, char mots[MAX_WORD][MAX_LENGTH]){
    FILE* fichier = fopen(file, "r");
    if(fichier == NULL){
        perror("Erreur lors de l'ouverture du fichier");
        return 1;
    }
    char line[1024];
    int count = 0;

    while(fgets(line, sizeof(line), fichier) && count < MAX_WORD){
        char *token = strtok(line, ",;\n");
        while(token != NULL && count<MAX_WORD){
            strncpy(mots[count], token, MAX_LENGTH-1);
            mots[count][MAX_LENGTH-1] = '\0';
            count++;
            token = strtok(NULL, ",;\n");
        }
    }
    fclose(fichier);
    return count;
}

// Fonction pour lancer le programme gagne ou perd
void gagne() {
    printf("Fonction gagne\n");
    execl("./programmes/gagne", "./gagne", (char *)NULL);
    perror("Erreur execlp pour ./gagne");
    exit(0);
}
void perd() {
    printf("Fonction perd\n");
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
    
    char mots[MAX_WORD][MAX_LENGTH];
    int nbr_mots = lire_csv("fichier_mots.csv", mots);

    for(int i=0; i<nbr_mots; i++){
        printf("%s\n", mots[i]);
    }

    

    start();


    return 0;
}