/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njaradat <njaradat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 16:16:30 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/12/10 15:30:23 by njaradat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_dead(t_philo *philo)
{
	pthread_mutex_lock(&philo->args->death);
	if (philo->args->dead)
	{
		pthread_mutex_unlock(&philo->args->death);
		return (1);
	}
	pthread_mutex_unlock(&philo->args->death);
	return (0);
}

void	print_action(t_philo *philo, const char *msg)
{
	long long	time;

	pthread_mutex_lock(&philo->args->death);
	pthread_mutex_lock(&philo->args->print);
	if (!philo->args->dead)
	{
		time = gettimestamp() - philo->args->start_time;
		printf("%lld %d %s\n", time, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->args->print);
	pthread_mutex_unlock(&philo->args->death);
}

void	eating(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->r_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->l_fork);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->l_fork);
		print_action(philo, "has taken a fork");
		if (philo->args->philos == 1)
		{
			pthread_mutex_unlock(philo->l_fork);
			usleep(philo->args->tto_die * 1000);
			return ;
		}
		pthread_mutex_lock(philo->r_fork);
		print_action(philo, "has taken a fork");
	}
	con_eating(philo);
}

void	con_eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->args->meal);
	philo->last_meal = gettimestamp();
	pthread_mutex_unlock(&philo->args->meal);
	print_action(philo, "is eating");
	usleep(philo->args->tto_eat * 1000);
	pthread_mutex_lock(&philo->args->meal);
	philo->meals_num++;
	pthread_mutex_unlock(&philo->args->meal);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}
