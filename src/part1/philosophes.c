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
#include <semaphore.h>

/*
Tâche 1.1 – Coder le problème des philosophes :
	- Le nombre de philosophes N est un paramètre obtenu à partir de la ligne de commande ;
	- Chaque philosophe effectue 1,000,000 cycles penser/manger ;
	- On n’utilise pas d’attente dans les phases manger et penser (ces actions sont immédiates)
		pour mettre en avant le coût des opérations de synchronisation.

*/

/*
Todo: pour s'assurer que tous les thread part en même temps, peut être utiliser une barrier (pthread_barrier_wait)?
Pas vraiment utile pour l'exo
*/

static int N; // nombre de philosophes
static sem_t *forks;   // liste des forks (N forks pour N philosophes)

static void *philosophe(void *arg){
    int id = *(int *)arg;
    int left_fork = id;
    int right_fork = (id + 1) % N;

    /* On commence par la fork avec l'id la plus petit pour éviter interblocage (deadlock) */
    int first = left_fork < right_fork ? left_fork : right_fork;
    int second = left_fork < right_fork ? right_fork : left_fork;

    for (int i = 0; i < NB_CYCLES; i++) {
        /* penser : skip */
		printdebugf("Philosophe %d pense..\n", id);

		/* prendre les fourchettes */
		printdebugf("Philosophe %d essaie de prendre la fourchette %d\n", id, first);
        sem_wait(&forks[first]);
		printdebugf("Philosophe %d a pris la fourchette %d\n", id, first);
		printdebugf("Philosophe %d essaie de prendre la fourchette %d\n", id, second);
        sem_wait(&forks[second]);
		printdebugf("Philosophe %d a pris la fourchette %d\n", id, second);

        /* manger : skip */
		printdebugf("Philosophe %d mange avec les fourchettes %d et %d\n", id, first, second);

		/* Repose les fourchettes */
        sem_post(&forks[second]);
        sem_post(&forks[first]);
		printdebugf("Philosophe %d a reposé les fourchettes %d et %d\t[X]\n", id, first, second);
		// print de l'état de la table pour debug
    }
    return NULL;
}

int main(int argc, char *argv[]){
    if (argc != 2) {
        printdebugf("Usage : %s <nombre_de_philosophes>\n", argv[0]);
        return EXIT_FAILURE;
    }
    N = atoi(argv[1]);
    if (N < 2) {
        printdebugf("Erreur : <nombre_de_philosophes> doit etre >= 2\n");
        return EXIT_FAILURE;
    }

    pthread_t *philosophes = malloc((size_t)N * sizeof(pthread_t));
	int ids[N];
    forks = malloc((size_t)N * sizeof(sem_t));
    if (!philosophes || !forks) {
		free(philosophes);
		free(forks);
		perror("malloc");
        return EXIT_FAILURE;
    }

	printdebugf("Nombre de philosophes : %d\n", N);

	for (int i = 0; i < N; i++)
		sem_init(&forks[i], 0, 1);   // 1 = Fork libre

    for (int i = 0; i < N; i++) {
		ids[i] = i;
		printdebugf("[Philosophe %d Creation]\n", ids[i]);
        if (pthread_create(&philosophes[i], NULL, philosophe, &ids[i]) != 0) {
			printdebugf("Erreur : pthread_create\n");
            free(philosophes);
			free(forks);
			return EXIT_FAILURE;
        }
		printdebugf("[Philosophe %d Created]\n", ids[i]);
    }

	/* Clean up*/
    for (int i = 0; i < N; i++)
        pthread_join(philosophes[i], NULL);
    for (int i = 0; i < N; i++)
        sem_destroy(&forks[i]);

    free(philosophes);
    free(forks);
    return EXIT_SUCCESS;
}
