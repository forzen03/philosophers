/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: noorjaradat <noorjaradat@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 17:48:01 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/12/10 13:20:14 by noorjaradat      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	sleeping(t_philo *philo)
{
	print_action(philo, "is sleeping");
	usleep(philo->args->tto_sleep * 1000);
}

void	thinking(t_philo *philo)
{
	long long	think_time;

	print_action(philo, "is thinking");
	if (philo->args->philos % 2 != 0)
	{
		think_time = (philo->args->tto_die - philo->args->tto_eat
				- philo->args->tto_sleep) / 2;
		if (think_time > 0 && think_time < 600)
			usleep(think_time * 1000);
		else if (think_time >= 600)
			usleep(600 * 1000);
	}
}
