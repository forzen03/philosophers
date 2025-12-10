/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_thread.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njaradat <njaradat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 16:18:06 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/11/22 21:37:15 by njaradat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	iterate_monitor(t_philo *philos, int *i)
{
	long long	time;
	long long	last_meal_ts;
	long long	now;

	pthread_mutex_lock(&philos[0].args->meal);
	last_meal_ts = philos[*i].last_meal;
	now = gettimestamp();
	if (now - last_meal_ts > philos[0].args->tto_die)
	{
		pthread_mutex_unlock(&philos[0].args->meal);
		pthread_mutex_lock(&philos[0].args->death);
		philos[0].args->dead = 1;
		pthread_mutex_unlock(&philos[0].args->death);
		pthread_mutex_lock(&philos[0].args->print);
		time = now - philos[0].args->start_time;
		printf("%lld %d died\n", time, philos[*i].id);
		pthread_mutex_unlock(&philos[0].args->print);
		return (1);
	}
	pthread_mutex_unlock(&philos[0].args->meal);
	return (0);
}

void	monitor_con(t_philo *philos)
{
	pthread_mutex_unlock(&philos[0].args->meal);
	pthread_mutex_lock(&philos[0].args->death);
	philos[0].args->dead = 1;
	pthread_mutex_unlock(&philos[0].args->death);
}

void	*monitor_routine(void *arg)
{
	t_philo	*philos;
	int		i;

	philos = (t_philo *)arg;
	usleep(1000);
	while (1)
	{
		i = 0;
		while (i < philos[0].args->philos)
		{
			if (iterate_monitor(philos, &i))
				return (NULL);
			i++;
		}
		pthread_mutex_lock(&philos[0].args->meal);
		if (philos[0].args->meals != -1
			&& philos[0].args->all_ate == philos[0].args->philos)
		{
			monitor_con(philos);
			return (NULL);
		}
		pthread_mutex_unlock(&philos[0].args->meal);
		usleep(1000);
	}
	return (NULL);
}
