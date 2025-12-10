/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: noorjaradat <noorjaradat@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 16:39:22 by noorjaradat       #+#    #+#             */
/*   Updated: 2025/12/10 13:09:43 by noorjaradat      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>  // pthread functions
# include <stdio.h>    // printf
# include <stdlib.h>   // malloc, free
# include <string.h>   // memset
# include <sys/time.h> // gettimeofday
# include <unistd.h>   // write, usleep

typedef struct s_args
{
	int				philos;
	long long		tto_die;
	long long		tto_eat;
	long long		tto_sleep;
	int				meals;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	pthread_mutex_t	death;
	pthread_mutex_t	meal;
	int				dead;
	int				all_ate;
}					t_args;

typedef struct s_philo
{
	int				id;
	int				meals_num;
	int				finished;
	long long		last_meal;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*r_fork;
	t_args			*args;
}					t_philo;

int					ft_atoi(const char *nptr);
int					parsing(int argc, char **argv, t_args *args);
void				eating(t_philo *philo);
long long			ft_atoll(const char *nptr);
void				sleeping(t_philo *philo);
void				thinking(t_philo *philo);
void				*routine(void *arg);
void				*monitor_routine(void *arg);
long long			gettimestamp(void);
long long			get_time_diff(long long start);
int					init_mutex(t_args *args);
int					init_philos_mutexes(t_philo *philos, t_args *args);
void				join_threads(t_philo *philos, pthread_t *threads,
						pthread_t monitor);
void				clean_all(t_philo *philos, pthread_t *threads);
int					create_threads(t_philo *philos);
int					is_dead(t_philo *philo);
void				print_action(t_philo *philo, const char *msg);
int					ft_free(t_args *args, t_philo *philos);
void				con_eating(t_philo *philo);
#endif