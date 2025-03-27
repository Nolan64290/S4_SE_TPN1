#include "pendu.h"

//creer

int creer_Processus(){
    return fork(); 
}

int lancer_Processus(){
    int fd[2]; 
    creer_Pipe(fd);
    pid_t p1 = creer_Processus();
    return gestion_Processus(p1, fd);
}

int gestion_Processus(pid_t p1, int fd[2]){
    switch(p1){
        //gestion erreur
        case -1 :
            fprintf(stderr, "echec du fork \n");
            perror("fork");
            exit(-1);
        //fils 
        case 0 :
            pipe_Fils(fd);
            exit(0);
        //père
        default : 
            pipe_Pere(fd, p1);
            waitpid(p1, NULL, 0);
    }
    return 0;
}

void creer_Pipe(int fd[2]) {
    if (pipe(fd) == -1) {
        perror("Erreur création pipe");
        exit(EXIT_FAILURE);
    }
}

// interaction interface

int recup_lettre(){
    signal(SIGINT, reset);
    char lettre;
    printf("Entrer une lettre : ");
    scanf("%c", &lettre);
    while (getchar() != '\n');//abstraction de la touche entrée (/n)
    return lettre;
}

void afficher_Etat(ElementsPartages *ptr_memoire){
    printf("Mot actuel     : %s\n", ptr_memoire->mot_trouve);
    printf("Erreurs rest.  : %d\n", ptr_memoire->erreurs_restantes);
    printf("Lettres testées: %s\n", ptr_memoire->lettres_testees);
    printf("==============================\n");
}



void reset(){
    key_t cle = ftok("pendu", 65);//Identification
    int id_memoire = shmget(cle, sizeof(ElementsPartages), 0666);//allocation
    if(id_memoire == -1){
        id_memoire = creation_Memoire_Fils();
    }

    ElementsPartages * ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0);

    shmctl(id_memoire, IPC_RMID, NULL);
    shmdt(ptr_memoire);
    exit(0);

};
//Gestions fichiers

//fichier clé mémoire partagé
void init_Fichier_Ftok() {
    FILE *f = fopen("pendu", "w");
    if (f) fclose(f);
}



//pipe

void pipe_Fils(int *fd){
    //Fermer écriture 
    close(fd[1]);  

    key_t cle = ftok("pendu", 65);//Identification
    int id_memoire = shmget(cle, sizeof(ElementsPartages), 0666);//allocation
    if(id_memoire == -1){
        id_memoire = creation_Memoire_Fils();
    }

    ElementsPartages * ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0);//attachement

    char lettre;
    while(ptr_memoire->erreurs_restantes > 0){
        if(read(fd[0], &lettre, 1) <= 0){//gestion erreurs
            break;
        }

        strncat(ptr_memoire->lettres_testees, &lettre, 1);//On concataine

        //Gestion lettre
        int lettre_correcte = 0;
        for(int i = 0; i<strlen(ptr_memoire->mot_cache); i++){
            if(ptr_memoire->mot_cache[i] == lettre){
                ptr_memoire->mot_trouve[i] = lettre;
                lettre_correcte = 1;
            }
            if(strcmp(ptr_memoire->mot_cache, ptr_memoire-> mot_trouve)==0){
                kill(SIGUSR1, getpid());
            }
            signal(SIGUSR1, gagne);
        }

        if(!lettre_correcte){
            ptr_memoire->erreurs_restantes--;
        }
    }

    printf("[Fils]Fin du jeu\n");
    shmdt(ptr_memoire);//détachement 
    close(fd[0]);  
    exit(0);
}

void pipe_Pere(int *fd, pid_t p1){
    ElementsPartages *ptr_memoire = connexion_Memoire_Pere();//liaison
    key_t cle = ftok("pendu", 65);//identification
    int id_memoire = shmget(cle, sizeof(ElementsPartages), 0666);//allocation

      while (ptr_memoire->erreurs_restantes > 0) {
        char lettre = recup_lettre();
        if (write(fd[1], &lettre, 1) == -1) {
            perror("[Père]Erreur écriture dans pipe");
            break;
        }
        sleep(1);
        afficher_Etat(ptr_memoire);//rafraichissment affichage
    
    }
    
    reset();//remise à 0
    printf("[Père]Fin du jeu\n");
    shmctl(id_memoire, IPC_RMID, NULL);//libération mémoire

    close(fd[0]);  
    shmdt(ptr_memoire);//détachement
}


//mémoire partagée 

int creation_Memoire_Fils(){
    key_t cle = ftok("pendu", 65);//identification
    if(cle == -1){
        perror("Erreur clé");
        exit(EXIT_FAILURE);
    }

    int id_memoire = shmget(cle, sizeof(ElementsPartages), IPC_CREAT | 0666);//allocation
    if(id_memoire == -1){
        perror("[Fils]Erreur création mémoire partagée");
        exit(EXIT_FAILURE);
    }

    ElementsPartages *ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0); //attachement
    if(ptr_memoire == (void *)-1){
        perror("[Fils]échec de l'attachement mémoire");
        exit(EXIT_FAILURE);
    }

    //MAJ
    char* mot = choisir_mot();
    char* masque = malloc(strlen(mot)+1);
    for(int i=0; i<strlen(mot); i++){
        masque[i] = '-';
    }
    masque[strlen(mot)] = '\0';
    strcpy(ptr_memoire->mot_trouve, masque);// Masque de tiret à afficher
    strcpy(ptr_memoire->mot_cache, mot);// Mot caché
    ptr_memoire->erreurs_restantes = VIES_DEFAULT;
    ptr_memoire->lettres_testees[0] = '\0';

    shmdt(ptr_memoire);//détachement 
    return id_memoire;
}

ElementsPartages* connexion_Memoire_Pere(){
    key_t cle = ftok("pendu", 65);//Identification
    if(cle == -1){
        perror("[Père]Erreur clé");
        exit(EXIT_FAILURE);
    }

    int id_memoire;
    int tentatives = 3;
    while((id_memoire = shmget(cle, sizeof(ElementsPartages), 0666)) == -1 && tentatives > 0){//allocation
        sleep(1);
        tentatives--;
    }

    if(id_memoire == -1){
        perror("[Père] Erreur accés mémoire partagée");
        exit(EXIT_FAILURE);
    }

    ElementsPartages *ptr_memoire = (ElementsPartages *)shmat(id_memoire, NULL, 0);//attachement
    if(ptr_memoire == (void *)-1){
        perror("[Père]échec de l'attachement mémoire");
        exit(EXIT_FAILURE);
    }

    return ptr_memoire;
}


int start(){
    init_Fichier_Ftok();
    return lancer_Processus();
}