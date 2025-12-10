/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: noorjaradat <noorjaradat@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 10:47:10 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/12/10 11:37:15 by noorjaradat      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_free(t_args *args, t_philo *philos)
{
	if (args)
		free(args);
	if (philos)
		free(philos);
	return (1);
}

int	main(int argc, char **argv)
{
	t_args	*args;
	t_philo	*philos;

	args = malloc(sizeof(t_args));
	if (!args)
		return (1);
	if (parsing(argc, argv, args))
	{
		write(2, "Error: invalid args\n", 20);
		return (ft_free(args, NULL));
	}
	philos = malloc(sizeof(t_philo) * args->philos);
	if (!philos)
		return (ft_free(args, NULL));
	if (init_philos_mutexes(philos, args))
		return (ft_free(args, philos));
	if (create_threads(philos))
		return (1);
	return (0);
}
