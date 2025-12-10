/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njaradat <njaradat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 16:08:38 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/11/22 20:49:20 by njaradat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	clean_all(t_philo *philos, pthread_t *threads)
{
	int	i;

	if (threads)
		free(threads);
	i = 0;
	while (i < philos->args->philos)
	{
		pthread_mutex_destroy(&philos->args->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&philos->args->print);
	pthread_mutex_destroy(&philos->args->death);
	pthread_mutex_destroy(&philos->args->meal);
	if (philos->args->forks)
		free(philos->args->forks);
	if (philos->args)
		free(philos->args);
	if (philos)
		free(philos);
}

void	join_threads(t_philo *philos, pthread_t *threads, pthread_t monitor)
{
	int	i;

	i = 0;
	pthread_join(monitor, NULL);
	while (i < philos->args->philos)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
}

int	ft_ffree(t_args *args, t_philo *philos)
{
	if (args->forks)
		free(args->forks);
	if (args)
		free(args);
	if (philos)
		free(philos);
	return (1);
}

int	create_threads(t_philo *philos)
{
	pthread_t	*threads;
	pthread_t	monitor;
	int			i;

	i = -1;
	threads = malloc(sizeof(pthread_t) * philos->args->philos);
	if (!threads)
		return (ft_ffree(philos->args, philos));
	while (++i < philos->args->philos)
	{
		if (pthread_create(&threads[i], NULL, routine, &philos[i]))
		{
			clean_all(philos, threads);
			return (2);
		}
	}
	if (pthread_create(&monitor, NULL, monitor_routine, philos))
	{
		clean_all(philos, threads);
		return (3);
	}
	join_threads(philos, threads, monitor);
	clean_all(philos, threads);
	return (0);
}
