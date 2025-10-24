/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inisial_data.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/20 14:43:17 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/26 09:57:18 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	inisial_forchet(t_data *data, int i)
{
	if (i < data->nbr_philo - 1)
	{
		data->philo[i].gauche = i;
		data->philo[i].droit = i + 1;
	}
	else if (i == data->nbr_philo - 1)
	{
		data->philo[i].gauche = 0;
		data->philo[i].droit = i;
	}
}

void	inisialisation_data(char **av,	t_data *data, int ac)
{
	int	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		data->philo[i].id = i + 1;
		data->philo[i].time_die = ft_atoi(av[2]);
		data->philo[i].time_eat = ft_atoi(av[3]);
		data->philo[i].time_sleep = ft_atoi(av[4]);
		data->philo[i].data = data;
		inisial_forchet(data, i);
		if (ac == 6)
			data->philo[i].nbr_must_eat
				= ft_atoi(av[5]);
		else
			data->philo[i].nbr_must_eat = -1;
		data->philo[i].total_to_eat = data->philo[i].nbr_must_eat;
		i++;
	}
}

int	alloc(t_data *data)
{
	int	i;

	i = 0;
	data->philo = ft_calloc(sizeof(t_data_philo), (data->nbr_philo));
	if (!data->philo)
		return (free(data), 0);
	data->forchet = ft_calloc(sizeof(pthread_mutex_t),
			(data->nbr_philo));
	if (!data->forchet)
		return (free(data->philo), free(data), 0);
	while (i < data->nbr_philo)
	{
		pthread_mutex_init(&data->forchet[i], NULL);
		i++;
	}
	return (1);
}

long	calule_time(void)
{
	struct timeval	s;
	long			total;

	gettimeofday(&s, NULL);
	total = s.tv_sec * 1000;
	total += s.tv_usec / 1000;
	return (total);
}

int	ft_strcmp1(char *s1, char *s2)
{
	while (s1 && s2 && *s1 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}
