/*
Tâche 2.1 – Mettre en œuvre un verrou par attente active utilisant l’opération atomique xchg, sur
			le modèle de l’algorithme test-and-set vu en cours :
	- Votre verrou présentera une interface lock() et unlock() permettant de protéger
		l’accès par les threads à leurs sections critiques ;
	- La mise en œuvre doit utiliser de l’assembleur « inline » dans votre programme C. Vous
		étudierez la documentation suivante pour savoir comment faire, en complément des
		exemples présentés dans le syllabus :
		http://cristal.univ-lille.fr/~marquet/ens/ctx/doc/l-ia.html


deux fonctions, lock() et unlock()
le verrou est un simple entier (0 = libre, 1 = pris)
Il faut lire et écrire cette valeur de façon atomique !!!
Sinon 2 threads peuvent lire la valeur 0 et penser en même temps qu'il peuvent l'utiliser!!!!
Il faut donc utiliser l'instruction xchg (x86)

> CM 08 p38
*/

#ifndef TAS_H
#define TAS_H

/* permet de faire un échange atomique entre une variable et un registre
xchgl %eax, (var)
=>
movl (var), %ebx	(sauvegarde)
movl %eax, (var)	(override var=%eax)
movl %ebx, %eax		(override %eax=ancienne valeur de var)

retourne l'ancienne valeur de la variable (var) dans le registre %eax
Todo: vérifier la différence entre xchgl et xchg
*/
static inline int tas_xchgl(int newval, volatile int *ptr){
	int oldval;

	__asm__ __volatile__(
        "xchgl %0, %1"
        : "=r"(oldval), "+m"(*ptr)	// sorties: (sortie) oldval (registre) | (entrée+sortie) *ptr (mémoire)
        : "0"(newval)				// entrées: (emplacement opérande 0 : oldval) newval (donc même registre que oldval)
        : "memory"					// clobbers: barrière mémoire (optimisations du compilateur)
    );

	return oldval;
}


static inline void tas_lock(volatile int *verrou)
{
	while(tas_xchgl(1, verrou) == 1);   // tant que le verrou est pris (1), on attend..
}

static inline void tas_unlock(volatile int *verrou)
{
	__asm__ __volatile__("" ::: "memory"); 	// Barrière mémoire du compilateur (GCC) : empêche de déplacer des instructions de la section critique(lock-unlock) après l'unlock()
											// Permet de garder l'unlock correct même avec optimisation (-O1/-O2) pas que -O0
	*verrou = 0;
}



#endif
