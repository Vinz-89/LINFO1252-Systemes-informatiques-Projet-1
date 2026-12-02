#ifdef DEBUG
  #define printdebugf(...) printf(__VA_ARGS__)
#else
  #define printdebugf(...)
#endif

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include "tas.h"
#include "tatas.h"

/*
Tâche 2.2 – Mesurez la performance du verrou test-and-set :
	- Écrire un programme de test qui lance un nombre de threads N fourni en ligne de
	commande. Chaque thread effectue 32768/N sections critiques.
	- Chaque section critique a une durée qui est émulée avec une boucle « for » comme dans la
	Tâche 1.2. Il n’y a pas d’attente entre deux tentatives d’accéder à une section critique3.
	- Vous mesurez et représentez graphiquement le temps total pour les nombres de threads
	suivants: [1, 2, 4, 8, 16, 32], en respectant les mêmes consignes que pour la tâche 1.4.
*/

#define TOTAL_SC 32768 // nombre de section critiques

static volatile int lock_var = 0;
static int sc_per_thread = 0; // nmbr de section critiques par thread
static int mode = 0; // 0 = tas, 1 = tatas

static void *worker(void *arg) {
    (void)arg;
    for (int i = 0; i < sc_per_thread; i++) {
		if (mode == 0) {tas_lock(&lock_var);}
		else {tatas_lock(&lock_var);}

        for (volatile int k = 0; k < 10000; k++); // émulation d'une durée de section critique

		if(mode == 0){tas_unlock(&lock_var);}
		else{tatas_unlock(&lock_var);}
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <nombre_de_threads> <tas|tatas>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Erreur : <nombre_de_threads> doit etre > 0\n");
        return EXIT_FAILURE;
    }

	if (strcmp(argv[2], "tas") == 0) {
        mode = 0;
    } else if (strcmp(argv[2], "tatas") == 0) {
        mode = 1;
    } else {
        fprintf(stderr, "Erreur : mode <'%s'> invalide (attendu: tas ou tatas)\n", argv[2]);
        return EXIT_FAILURE;
    }

    sc_per_thread = TOTAL_SC / n;

	int ids[n];
    pthread_t *threads = malloc((size_t)n * sizeof(pthread_t));
    if (!threads) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
		ids[i] = i;
        if (pthread_create(&threads[i], NULL, worker, &ids[i]) != 0) {
            fprintf(stderr, "Erreur : pthread_create\n");
            free(threads);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

	free(threads);
    return EXIT_SUCCESS;
}
