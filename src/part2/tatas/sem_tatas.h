#ifndef SEM_TATAS_H
#define SEM_TATAS_H

#include "tatas.h"

typedef struct {
    volatile int verrou;
    int valeur;
} sem_t_prim;

static inline void sem_init_prim(sem_t_prim *s, int valeur_init)
{
    s->verrou = 0;
    s->valeur = valeur_init;
}

static inline void sem_wait_prim(sem_t_prim *s)
{
    while (1) {
        tatas_lock(&s->verrou);
        if (s->valeur > 0) {
            s->valeur--;
            tatas_unlock(&s->verrou);
            return;
        }
        tatas_unlock(&s->verrou);
		// Boucle infini d'attente active (spinlock), jusqu'à ce que la valeur du sémaphore soit supérieure à 0
    }
}

static inline void sem_post_prim(sem_t_prim *s) // incrémente la valeur du sémaphore. (Permet de signaler qu'une ressource est disponible)
{
    tatas_lock(&s->verrou);
    s->valeur++;
    tatas_unlock(&s->verrou);
}

static inline void sem_destroy_prim(sem_t_prim *s)
{
    (void)s;
}

#endif
