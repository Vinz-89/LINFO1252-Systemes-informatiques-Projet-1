#ifdef DEBUG
  #define printdebugf(...) printf(__VA_ARGS__)
#else
  #define printdebugf(...)
#endif


#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include "tas.h"

/*
Tâche 2.2 – Mesurez la performance du verrou test-and-set :
	- Écrire un programme de test qui lance un nombre de threads N fourni en ligne de
	commande. Chaque thread effectue 32768/N sections critiques.
	- Chaque section critique a une durée qui est émulée avec une boucle « for » comme dans la
	Tâche 1.2. Il n’y a pas d’attente entre deux tentatives d’accéder à une section critique3.
	- Vous mesurez et représentez graphiquement le temps total pour les nombres de threads
	suivants: [1, 2, 4, 8, 16, 32], en respectant les mêmes consignes que pour la tâche 1.4.
*/

#define TOTAL_SC 32768
#define NB_CYCLES 10000


static volatile int lock_var = 0;
static int nb_cs_per_thread = 0;


static void *worker(void *arg) {
    (void)arg;
    for (int i = 0; i < nb_cs_per_thread; i++) {
        lock(&lock_var);
        for (volatile int k = 0; k < NB_CYCLES; k++); // émulation de la durée dans la section critique
        unlock(&lock_var);
    }
    return NULL;
}

static double elapsed_sec(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) * 1e-9;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printdebugf("Usage: %s <nombre_de_philosophes>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = atoi(argv[1]);
    if (n <= 0) {
        printdebugf("Erreur : <nombre_de_philosophes> doit etre > 0\n");
        return EXIT_FAILURE;
    }

    nb_cs_per_thread = TOTAL_SC / n;
    pthread_t *threads = malloc((size_t)n * sizeof(pthread_t));
    if (!threads) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    for (int i = 0; i < n; i++) {
        if (pthread_create(&threads[i], NULL, worker, NULL) != 0) {
            printdebugf("Erreur : pthread_create\n");
            free(threads);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &t1);
    free(threads);

    printf("%.6f\n", elapsed_sec(t0, t1)); // affiche le temps mesuré (utiliser pour le script shell)
    return EXIT_SUCCESS;
}
