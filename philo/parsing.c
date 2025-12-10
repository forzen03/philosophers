/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: noorjaradat <noorjaradat@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:14:26 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/12/10 11:35:58 by noorjaradat      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	are_nums(char **argv)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	while (argv[i])
	{
		j = 0;
		if (!argv[i][j])
			return (0);
		while (argv[i][j])
		{
			if (argv[i][j] > '9' || argv[i][j] < '0')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	are_valid_nums(char **argv, int argc)
{
	if (ft_atoi(argv[1]) >= 1 && ft_atoll(argv[2]) > 0 && ft_atoll(argv[3]) > 0
		&& ft_atoll(argv[4]) > 0)
	{
		if (argc == 6)
		{
			if (ft_atoi(argv[5]) > 0)
				return (1);
			else
				return (0);
		}
		return (1);
	}
	return (0);
}

int	parsing(int argc, char **argv, t_args *args)
{
	if (argc > 6 || argc < 5)
		return (1);
	if (!are_nums(argv) || !are_valid_nums(argv, argc))
		return (1);
	memset(args, 0, sizeof(t_args));
	args->philos = ft_atoi(argv[1]);
	args->tto_die = ft_atoll(argv[2]);
	args->tto_eat = ft_atoll(argv[3]);
	args->tto_sleep = ft_atoll(argv[4]);
	if (argc != 6)
		args->meals = -1;
	else
		args->meals = ft_atoi(argv[5]);
	return (0);
}
