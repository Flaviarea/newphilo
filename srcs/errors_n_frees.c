/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors_n_frees.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frea <frea@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 16:48:36 by frea              #+#    #+#             */
/*   Updated: 2025/08/20 16:48:37 by frea             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int error_message(const char *message, int exit_code)
{
        printf("%s\n", message);
        exit(exit_code);
}

void destroy_all(char *str, t_sim *sim)
{
    int i;

    i = 0;
    if (str)
    {
        write(2, str, ft_strlen(str));
        write(2, "\n", 1);
    }
    pthread_mutex_destroy(&sim->print_lock);
    pthread_mutex_destroy(&sim->meal_lock);
    pthread_mutex_destroy(&sim->dead_lock);
    while(i < sim->philo[0].philo_nbr)
    {
        pthread_mutex_destroy(&sim->forks[i]);
        i++;
    }
}

void print_msg(char *str, t_philo *philo, int id)
{
    size_t time;

    pthread_mutex_lock(philo->print_lock);
    time = get_current_time() - philo->start_time;
    if (!dead_loop(philo))
        printf("%zu %d %s\n", time, id, str);
    pthread_mutex_unlock(philo->print_lock);
}


