#ifdef DEBUG
  #define TOTAL_WRITES 20   // 20 ou autre petit nombre
  #define TOTAL_READS 30    // 30 ou autre petit nombre
  #define WORK_ITERS 25     // 25 ou autre petit nombre
  #define printdebugf(...) printf(__VA_ARGS__)
#else
  #define TOTAL_WRITES 6400    // valeurs de l'énoncé
  #define TOTAL_READS 25400
  #define WORK_ITERS 10000     
  #define printdebugf(...)   
#endif

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

pthread_mutex_t mutex;
sem_t db;

int readcount = 0;    // nombre de readers
static int nb_writers;   // nombre threads écrivains
static int nb_readers;   // nombre threads lecteurs


static void *writers(void *arg){
    int id = * (int *) arg;   // récupère l'id (numéro du thread) passé via le pointeur void *

    int elem_per_thread = TOTAL_WRITES / nb_writers;
    int reste = TOTAL_WRITES % nb_writers;
    int nbr_items = elem_per_thread;
    if(id < reste){   // rajoute les éléments restants aux threads ayant le plus petit id
        nbr_items++;
    }
    for(int i = 0; i < nbr_items; i++){
        sem_wait(&db);                         // accès exclusif à la base de données
        for(int j = 0; j < WORK_ITERS; j++);     // simulation
        sem_post(&db);
    }
    return NULL;
}



static void *reader(void *arg){
    int id = * (int *) arg;   // récupère l'id (numéro du thread) passé via le pointeur void *

    int elem_per_thread = TOTAL_READS / nb_readers;
    int reste = TOTAL_READS % nb_readers;
    int nbr_items = elem_per_thread;
    if(id < reste){   // rajoute les éléments restants aux threads ayant le plus petit id
        nbr_items++;
    }
    for(int i = 0; i < nbr_items; i++){
        pthread_mutex_lock(&mutex);   // début section critique
        readcount++;
        if(readcount == 1){
            sem_wait(&db);    // arrivée du premier reader
        }
        pthread_mutex_unlock(&mutex);   

        for(int j = 0; j < WORK_ITERS; j++);   // simulation

        pthread_mutex_lock(&mutex);   // début section critique
        readcount--;
        if(readcount==0){
            sem_post(&db);    // départ du dernier reader
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}



int main(int argc, char *argv[]){
    if(argc != 3){     // car argc possède 3 éléments : argv[0] nom exécutable, argv[1] nombre de écrivains, argv[2] nombre de lecteurs
        fprintf(stderr, "argc pas correct\n");
        return EXIT_FAILURE;
    }else{
        nb_writers = atoi(argv[1]);   // atoi convertit un const char * en int
        nb_readers = atoi(argv[2]);

        if(nb_writers < 1 || nb_readers < 1){
            fprintf(stderr, "nb_writers et/ou nb_readers pas supérieur/égal à 1\n");
            return EXIT_FAILURE;
        }

        if(sem_init(&db, 0, 1) != 0){
        fprintf(stderr, "sem_init db a échoué\n");
        return EXIT_FAILURE;
        }
        if(pthread_mutex_init(&mutex, NULL) != 0){
            fprintf(stderr, "mutex pas égal 0 donc échec\n");
            return EXIT_FAILURE;
        }

        
        pthread_t *writer_threads = malloc(nb_writers * sizeof(pthread_t));
        int *writer_ids = malloc(nb_writers * sizeof(int));   // tab de int qui stocke chaque thread écrivains
        pthread_t *reader_threads = malloc(nb_readers * sizeof(pthread_t));
        int *reader_ids = malloc(nb_readers * sizeof(int));   // tab de int qui stocke chaque thread lecteurs

        if (!writer_threads || !writer_ids || !reader_threads || !reader_ids){
            fprintf(stderr, "problème de malloc\n");
        return EXIT_FAILURE;
    }

        for(int i = 0; i < nb_writers; i++){   // initialise les écrivains
            writer_ids[i] = i;
        }
        for(int i = 0; i < nb_readers; i++){   // initialise les lecteurs
            reader_ids[i] = i;
        }

        for(int i = 0; i < nb_writers; i++){
            if (pthread_create(&writer_threads[i], NULL, writers, &writer_ids[i]) != 0) {
                fprintf(stderr, "Erreur pthread_create écrivain.\n");
                return EXIT_FAILURE;
            }
        }
        for(int i = 0; i < nb_readers; i++){
            if (pthread_create(&reader_threads[i], NULL, reader, &reader_ids[i]) != 0) {
                fprintf(stderr, "Erreur pthread_create lecteur.\n");
                return EXIT_FAILURE;
            }
        }

        for (int i = 0; i < nb_writers; i++){     // on refait deux boucles car pthread_join est une fct bloquante
            pthread_join(writer_threads[i], NULL);
        }
        for (int i = 0; i < nb_readers; i++) {
            pthread_join(reader_threads[i], NULL);
        }

        pthread_mutex_destroy(&mutex);
        sem_destroy(&db);
        free(writer_threads);
        free(writer_ids);
        free(reader_threads);
        free(reader_ids);
        return EXIT_SUCCESS;
    }
}