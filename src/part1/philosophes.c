#ifdef DEBUG
  #define NB_CYCLES 3
  #define printdebugf(...) printf(__VA_ARGS__)
#else
  #define NB_CYCLES 1000000
  #define printdebugf(...)
#endif

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

static int N;
static sem_t *fork;   // liste des forks (N forks pour N philosophes)

static void *philosophe(void *arg)
{
    int id = *(int *)arg;
    int left_fork = id;
    int right_fork = (id + 1) % N;

    /* On commence par la forchette avec l'id la plus petit pour éviter interblocage (deadlock) */
    int first = left_fork < right_fork ? left_fork : right_fork;
    int second = left_fork < right_fork ? right_fork : left_fork;

    for (int i = 0; i < NB_CYCLES; i++) {
        /* penser : rien a faire */
		printdebugf("Philosophe %d pense..\n", id);

		printdebugf("Philosophe %d essaie de prendre la fourchette %d\n", id, first);
        sem_wait(&fork[first]);
		printdebugf("Philosophe %d a pris la fourchette %d\n", id, first);
		printdebugf("Philosophe %d essaie de prendre la fourchette %d\n", id, second);
        sem_wait(&fork[second]);
		printdebugf("Philosophe %d a pris la fourchette %d\n", id, second);

        /* manger : rien a faire */
		printdebugf("Philosophe %d mange avec les fourchettes %d et %d\n", id, first, second);

        sem_post(&fork[second]);
        sem_post(&fork[first]);
		printdebugf("Philosophe %d a reposé les fourchettes %d et %d\n", id, first, second);
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printdebugf("Usage : %s <nombre_de_philosophes>\n", argv[0]);
        return EXIT_FAILURE;
    }
    N = atoi(argv[1]);
    if (N < 2) {
        printdebugf("Erreur : <nombre_de_philosophes> doit etre >= 2\n");
        return EXIT_FAILURE;
    }

    pthread_t *philosophes = malloc(N * sizeof(pthread_t));
	int ids[N];
    fork = malloc(N * sizeof(sem_t));
    if (!philosophes || !fork) {
		perror("malloc");
        return EXIT_FAILURE;
    }

	printdebugf("Nombre de philosophes : %d\n", N);

	for (int i = 0; i < N; i++)
		sem_init(&fork[i], 0, 1);   /* 1 = fork libre */

    for (int i = 0; i < N; i++) {
		ids[i] = i;
        if (pthread_create(&philosophes[i], NULL, philosophe, &ids[i]) != 0) {
			printdebugf("Erreur : pthread_create\n");
            return EXIT_FAILURE;
        }
    }

	//attente de la fin de tous les threads
    for (int i = 0; i < N; i++)
        pthread_join(philosophes[i], NULL);
	//destruction des sémaphores
    for (int i = 0; i < N; i++)
        sem_destroy(&fork[i]);

    free(philosophes);
    free(fork);
    return EXIT_SUCCESS;
}
