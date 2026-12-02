#ifndef TATAS_H
#define TATAS_H

static inline int tatas_xchgl(int newval, volatile int *ptr)
{
    int oldval;

    __asm__ __volatile__(
        "xchgl %0, %1"
        : "=r"(oldval), "+m"(*ptr)
        : "0"(newval)
        : "memory"
    );

    return oldval;
}

static inline void tatas_lock(volatile int *verrou)
{
    while (1) {
        while (*verrou == 1);          // 1. Test : lecture simple dans le cache local tant que le verrou est pris
        if (tatas_xchgl(1, verrou) == 0)     // 2. Test-and-Set : tentative atomique uniquement quand le verrou semble libre
            break;
    }
}

static inline void tatas_unlock(volatile int *verrou)
{
    __asm__ __volatile__("" ::: "memory");
    *verrou = 0;
}

#endif
