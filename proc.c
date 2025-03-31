#include "pendu.h"

//============
// Les pipes :
//============

// Fonction pour créer un pipe
void creerPipe(int fd[2]) {
    if (pipe(fd) == -1) {
        perror("Erreur création pipe");
        exit(EXIT_FAILURE);
    }
}

// Fonction qui gère le pipe père
void pipePere(int *fd, pid_t p1, int vies){
    ElementsPartages *ptr_memoire = connexionMemoirePere();//liaison
    key_t cle = ftok("pendu", 65);//identification
    int id_memoire = shmget(cle, sizeof(ElementsPartages), 0666);//allocation

    ptr_memoire->erreurs_restantes = vies;

      while (ptr_memoire->erreurs_restantes > 0) {
        char lettre = recupererLettre();
        if (write(fd[1], &lettre, 1) == -1) {
            perror("[Père]Erreur écriture dans pipe");
            break;
        }
        sleep(1);
        afficherPendu(ptr_memoire);//rafraichissement affichage pendu 
        afficherEtat(ptr_memoire);//rafraichissement affichage
    
    }
    
    reset();//remise à 0
    printf("[Père]Fin du jeu\n");
    shmctl(id_memoire, IPC_RMID, NULL);//libération mémoire

    close(fd[0]);  
    shmdt(ptr_memoire);//détachement
}

// Fonction qui gère le pipe fils
void pipeFils(int *fd, int vies){
    close(fd[1]);  
    key_t cle = ftok("pendu", 65);// Identification à la mémoire partagée
    int id_memoire = shmget(cle, sizeof(ElementsPartages), 0666); // Allocation de la mémoire
    if(id_memoire == -1){
        id_memoire = creationMemoireFils(vies);
    }
    ElementsPartages * ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0); // Attachement
    char lettre;
    while(ptr_memoire->erreurs_restantes > 0){
        if(read(fd[0], &lettre, 1) <= 0){
            break;
        }
        strncat(ptr_memoire->lettres_testees, &lettre, 1);// Concaténation de la lettre aux lettres testées
        
        //Vérification de la lettre
        int lettre_correcte = 0;
        for(int i = 0; i<strlen(ptr_memoire->mot_cache); i++){
            // Lettre correcte
            if(ptr_memoire->mot_cache[i] == lettre){
                ptr_memoire->mot_trouve[i] = lettre;
                lettre_correcte ++;
                // Envoie du signal SIGUSR1 pour la victoire si le mot est trouvé
                if (strcmp(ptr_memoire->mot_trouve, ptr_memoire->mot_cache) == 0) {
                    printf("\n\nFelicitation, vous avez gagne !\nLe mot etait : %s", ptr_memoire->mot_cache);
                    kill(getppid(), SIGUSR1);
                    reset(); // Réinitialisation de la mémoire partagée
                    exit(0);
                }                
            }
        }
        // Lettre fausse, diminution d'une vie
        if(!lettre_correcte){
            ptr_memoire->erreurs_restantes--;
        }
    }

    shmctl(id_memoire, IPC_RMID, NULL); // Libération de la mémoire
    shmdt(ptr_memoire); // Détachement 
    close(fd[0]);
    // Envoie du signal SIGUSR2 pour la défaite
    kill(getppid(), SIGUSR2);
    reset(); // Réinitialisation de la mémoire partagée
    exit(0);
}


//===================
// Mémoire partagée :
//===================

// Initialisation du fichier clé de la mémoire partagée
void initFichierFtok() {
    FILE *f = fopen("programmes/pendu", "w");
    if (f) fclose(f);
}

// Création de la mémoire par le fils
int creationMemoireFils(int vies){
    key_t cle = ftok("programmes/pendu", 65);//identification
    if(cle == -1){
        perror("Erreur clé");
        exit(EXIT_FAILURE);
    }
    int id_memoire = shmget(cle, sizeof(ElementsPartages), IPC_CREAT | 0666); // Allocation de la mémoire
    if(id_memoire == -1){
        perror("[Fils]Erreur création mémoire partagée");
        exit(EXIT_FAILURE);
    }
    ElementsPartages *ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0); // Attachement
    if(ptr_memoire == (void *)-1){
        perror("[Fils]échec de l'attachement mémoire");
        exit(EXIT_FAILURE);
    }

    // Mise à jour du mot
    char* mot = choisirMot();
    char* masque = malloc(strlen(mot)+1);
    for(int i=0; i<strlen(mot); i++){ // Création du masque de tirets
        masque[i] = '-';
    }
    masque[strlen(mot)] = '\0';
    strcpy(ptr_memoire->mot_trouve, masque); // Masque de tiret à afficher
    strcpy(ptr_memoire->mot_cache, mot); // Mot caché
    ptr_memoire->erreurs_restantes = vies; // Récupération du nombre de vies
    ptr_memoire->lettres_testees[0] = '\0';

    shmdt(ptr_memoire);// Détachement 
    return id_memoire;
}

// Connexion à la mémoire par le père
ElementsPartages* connexionMemoirePere(){
    key_t cle = ftok("programmes/pendu", 65); // Identification à la mémoire partagée
    if(cle == -1){
        perror("[Père]Erreur clé");
        exit(EXIT_FAILURE);
    }
    int id_memoire;
    int tentatives = 3;
    while((id_memoire = shmget(cle, sizeof(ElementsPartages), 0666)) == -1 && tentatives > 0){ // Allocation de la mémoire
        sleep(1);
        tentatives--;
    }
    if(id_memoire == -1){
        perror("[Père] Erreur accés mémoire partagée");
        exit(EXIT_FAILURE);
    }

    ElementsPartages *ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0);// Attachement
    if(ptr_memoire == (void *)-1){
        perror("[Père]échec de l'attachement mémoire");
        exit(EXIT_FAILURE);
    }
    return ptr_memoire;
}

// Fonction pour reset la mémoire partagée
void reset(){
    key_t cle = ftok("pendu", 65);//Identification
    int id_memoire = shmget(cle, sizeof(ElementsPartages), 0666);//allocation

    ElementsPartages * ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0);

    shmctl(id_memoire, IPC_RMID, NULL);
    shmdt(ptr_memoire);
    exit(0);

};