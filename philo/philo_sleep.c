/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_sleep.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/20 14:11:49 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/24 17:27:14 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*s1;

	s1 = (unsigned char *)s;
	while (n > 0)
	{
		*s1++ = '\0';
		n--;
	}
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	size_t	s;

	if (size && nmemb > (4294967295) / size)
		return (0);
	s = nmemb * size;
	ptr = malloc(s);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, s);
	return (ptr);
}

void	philo_sleep(t_data_philo *philo)
{
	if (!ft_flag(philo))
	{
		print_msg(philo, SLEEP);
		ft_usleep(philo->time_sleep, philo->data);
	}
	if (!ft_flag(philo))
		print_msg(philo, THINK);
	usleep(800);
}

void	*retine_1(void	*str)
{
	t_data_philo	*philo ;

	philo = (t_data_philo *)str;
	if (philo->nbr_must_eat != 0)
	{
		print_msg(philo, FORK);
		ft_usleep(philo->time_die, philo->data);
		print_msg(philo, MORT);
	}
	return (NULL);
}

void	ft_putstr(char *str, int fd)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(fd, &str[i], 1);
		i++;
	}
}
