/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njaradat <njaradat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 16:02:07 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/11/22 19:53:01 by njaradat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	gettimestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

int	init_mutex(t_args *args)
{
	int	i;

	if (pthread_mutex_init(&args->print, NULL))
		return (1);
	if (pthread_mutex_init(&args->death, NULL))
		return (1);
	if (pthread_mutex_init(&args->meal, NULL))
		return (1);
	args->dead = 0;
	args->all_ate = 0;
	args->start_time = gettimestamp();
	args->forks = malloc(sizeof(pthread_mutex_t) * args->philos);
	if (!args->forks)
		return (1);
	i = -1;
	while (++i < args->philos)
	{
		if (pthread_mutex_init(&args->forks[i], NULL))
		{
			free(args->forks);
			return (1);
		}
	}
	return (0);
}

int	init_philos_mutexes(t_philo *philos, t_args *args)
{
	int	i;

	i = 0;
	if (init_mutex(args))
		return (1);
	while (i < args->philos)
	{
		philos[i].meals_num = 0;
		philos[i].finished = 0;
		philos[i].id = i + 1;
		philos[i].args = args;
		philos[i].last_meal = gettimestamp();
		philos[i].l_fork = &args->forks[i];
		philos[i].r_fork = &args->forks[(i + 1) % args->philos];
		i++;
	}
	return (0);
}
