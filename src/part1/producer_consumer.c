#ifdef DEBUG
  #define TOTAL_ITEMS 20    // 20 ou autre petit nombre > BUFFER_SIZE (8) pour lire facilement la trace
  #define printdebugf(...) printf(__VA_ARGS__)
#else
  #define TOTAL_ITEMS 131072    // 131072 car énoncé
  #define printdebugf(...)
#endif

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
#define WORK_ITERS 10000


static int buffer[BUFFER_SIZE];
static int in = 0;    // indice de la prochaine case libre où le producteur va écrire
static int out = 0;   // indice de la prochaine case pleine où le consommateur va lire

static int nb_prod;   // nombre threads producteurs
static int nb_cons;   // // nombre threads consommateurs

static pthread_mutex_t mutex;   // verrou d'exclusion mutuelle
static sem_t empty;   // nombre de places libres
static sem_t full;    //nombre d'éléments prêts à être consommés



static void *producteur(void *arg){
    int id = * (int *) arg;   // récupère l'id (numéro du thread) passé via le pointeur void *

    int elem_per_thread = TOTAL_ITEMS / nb_prod;
    int reste = TOTAL_ITEMS % nb_prod;
    int nbr_items = elem_per_thread;
    if(id < reste){   // rajoute les éléments restants aux threads ayant le plus petit id
        nbr_items++;
    }
}




static void *consommateur(void *arg){

}




int main(int argc, char *argv[]){
    if(argc != 3){     // car argc possède 3 éléments : argv[0] nom exécutable, argv[1] nombre de producteurs, argv[2] nombre de consommateurs
        fprintf(stderr, "argc pas correct");
        return EXIT_FAILURE;
    }else{
        nb_prod = atoi(argv[1]);   // atoi convertit un const char * en int
        nb_cons = atoi(argv[2]);

        if(nb_prod < 1 || nb_cons < 1){
            fprintf(stderr, "nb_prod et/ou nb_cons pas supérieur/égal à 1");
            return EXIT_FAILURE;
        }

        sem_init(&empty, 0, BUFFER_SIZE);  // buffer vide
        sem_init(&full, 0, 0);             // buffer vide
        int mutx = pthread_mutex_init(&mutex, NULL);
        if(mutx != 0){
            fprintf(stderr, "mutex pas égal 0 donc échec");
            return EXIT_FAILURE;
        }
        pthread_t *prod_threads = malloc(nb_prod * sizeof(pthread_t));
        int *prod_ids = malloc(nb_prod * sizeof(int));   // tab de int qui stocke chaque thread producteur
        pthread_t *cons_threads = malloc(nb_cons * sizeof(pthread_t));
        int *cons_ids = malloc(nb_cons * sizeof(int));   // tab de int qui stocke chaque thread consommateur

        if (!prod_threads || !prod_ids || !cons_threads || !cons_ids){
            fprintf(stderr, "problème de malloc");
            return EXIT_FAILURE;
        }

        for(int i = 0;i < nb_prod;i++){
            prod_ids[i] = i;
        }
        for(int i = 0;i < nb_cons;i++){
            cons_ids[i] = i;
        }

    }


}