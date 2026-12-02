#ifdef DEBUG
  #define NB_CYCLES 10
  #define printdebugf(...) printf(__VA_ARGS__)
#else
  #define NB_CYCLES 1000000
  #define printdebugf(...)
#endif

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "tatas.h"

static int N; // nombre de philosophes
static volatile int *forks;   // liste des forks (N forks pour N philosophes)

static void *philosophe(void *arg)
{
    int id = *(int *)arg;
    int left_fork = id;
    int right_fork = (id + 1) % N;

    /* On commence par la fork avec l'id la plus petite pour éviter interblocage (deadlock) */
    int first = left_fork < right_fork ? left_fork : right_fork;
    int second = left_fork < right_fork ? right_fork : left_fork;

    for (int i = 0; i < NB_CYCLES; i++) {
        /* penser : skip */
        printdebugf("Philosophe %d pense..\n", id);

        /* prendre les fourchettes */
        printdebugf("Philosophe %d essaie de prendre la fourchette %d\n", id, first);
        tatas_lock(&forks[first]);
        printdebugf("Philosophe %d a pris la fourchette %d\n", id, first);
        printdebugf("Philosophe %d essaie de prendre la fourchette %d\n", id, second);
        tatas_lock(&forks[second]);
        printdebugf("Philosophe %d a pris la fourchette %d\n", id, second);

        /* manger : skip */
        printdebugf("Philosophe %d mange avec les fourchettes %d et %d\n", id, first, second);

        /* Repose les fourchettes */
        tatas_unlock(&forks[second]);
        tatas_unlock(&forks[first]);
        printdebugf("Philosophe %d a reposé les fourchettes %d et %d\t[X]\n", id, first, second);
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage : %s <nombre_de_philosophes>\n", argv[0]);
        return EXIT_FAILURE;
    }
    N = atoi(argv[1]);
    if (N < 2) {
        fprintf(stderr, "Erreur : <nombre_de_philosophes> doit etre >= 2\n");
        return EXIT_FAILURE;
    }

    pthread_t *philosophes = malloc(N * sizeof(pthread_t));
    int ids[N];
    forks = malloc(N * sizeof(int));
    if (!philosophes || !forks) {
		free(philosophes);
		free(forks);
        perror("malloc");
        return EXIT_FAILURE;
    }

    printdebugf("Nombre de philosophes : %d\n", N);

    for (int i = 0; i < N; i++)
        forks[i] = 0;   // 0 = Fork libre, 1 = Fork verrouillé

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        printdebugf("[Philosophe %d Creation]\n", ids[i]);
        if (pthread_create(&philosophes[i], NULL, philosophe, &ids[i]) != 0) {
            fprintf(stderr, "Erreur : pthread_create\n");
			free(philosophes);
            free(forks);
            return EXIT_FAILURE;
        }
        printdebugf("[Philosophe %d Created]\n", ids[i]);
    }

    /* Clean up */
    for (int i = 0; i < N; i++)
        pthread_join(philosophes[i], NULL);
    //for (int i = 0; i < N; i++)
    //    sem_destroy(&fork[i]);

    free(philosophes);
    free(forks);
    return EXIT_SUCCESS;
}
