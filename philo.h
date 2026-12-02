/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 16:59:46 by kai               #+#    #+#             */
/*   Updated: 2026/11/28 21:38:11 by kai              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <limits.h> 

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_t		thread; // ID of thread used for join
	pthread_mutex_t	*left_fork; // which fork it holds
	pthread_mutex_t	*right_fork; 
	t_data			*data;
}	t_philo;

struct s_data
{
	int				nb_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	int				stopped;
	long			start_time; // marks the start of simulation in linux time
	pthread_mutex_t	*forks; 
	pthread_mutex_t	print_lock; // what does it hold? mutex for the lock
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	stop_lock;
	t_philo			*philos;
	int				print_ready;
	int				meal_ready;
	int				stop_ready;
};

/* init.c */
int		init_data(t_data *data, int argc, char **argv);
void	free_data(t_data *data);

/* routine.c */
void	*routine(void *arg);

/* monitor.c */
void	monitor(t_data *data);
int		has_stopped(t_data *data);
void	set_stop(t_data *data);

/* utils.c */
long	ft_atol(const char *str);
long	get_time_ms(void);
void	ft_usleep(long ms, t_data *data);
void	print_status(t_philo *philo, char *msg);

#endif
