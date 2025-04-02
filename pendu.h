#ifndef PENDU_h
#define PENDU_h

// Includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <errno.h>

// Définitions globales
#define VIES_DEFAULT 6
#define VIES_MAX 10
#define SHM_SIZE 1024
#define MAX_WORD 5
#define MAX_LENGTH 50
#define FTOK_PATH "programmes/pendu"

// Définition de la taille de la mémoire partagé
#define MAX_L_MOT 50
#define MAX_ESSAI 10

// Structure des éléments de la mémoire partagée
typedef struct {
    char mot_choisi[MAX_L_MOT];
    char mot_cache[MAX_L_MOT];  
    int erreurs_restantes;
    char lettres_testees[MAX_ESSAI];
    char mot_trouve[MAX_L_MOT];
} ElementsPartages;


// Fonction de "pendu.c"
char* choisirMot();

// Fonctions de "fonction.c"
void afficherAide();
void afficherRegles();
void afficherNoms();
void signalFinPartie();
void gagne();
void perd();
int start(int vies);
char recupererLettre();
void afficherEtat(ElementsPartages *ptr_memoire);
void afficherPendu(ElementsPartages *ptr_memoire);

// Fonctions de "proc.c"
void creerPipe(int fd[2]);
void pipePere(int *fd, pid_t p1, int vies);
void pipeFils(int *fd, int vies);
void initFichierFtok();
int creationMemoireFils(int vies);
ElementsPartages* connexionMemoirePere();
void reset();

// Fonction waitpid
pid_t waitpid(int pid, int *pstatus, int options);


#endif