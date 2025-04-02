#include "pendu.h"

// Variable contenant le fichier de mot par défault
char* fichier_mots;

// Fonction choix du mot dans un fichier csv
char* choisirMot(){
    // Lecture du fichier csv pour connaitre le nombre de mots
    FILE* fp = fopen(fichier_mots, "r");
    if(fp == NULL){
        perror("Erreur lors de l'ouverture du fichier");
        exit(0);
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
    //printf("Mot : %s\n", mots[index]);
    // Libération du tableau de mots
    char* mot_choisi = strdup(mots[index]);
    for(int j=0; j<nbr_mots; j++){
        free(mots[j]);
    }
    return mot_choisi;
}



//===================================================================================
// Début du programme :
//===================================================================================
int main(int argc, char *argv[]){

    int vies = VIES_DEFAULT;
    fichier_mots = "programmes/mots.csv";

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
            exit(0);
        }
    }

    // Lancement du jeu :
    //===================

    //Affichage des paramètres
    printf("\n+=============================+");
    printf("\n| Lancement du jeu du pendu : |");
    if(vies == 10){ // Gère l'affichage du cadre quand le nombre de vies a deux chiffres
        printf("\n| Nombre de vies : %d         |", vies);    
    } else {
        printf("\n| Nombre de vies : %d          |", vies);
    }
    printf("\n+=============================+\n\n");

    //Capture les signaux pour lancer les programmes perd et gagne
    signalFinPartie();

    start(vies);

}