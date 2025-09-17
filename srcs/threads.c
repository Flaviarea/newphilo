#include "philo.h"

/*
    dead_loop
    -----------------
    Questa funzione è come il campanello della scuola:
    - Controlla continuamente se qualcuno è "morto di fame" (philo->dead == 1)
      senza disturbare gli altri studenti.
    - Usa una regola (mutex) per leggere lo stato in sicurezza:
        pthread_mutex_lock(philo->dead_lock)
        → è come controllare il registro senza far litigare gli studenti.
    - Se qualcuno è morto:
        - segnala subito che il thread deve fermarsi (return 1)
        - sblocca il registro prima di uscire.
    - Altrimenti:
        - sblocca il registro e continua (return 0)
    In breve:
    dead_loop = campanello/sentinella che dice "attento, qualcuno ha fame mortale"
*/

int dead_loop(t_philo *philo)
{
    pthread_mutex_lock(philo->dead_lock);
    if(*philo->dead == 1)
        return(pthread_mutex_unlock(philo->dead_lock), 1);
    pthread_mutex_unlock(philo->dead_lock);
    return (0);
}

/*
    philo_routine
    -----------------
    Questa è la giornata tipica di uno studente (filosofo) nella classe.

    Logica:

    1. Se il filosofo ha numero pari, aspetta un momento (ft_usleep(1)):
        - È come far entrare prima i filosofi dispari in classe
        - Serve a prevenire che tutti prendano contemporaneamente il gessetto a sinistra 
          → evita il blocco (deadlock).

    2. Ciclo principale: while(!dead_loop(philo))
        - Finché nessuno muore o la simulazione non è finita, il filosofo continua le sue attività.

    3. Le attività ripetute del filosofo:
        a) eat(philo):
            - Prende i due gessetti (mutex)
            - Mangia
            - Aggiorna l'orario dell'ultimo pasto
        b) sleep(philo):
            - Riposa per un certo tempo
        c) think(philo):
            - Pensa, cioè non fa nulla che tocchi i gessetti
            - Aspetta di poter riprendere a mangiare

    4. Quando dead_loop segnala che qualcuno è morto:
        - Il filosofo termina la sua routine
        - Restituisce il proprio puntatore (ritorno del thread)

    In breve:
    philo_routine = giornata tipo di uno studente:
        prendere gessetti, mangiare, dormire, pensare, ripetere fino alla campanella
*/

void *philo_routine(void *ret)
{
    t_philo *philo;

    philo = (t_philo *)ret;
    if (philo->index % 2 == 0)
        ft_usleep(1);
    while(!dead_loop(philo))
    {
        eating(philo);
        sleeping(philo);
        thinking(philo);
    }
    return(ret);
}


/*
    create_thread
    -----------------
    Questa funzione è come il professore che dà il via alla lezione.

    Logica:
    1. Si crea un "osservatore" (observer thread):
        - È come un bidello / sorvegliante che controlla continuamente 
          se qualcuno sta morendo di fame o se tutti hanno finito di mangiare.
        - pthread_create(&observer, ..., monitor, sim->philos)
          → assegniamo all’osservatore il compito di controllare l’intera classe (sim->philos).

    2. Poi, per ogni studente, il professore crea un "filo di pensiero" (thread):
        - pthread_create(&sim->philos[i].thread, ..., philo_routine, &sim->philos[i])
        - Ogni studente inizia la sua routine: prendere gessetti, mangiare, dormire, pensare.
        - In pratica, è come se ogni studente vivesse in parallelo la propria giornata.

    3. Una volta che tutti sono partiti, il professore aspetta che le attività finiscano:
        - Prima aspetta che l’osservatore abbia concluso (pthread_join(observer, ...)).
        - Poi aspetta uno per uno tutti gli studenti (pthread_join(philo[i].thread, ...)).

    4. Se qualcosa va storto (un thread non parte o non si unisce correttamente),
       chiamiamo destroy_all → il professore chiude la classe e butta fuori tutti
       (ripulisce risorse, mutex, memoria).

    In breve:
    - "Observer thread" = sorvegliante che controlla la classe.
    - "Philosopher threads" = studenti che vivono la loro giornata.
    - pthread_join = il professore aspetta che ognuno finisca prima di andare a casa.
*/

int create_thread(t_sim *sim)
{
    pthread_t observer;
    int i;

    i = 0;
    if (pthread_create(&observer, NULL, &monitor, sim->philo) != 0)
        destroy_all("Error with creation of thread", sim);
    while(i < sim->philo[0].philo_nbr)
    {
        if(pthread_create(&sim->philo[i].thread, NULL, &philo_routine, &sim->philo[i]) != 0)
            destroy_all("Error with creation of thread", sim);
        i++;
    }
    i = 0;
    if (pthread_join(observer, NULL) != 0)
        destroy_all("Thread join error", sim);
    while (i < sim->philo[0].philo_nbr)
    {
        if(pthread_join(sim->philo[i].thread, NULL) != 0)
            destroy_all("Thread join error", sim);
        i++;
    }
    return (0);
}