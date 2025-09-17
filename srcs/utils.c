/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frea <frea@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 16:46:54 by frea              #+#    #+#             */
/*   Updated: 2025/08/20 16:46:56 by frea             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int ft_strlen(char *str)
{
    int i;

    i = 0;
    if (str == NULL)
        return (0);
    while(str[i])
        i++;
    return (i);
}

int ft_atoi(char *str)
{
    int nbr;
    int i;
    int sign;

    i = 0;
    nbr = 0;
    sign = 1;
    while (((str[i] >= 9 && str[i] <= 13) || str[i] == ' '))
        i++;
    while (str[i] >= '0' && str[i] <= '9')
    {
        if (nbr > (INT_MAX - (str[i] - '0')) / 10)
            return (-1); // overflow
        nbr = nbr * 10 + (str[i] - '0');
        i++;
    }
    return (nbr * sign); // success
}

    /*
    get_current_time
    -----------------
    Questa funzione è come l'orologio della scuola:
    - Fornisce l'orario attuale in millisecondi.
    - Usata dai filosofi per segnare:
        - quando iniziano a mangiare
        - quanto tempo hanno dormito
        - quanto tempo è passato dall’ultimo pasto
    - Procedimento:
        1. Chiama gettimeofday(&time, NULL)
            → è come guardare l'orologio a muro della scuola
            → restituisce secondi (tv_sec) e microsecondi (tv_usec)
        2. Se gettimeofday fallisce, scrive un messaggio di errore
            → come dire "Orologio rotto!" senza fermare la scuola
        3. Converte tutto in millisecondi:
            - time.tv_sec * 1000 = millisecondi dai secondi
            - time.tv_usec / 1000 = microsecondi convertiti in millisecondi
        4. Restituisce il totale
            → è come segnare l’orario esatto sul registro
    In breve:
    get_current_time = orologio ufficiale della classe,
        usato dai filosofi per cronometrare pasti e pause
*/

size_t get_current_time(void)
{
    struct timeval time;

    if(gettimeofday(&time,NULL) == -1)
        write(2, "gettimeofday() error\n", 22);
    return(time.tv_sec * 1000 + time.tv_usec / 1000);
}

/*
    ft_usleep
    ---------
    Questa funzione è come il “timer della pausa” per ogni studente (filosofo):
    - Fa sì che il filosofo dorma o aspetti per un certo tempo in millisecondi
    - Non blocca la scuola intera, solo il singolo studente

    Procedimento:
    1. Segna l’orario di partenza usando get_current_time()
        → come guardare l’orologio appena inizia la pausa
    2. Entra in un ciclo:
        - Controlla continuamente l’orologio
        - Confronta il tempo trascorso con i millisecondi richiesti
        - Se non è ancora finita la pausa:
            → aspetta 500 microsecondi (usleep(500)) prima di controllare di nuovo
              → come fare dei mini pisolini tra un controllo e l’altro
    3. Quando il tempo totale è passato, esce dal ciclo
        → la pausa è finita, il filosofo può continuare a pensare o mangiare
    4. Restituisce 0
        → come dare il via libera al filosofo

    In breve:
    ft_usleep = orologio della pausa personale del filosofo,
                controllato a intervalli brevi per non bloccare tutto il resto della classe
*/

int ft_usleep(size_t mseconds)
{
    size_t start;

    start = get_current_time();
    while((get_current_time() - start) < mseconds)
        usleep(500);
    return (0);
}

