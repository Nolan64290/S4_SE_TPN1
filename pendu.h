#ifndef PENDU_h
#define PENDU_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <signal.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <errno.h>

#define VIES_DEFAULT 6
#define VIES_MAX 10
#define SHM_SIZE 1024
#define MAX_WORD 5
#define MAX_LENGTH 50

//define de la structure mémoire partagé
#define MAX_L_MOT 50
#define MAX_ESSAI 10

// Fonctions pendu.c
void afficherAide();
void afficherRegles();
void afficherNoms();
char* choisir_mot();
void gagne();
void perd();

//structure des éléments de la mémoire partagée
typedef struct {
    char mot_choisi[MAX_L_MOT];
    char mot_cache[MAX_L_MOT];  
    int erreurs_restantes;
    char lettres_testees[MAX_ESSAI];
    char mot_trouve[MAX_L_MOT];
} ElementsPartages;

// Fonctions proc.c
pid_t waitpid(int pid, int *pstatus, int options);
int creer_Processus();
int lancer_Processus();
int gestion_Processus(pid_t p1, int fd[2]);
void creer_Pipe(int fd[2]);
int recup_lettre();
void afficher_Etat(ElementsPartages *ptr_memoire);
void pipe_Fils(int *fd);
void pipe_Pere(int *fd, pid_t p1);
int creation_Memoire_Fils();
ElementsPartages* connexion_Memoire_Pere();
int start();
void reset();


// Fonctions signals.c
void gagne();
void perd();
void signal_fin_partie();



#endif