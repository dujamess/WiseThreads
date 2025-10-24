/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing_data.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khmessah <khmessah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 14:26:46 by khmessah          #+#    #+#             */
/*   Updated: 2024/08/19 09:37:31 by khmessah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	ft_isdigit(char *c)
{
	int	i;

	i = 0;
	while (c[i] && (c[i] >= '0' && c[i] <= '9'))
		i++;
	if (c[i] == '\0')
		return (1);
	else
		return (0);
}

long	ft_atoi(char *str)
{
	int				signe;
	int				i;
	long			result;

	i = 0;
	result = 0;
	signe = 1;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '-')
	{
		signe = signe * -1;
		i++;
	}
	else if (str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
		result = result * 10 + (str[i++] - '0');
	return (result * signe);
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	skip_zero(int ac, char **av)
{
	int	i;
	int	j;
	int	k;

	k = 0;
	j = 1;
	i = 0;
	while (j < ac)
	{
		i = 0;
		while (av[j][i])
		{
			while (av[j][k] == '0')
				k++;
			i++;
		}
		if (i - k > 10)
			return (0);
		j++;
	}
	return (1);
}

int	check_digit(char **av)
{
	int	j;

	j = 1;
	while (av[j])
	{
		if (ft_isdigit(av[j]) == 0)
		{
			printf("ERROR DIGIT\n");
			return (0);
		}
		j++;
	}
	return (1);
}
