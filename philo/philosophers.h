/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 14:02:48 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/26 09:54:29 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdbool.h>
# define EAT	"is eating"
# define SLEEP	"is sleeping"
# define THINK	"is thinking"
# define FORK	"has taken a fork"
# define MORT	"died"
# define TERMINE "Each philosopher ate"
# define ROUGE 	"\033[31m"
# define VER  	"\033[32m"
# define JAUNE  "\033[33m"
# define BLEU	"\033[34m"
# define BLANCH	"\033[97m"
# define CLAIR "\033[95m"

typedef struct data	t_data;
typedef struct data_philo
{
	int			total_to_eat;
	int			id;
	int			gauche;
	int			droit;
	int			time_die;
	int			time_eat;
	int			time_sleep;
	int			nbr_must_eat;
	long		laste_time;
	pthread_t	thread;
	t_data		*data;
}	t_data_philo;

typedef struct data
{
	long			start_time;
	int				nbr_philo;
	t_data_philo	*philo;
	struct timeval	tv;
	int				flag_print;
	int				flag_total;
	pthread_mutex_t	s;
	pthread_mutex_t	*forchet;
	pthread_mutex_t	i;
	pthread_mutex_t	t;
	pthread_mutex_t	print;
	int				termine;
}	t_data;

int		ft_isdigit(char *c);
long	ft_atoi(char *str);
int		ft_strlen(char *str);
int		skip_zero(int ac, char **av);
int		check_digit(char **av);
void	inisialisation_data(char **av,	t_data *data, int ac);
int		alloc(t_data *data);
long	calule_time(void);
void	philo_sleep(t_data_philo *philo);
int		fonction_manger(t_data_philo *philo);
int		stop_thread(t_data *data);
int		main_thread(t_data *data);
int		stop_thread(t_data *data);
void	print_msg(t_data_philo *philo, char *str);
void	ft_usleep(long long time, t_data *data);
int		ft_strcmp1(char *s1, char *s2);
int		check_number_philo(char **av);
void	*ft_calloc(size_t nmemb, size_t size);
void	ft_bzero(void *s, size_t n);
void	*retine_1(void	*str);
int		ft_flag(t_data_philo *philo);
void	ft_putstr(char *str, int fd);
#endif