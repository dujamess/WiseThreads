/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_manger.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/20 14:40:21 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/24 22:03:04 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	ft_flag(t_data_philo *philo)
{
	int	check;

	pthread_mutex_lock(&philo->data->s);
	check = 0;
	if (philo->data->flag_print == 1)
		check = 1;
	pthread_mutex_unlock(&philo->data->s);
	return (check);
}

void	print_msg(t_data_philo *philo, char *str)
{
	pthread_mutex_lock(&philo->data->s);
	if (philo->data->flag_print != 1)
		printf("%ld %d %s\n",
			calule_time() - philo->data->start_time, philo->id, str);
	pthread_mutex_unlock(&philo->data->s);
}

void	ft_usleep(long long time, t_data *data)
{
	struct timeval		s_time;
	struct timeval		c_time;
	long long			start;
	long long			current;

	gettimeofday(&s_time, NULL);
	start = ((s_time.tv_sec * 1000) + (s_time.tv_usec / 1000));
	while (1)
	{
		gettimeofday(&c_time, NULL);
		current = ((c_time.tv_sec * 1000) + (c_time.tv_usec / 1000));
		if (current - start >= time || ft_flag(data->philo))
			break ;
		usleep(50);
	}
}

int	fonction_manger(t_data_philo *philo)
{
	pthread_mutex_lock(&philo->data->forchet[philo->gauche]);
	print_msg(philo, FORK);
	pthread_mutex_lock(&philo->data->forchet[philo->droit]);
	print_msg(philo, FORK);
	pthread_mutex_lock(&philo->data->i);
	philo->laste_time = calule_time();
	pthread_mutex_unlock(&philo->data->i);
	print_msg(philo, EAT);
	philo->nbr_must_eat--;
	ft_usleep(philo->time_eat, philo->data);
	if (philo->nbr_must_eat == 0)
	{
		pthread_mutex_lock(&philo->data->t);
		philo->data->flag_total++;
		pthread_mutex_unlock(&philo->data->t);
		pthread_mutex_unlock(&philo->data->forchet[philo->droit]);
		pthread_mutex_unlock(&philo->data->forchet[philo->gauche]);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->forchet[philo->droit]);
	pthread_mutex_unlock(&philo->data->forchet[philo->gauche]);
	return (0);
}
