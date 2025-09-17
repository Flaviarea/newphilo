#include "philo.h"

void thinking(t_philo *philo)
{
    print_msg("is thinking", philo, philo->index);
}

void sleeping(t_philo *philo)
{
    print_msg("is sleeping", philo, philo->index);
    ft_usleep(philo->time_to_sleep);
}

void eating(t_philo *philo)
{
    pthread_mutex_lock(philo->right_fork);
    print_msg("has taken a fork", philo, philo->index);
    if (philo->philo_nbr == 1)
    {
        ft_usleep(philo->time_to_die);
        pthread_mutex_unlock(philo->right_fork);
        return ;
    }
    pthread_mutex_lock(philo->left_fork);
    print_msg("has taken a fork", philo, philo->index);
    philo->eating = 1;
    print_msg("is eating", philo, philo->index);
    pthread_mutex_lock(philo->meal_lock);
    philo->last_meal = get_current_time();
    philo->meals_eaten++;
    pthread_mutex_unlock(philo->meal_lock);
    ft_usleep(philo->time_to_eat);
    philo->eating = 0;
    pthread_mutex_unlock(philo->left_fork);
    pthread_mutex_unlock(philo->right_fork);
}
