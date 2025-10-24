/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 12:47:31 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/26 10:05:45 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*retine(void	*str)
{
	t_data_philo	*philo ;

	philo = (t_data_philo *)str;
	while (!ft_flag(philo))
	{
		if (!ft_flag(philo))
		{
			if (fonction_manger(philo) == 1)
				break ;
		}
		if (!ft_flag(philo))
			philo_sleep(philo);
	}
	return (NULL);
}

int	parssing_philo(int ac, char **av, t_data *data)
{
	int	i;

	i = 0;
	data->flag_print = 0;
	data->flag_total = 0;
	if (ac == 6)
	{
		if (ft_atoi(av[ac -1]) == 0)
			return (free(data), 0);
	}
	if (check_digit(av) == 0)
		return (free(data), 0);
	data->nbr_philo = ft_atoi(av[1]);
	if (ft_atoi(av[1]) == 0)
		return (free(data), 0);
	if (alloc(data) == 0)
		return (0);
	inisialisation_data(av, data, ac);
	pthread_mutex_init(&data->i, NULL);
	pthread_mutex_init(&data->s, NULL);
	pthread_mutex_init(&data->t, NULL);
	pthread_mutex_init(&data->print, NULL);
	data->start_time = calule_time();
	return (1);
}

int	just_philo(t_data *data)
{
	pthread_create(&data->philo[0].thread,
		NULL, retine_1, &data->philo[0]);
	pthread_join(data->philo[0].thread, NULL);
	return (free(data->forchet), free(data->philo), free(data), 0);
}

int	main(int ac, char **av)
{
	t_data	*data;
	int		k;

	if (ac == 5 || ac == 6)
	{
		data = ft_calloc(1, sizeof(t_data));
		if (!data || parssing_philo(ac, av, data) == 0)
			return (0);
		if (data->nbr_philo == 1)
			return (just_philo(data));
		k = 0;
		while (k < data->nbr_philo)
		{
			pthread_mutex_lock(&data->i);
			data->philo[k].laste_time = data->start_time;
			pthread_mutex_unlock(&data->i);
			pthread_create(&data->philo[k].thread,
				NULL, retine, &data->philo[k]);
			k++;
		}
		if (main_thread(data) == 0)
			return (0);
	}
	else
		ft_putstr("ERROR NUMBERS ARGUMMENTS\n", 2);
}
