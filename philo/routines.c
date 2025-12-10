/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: noorjaradat <noorjaradat@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:57:13 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/12/10 12:57:36 by noorjaradat      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	post_eat_checks(t_philo *philos)
{
	if (philos->args->philos == 1)
	{
		while (!is_dead(philos))
			usleep(100);
		return (1);
	}
	if (philos->args->meals != -1)
	{
		pthread_mutex_lock(&philos->args->meal);
		if (philos->meals_num >= philos->args->meals)
		{
			if (!philos->finished)
			{
				philos->finished = 1;
				philos->args->all_ate++;
			}
			pthread_mutex_unlock(&philos->args->meal);
			while (!is_dead(philos))
				usleep(100);
			return (1);
		}
		pthread_mutex_unlock(&philos->args->meal);
	}
	return (0);
}

void	*routine(void *arg)
{
	t_philo	*philos;

	philos = (t_philo *)arg;
	if (philos->id % 2 == 0)
		usleep(philos->args->tto_eat * 1000LL / 2);
	while (!is_dead(philos))
	{
		eating(philos);
		if (post_eat_checks(philos))
			break ;
		if (is_dead(philos))
			break ;
		sleeping(philos);
		if (is_dead(philos))
			break ;
		thinking(philos);
	}
	return (NULL);
}
