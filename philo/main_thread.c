/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_thread.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/14 12:04:32 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/26 10:03:13 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	stop_thread(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		pthread_mutex_lock(&data->i);
		if ((calule_time()) - data->philo[i].laste_time
			> data->philo[i].time_die)
		{
			pthread_mutex_unlock(&data->i);
			print_msg(&data->philo[i], MORT);
			pthread_mutex_lock(&data->s);
			data->flag_print = 1;
			pthread_mutex_unlock(&data->s);
			return (0);
		}
		pthread_mutex_unlock(&data->i);
		i++;
	}
	return (1);
}

void	ft_join(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		pthread_join(data->philo[i].thread, NULL);
		i++;
	}
}

void	ft_destory(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		pthread_mutex_destroy(&data->forchet[i]);
		i++;
	}
	pthread_mutex_destroy(&data->s);
	pthread_mutex_destroy(&data->i);
	pthread_mutex_destroy(&data->t);
	pthread_mutex_destroy(&data->print);
}

int	main_thread(t_data *data)
{
	while (1)
	{
		pthread_mutex_lock(&data->t);
		if (data->flag_total >= data->nbr_philo)
		{
			pthread_mutex_unlock(&data->t);
			break ;
		}
		pthread_mutex_unlock(&data->t);
		if (stop_thread(data) == 0)
			break ;
	}
	ft_join(data);
	ft_destory(data);
	free(data->philo);
	free(data->forchet);
	free(data);
	return (1);
}
