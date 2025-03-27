#include "pendu.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>




// Fonction pour initialiser les handlers
void signal_fin_partie() {
    signal(SIGUSR1, gagne);  // Capture SIGUSR1 pour la victoire
    signal(SIGUSR2, perd);   // Capture SIGUSR2 pour la défaite
}