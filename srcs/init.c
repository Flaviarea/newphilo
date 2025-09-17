#include "philo.h"

/*
    init_input
    -----------------
    Qui diamo a ciascuno studente le "regole personali" prese dagli argomenti di input.

    - time_to_die → quanto tempo uno studente può resistere senza mangiare (se passa, muore di fame).
    - time_to_eat → quanto tempo impiega a mangiare quando prende due gessetti.
    - time_to_sleep → quanto tempo riposa dopo aver mangiato.
    - philo_nbr → quanti studenti ci sono in totale in classe.
    - meals_to_eat → quante volte uno studente deve mangiare:
        * se viene passato come argomento (av[5]) → numero preciso.
        * altrimenti → -1 (significa infinito, cioè continueranno a mangiare finché non muoiono).

    In breve: ogni studente riceve il suo "programma della giornata".
*/

void init_input(t_philo *philo, char **av)
{
    philo->time_to_die = ft_atoi(av[2]);
    philo->time_to_eat = ft_atoi(av[3]);
    philo->time_to_sleep = ft_atoi(av[4]);
    philo->philo_nbr = ft_atoi(av[1]);
    if (av[5])
        philo->meals_to_eat = ft_atoi(av[5]);
    else
        philo->meals_to_eat = -1;
}

/*
    init_simulation
    -----------------
    Questa funzione è come il professore che arriva in classe.
    
    - sim = professore
    - forks = gessetti (uno per ogni studente, messi in ordine sul banco)
    - mutex = regole per usare i gessetti (chi ha il gessetto lo tiene, l'altro aspetta)
    - registro = il professore tiene un registro (sim->philo) che NON è una copia della lista studenti, 
                 ma un collegamento diretto alla lista già esistente.

    Passaggi:
    1. All'inizio nessuno studente è morto di fame → sim->dead_flag = 0.
    2. Il professore collega il registro alla lista studenti già pronta → sim->philo = philos.
    3. Il professore prepara le regole comuni (mutex per stampa, pasti, morte).
    4. Poi sistema i gessetti: uno per ogni studente. 
       forks[i] rappresenta il gessetto numero i, che sta fra due studenti vicini.
*/

void init_simulation(t_sim *sim, t_philo *philos, int philo_nbr) // *philos e' stata creata nel main
{
    int i;

    i = 0;
    sim->dead_flag = 0; // no one is dead
    sim->philo = philos; // pointing to the beginning of the array philos in the main so we dont create duplicates
    pthread_mutex_init(&sim->print_lock, NULL);
    pthread_mutex_init(&sim->meal_lock, NULL);
    pthread_mutex_init(&sim->dead_lock, NULL);
    while (i < philo_nbr)
    {
        pthread_mutex_init(&sim->forks[i], NULL);
        i++;
    }
}

/*
    init_philos
    -----------------
    Qui il professore assegna un’identità a ciascuno studente.

    - Ogni studente riceve un numero di matricola (i + 1 perché inizia da 1, non da 0).
    - All’inizio nessuno sta mangiando e nessuno ha ancora mangiato.
    - Con init_input, ogni studente riceve i "parametri" della giornata (quanto può resistere senza mangiare, 
      quanto tempo ci mette a mangiare, quanto dorme, quante volte deve mangiare).
    - Registriamo l’orario di inizio e l’ultima volta che hanno mangiato.
    - Ogni studente riceve due gessetti:
        * quello a sinistra è sempre forks[i].
        * quello a destra dipende:
            - per lo studente 0 → il gessetto di destra è l’ultimo (fork[num_philos - 1]) 
              perché siamo in cerchio.
            - per tutti gli altri → il gessetto di destra è forks[i - 1].

    In pratica:
    - Ogni studente ha due gessetti vicini: uno a sinistra, uno a destra.
    - Così la classe forma un cerchio perfetto.
*/

void init_philos(t_philo *philos, t_sim *sim, int philo_nbr, char  **av)
{
    int i;

    i = 0;
    while (i < philo_nbr)
    {
        philos[i].index = i + 1; // we start from 1, not from zero
        philos[i].eating = 0;
        philos[i].meals_eaten = 0;
        init_input(&philos[i], av);
        philos[i].start_time = get_current_time();
        philos[i].last_meal = get_current_time();
        philos[i].print_lock = &sim->print_lock;
        philos[i].dead_lock = &sim->dead_lock;
        philos[i].meal_lock = &sim->meal_lock;
        philos[i].dead = &sim->dead_flag;
        philos[i].left_fork = &sim->forks[i];
        if (i == 0)
            philos[i].right_fork = &sim->forks[philos[i].philo_nbr - 1];
        else
            philos[i].right_fork = &sim->forks[i -1];
        
                int left_index = i;
        int right_index = (i == 0) ? philo_nbr - 1 : i - 1;

        printf("Philo %d: L = Fork[%d], R = Fork[%d]\n",
               philos[i].index, left_index, right_index);

        i++;
    }
}
    