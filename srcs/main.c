/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frea <frea@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 16:46:38 by frea              #+#    #+#             */
/*   Updated: 2025/08/20 16:46:39 by frea             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int main(int ac, char **av)
{
    t_sim sim; // dichiaro una struct
    t_philo philos[PHILO_MAX]; // array di filosofi

    if (ac != 5 && ac != 6)
       return (error_message("Invalid number of arguments", 1));
    if (check_args(ac, av)) // se check_args e' diverso da zero, quindi errore
        return 1;
    init_simulation(&sim, philos, ft_atoi(av[1]));
    init_philos(philos, &sim, ft_atoi(av[1]),  av);
    create_thread(&sim); // oppure sim.forks
    destroy_all(NULL, &sim);
    return(0);
}



