#include "pendu.h"

// Fonctions d'affichage des options :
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
    printf("Regles du jeu :\n");
    printf("   1. Le joueur doit deviner un mot en proposant des lettres.\n");
    printf("   2. A chaque erreur, une partie du pendu apparait.\n");
    printf("   3. Si vous arrivez a trouver le mot, vous avez gagne.\n");
    printf("   4. Si vous arrivez au bout du pendu, c'est perdu...\n");
    printf("\n   Bonne chance !!  ;-)\n");
    exit(0);
}
void afficherNoms() {
    printf("Projet realise par :\n   - Etudiant 1 : CASENAVE Victor\n   - Etudiant 2 : CASTERAN Nolan\n");
    exit(0);
}

// Fonction pour lancer l'exécutable gagne ou perd
void signalFinPartie() {
    signal(SIGUSR1, gagne);
    signal(SIGUSR2, perd);
}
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

// Fonction pour lancer les processus de jeu
int start(int vies){
    initFichierFtok();
    int fd[2]; 
    creerPipe(fd);
    pid_t p1 = fork();
    switch(p1){
        // Gestion erreur
        case -1 :
            fprintf(stderr, "echec du fork \n");
            perror("fork");
            exit(-1);
        // Fils 
        case 0 :
            pipeFils(fd, vies);
            printf("\n\n%d\n\n", getpid());
            exit(0);
        // Père
        default : 
            pipePere(fd, p1, vies);
            waitpid(p1, NULL, 0);
    }
    return 0;
}

// Fonction pour récuperer une lettre
char recupererLettre(){
    signal(SIGINT, reset);
    char lettre;
    printf("Entrer une lettre : ");
    scanf("%c", &lettre);
    while (getchar() != '\n');// Abstraction de la touche entrée (/n)
    return lettre;
}

// Fonction d'affichage de l'état du jeu
void afficherEtat(ElementsPartages *ptr_memoire){
    printf("\nMot actuel         : %s\n", ptr_memoire->mot_trouve);
    printf("Erreurs restantes  : %d\n", ptr_memoire->erreurs_restantes);
    printf("Lettres testees    : %s\n", ptr_memoire->lettres_testees);
    printf("==============================\n");
}

// Fonction d'affichage du pendu
void afficherPendu(ElementsPartages *ptr_memoire){
    printf("\n==============================\n\n");
    switch(ptr_memoire->erreurs_restantes){
        case 0:
            printf( "     +-------+    \n"
                    "     |/      |    \n"
                    "     |       o    \n"
                    "     |      /|\\  \n"// 0 vies
                    "     |      / \\  \n"
                    "   __+______      \n"
                    "   v       v      \n");
            break;
        case 1:
            printf( "     +-------+    \n"
                    "     |/      |    \n"
                    "     |       o    \n"
                    "     |      /|\\  \n"// 1 vies
                    "     |      /     \n"
                    "   __+______      \n"
                    "   v       v      \n");
            break;
        case 2:
            printf( "     +-------+   \n"
                    "     |/      |   \n"
                    "     |       o   \n"
                    "     |      /|\\ \n"// 2 vies
                    "     |           \n"
                    "   __+______     \n"
                    "   v       v     \n");
            break;
        case 3:
            printf( "     +-------+ \n"
                    "     |/      | \n"
                    "     |       o \n"
                    "     |      /| \n"// 3 vies
                    "     |         \n"
                    "   __+______   \n"
                    "   v       v   \n");
            break;
        case 4:
            printf( "     +-------+ \n"
                    "     |/      | \n"
                    "     |       o \n"
                    "     |         \n"// 4 vies
                    "     |         \n"
                    "   __+______   \n"
                    "   v       v   \n");
            break;
        case 5:
            printf( "     +-------+ \n"
                    "     |/      | \n"
                    "     |         \n"
                    "     |         \n"// 5 vies
                    "     |         \n"
                    "   __+______   \n"
                    "   v       v   \n");
            break;
        case 6:
            printf( "     +-------+ \n"
                    "     |/        \n"
                    "     |         \n"
                    "     |         \n"// 6 vies
                    "     |         \n"
                    "   __+______   \n"
                    "   v       v   \n");
            break;
        case 7:
            printf( "     +         \n"
                    "     |/        \n"
                    "     |         \n"
                    "     |         \n"// 7 vies
                    "     |         \n"
                    "   __+______   \n"
                    "   v       v   \n");
            break;
        case 8:
            printf( "     +        \n"
                    "     |        \n"
                    "     |        \n"
                    "     |        \n"// 8 vies
                    "     |        \n"
                    "   __+______  \n"
                    "   v       v  \n");
            break;
        case 9:
            printf( "             \n"
                    "             \n"
                    "             \n"
                    "             \n"// 9 vies
                    "             \n"
                    "   ________  \n"
                    "   v      v  \n");
            break;
        case 10:
            printf( "             \n"
                    "             \n"
                    "             \n"// 10 vies
                    "             \n"
                    "             \n"
                    "   v      v  \n");
            break;
    }
}