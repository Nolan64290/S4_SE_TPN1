#ifndef PENDU_h
#define PENDU_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <signal.h>
#include <sys/types.h>
#include <time.h>

#define VIES_DEFAULT 6
#define VIES_MAX 10
#define SHM_SIZE 1024

// Fonctions pendu.c
void afficherAide();
void afficherRegles();
void afficherNoms();
void gagne();
void perd();


// Fonctions pere.c

// Fonctions fils.c

// Fonctions proc.c

// Fonctions signals.c
void gagne();
void perd();
void signal_fin_partie();



#endif