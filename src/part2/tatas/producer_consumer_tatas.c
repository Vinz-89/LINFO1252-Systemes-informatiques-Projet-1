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
#include "tatas.h"
#include "sem_tatas.h"

#define BUFFER_SIZE 8
#define WORK_ITERS 10000


static int buffer[BUFFER_SIZE];
static int in = 0;    // indice de la prochaine case libre où le producteur va écrire
static int out = 0;   // indice de la prochaine case pleine où le consommateur va lire

static int nb_prod;   // nombre threads producteurs
static int nb_cons;   // // nombre threads consommateurs

static volatile int mutex;   // verrou d'exclusion mutuelle TAS (0 = libre, 1 = pris)
static sem_t_prim empty;   // nombre de places libres
static sem_t_prim full;    //nombre d'éléments prêts à être consommés



static void *producteur(void *arg){
    int id = * (int *) arg;   // récupère l'id (numéro du thread) passé via le pointeur void *

    int elem_per_thread = TOTAL_ITEMS / nb_prod;
    int reste = TOTAL_ITEMS % nb_prod;
    int nbr_items = elem_per_thread;
    if(id < reste){   // rajoute les éléments restants aux threads ayant le plus petit id
        nbr_items++;
    }
    for(int i = 0;i < nbr_items;i++){
        for(int j = 0;j < WORK_ITERS;j++);   // le simulateur utilisant la ressource CPU
        sem_wait_prim(&empty);   // attente d'une place libre

        tatas_lock(&mutex);
        buffer[in] = id;
        in = (in+1) % BUFFER_SIZE;   // divise par BUFFER_SIZE pour revenir à 0 (car cases de 0 à 7)
        tatas_unlock(&mutex);

        sem_post_prim(&full);    // une place remplie en plus
    }
    return NULL;
}




static void *consommateur(void *arg){
    int id = * (int *) arg;   // récupère l'id (numéro du thread) passé via le pointeur void *

    int elem_per_thread = TOTAL_ITEMS / nb_cons;
    int reste = TOTAL_ITEMS % nb_cons;
    int nbr_items = elem_per_thread;
    if(id < reste){   // rajoute les éléments restants aux threads ayant le plus petit id
        nbr_items++;
    }
    for(int i = 0;i < nbr_items;i++){
        sem_wait_prim(&full);    // attente d'une place remplie

        tatas_lock(&mutex);
        int elem = buffer[out];
        printdebugf("le consommateur %d a lu %d\n",id,elem);
        (void)elem;  // évite juste le warning car elem pas utilisé
        out = (out+1) % BUFFER_SIZE;   // divise par BUFFER_SIZE pour revenir à 0 (car cases de 0 à 7)
        tatas_unlock(&mutex);

        sem_post_prim(&empty);    // une place libre en plus

        for(int j = 0;j < WORK_ITERS;j++);   // le simulateur utilisant la ressource CPU
    }
    return NULL;
}




int main(int argc, char *argv[]){
    if(argc != 3){     // car argc possède 3 éléments : argv[0] nom exécutable, argv[1] nombre de producteurs, argv[2] nombre de consommateurs
        fprintf(stderr, "argc pas correct\n");
        return EXIT_FAILURE;
    }else{
        nb_prod = atoi(argv[1]);   // atoi convertit un const char * en int
        nb_cons = atoi(argv[2]);

        if(nb_prod < 1 || nb_cons < 1){
            fprintf(stderr, "nb_prod et/ou nb_cons pas supérieur/égal à 1\n");
            return EXIT_FAILURE;
        }

        sem_init_prim(&empty, BUFFER_SIZE);  // buffer vide
        sem_init_prim(&full, 0);             // buffer vide
        mutex = 0;

        pthread_t *prod_threads = malloc(nb_prod * sizeof(pthread_t));
        int *prod_ids = malloc(nb_prod * sizeof(int));   // tab de int qui stocke chaque thread producteur
        pthread_t *cons_threads = malloc(nb_cons * sizeof(pthread_t));
        int *cons_ids = malloc(nb_cons * sizeof(int));   // tab de int qui stocke chaque thread consommateur

        if (!prod_threads || !prod_ids || !cons_threads || !cons_ids){
            fprintf(stderr, "problème de malloc\n");
            return EXIT_FAILURE;
        }

        for(int i = 0;i < nb_prod;i++){   // initialise les producteurs
            prod_ids[i] = i;
        }
        for(int i = 0;i < nb_cons;i++){   // initialise les consommateurs
            cons_ids[i] = i;
        }

        for(int i = 0;i < nb_prod;i++){
            if (pthread_create(&prod_threads[i], NULL, producteur, &prod_ids[i]) != 0) {
                fprintf(stderr, "Erreur pthread_create producteur.\n");
                return EXIT_FAILURE;
            }
        }
        for(int i = 0;i < nb_cons;i++){
            if (pthread_create(&cons_threads[i], NULL, consommateur, &cons_ids[i]) != 0) {
                fprintf(stderr, "Erreur pthread_create consommateur.\n");
                return EXIT_FAILURE;
            }
        }

        for (int i = 0; i < nb_prod; i++){     // on refait deux boucles car pthread_join est une fct bloquante
            pthread_join(prod_threads[i], NULL);
        }
        for (int i = 0; i < nb_cons; i++) {
            pthread_join(cons_threads[i],NULL);
        }

        sem_destroy_prim(&empty);
        sem_destroy_prim(&full);
        free(prod_threads);
        free(prod_ids);
        free(cons_threads);
        free(cons_ids);
        return EXIT_SUCCESS;
    }
}
