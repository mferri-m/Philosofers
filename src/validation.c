/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:33:03 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:33:03 by marferri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

bool	is_digits(const char *str)
{
	int	i;

	if (!str || !str[0])
		return (false);
	i = 0;
	if (str[0] == '+')
		i = 1;
	if (!str[i])
		return (false);
	while (str[i])
{
		if (str[i] < '0' || str[i] > '9')
			return (false);
		i++;
	}
	return (true);
}

bool	ft_atol(const char *str, long *result)
{
	long	num;
	int		i;

	if (!str || !result || !is_digits(str))
		return (false);
	num = 0;
	i = 0;
	if (str[0] == '+')
		i = 1;
	while (str[i])
{
		if (num > (LONG_MAX - (str[i] - '0')) / 10)
			return (false);
		num = num * 10 + (str[i] - '0');
		i++;
	}

	*result = num;
	return (true);
}

bool	validate_args(int argc, char **argv)
{
	int		i;
	long	temp;

	if (argc < MIN_ARGS + 1 || argc > MAX_ARGS + 1)
{
		print_error(ERR_ARGS);
		return (false);
	}

	// Validate each argument
	i = 1;
	while (i < argc)
{
		if (!ft_atol(argv[i], &temp) || temp <= 0)
{
			print_error(ERR_INVALID);
			return (false);
		}
		// Additional validation for specific arguments
		if (i == 1 && temp > MAX_PHILOS)
{
			print_error("Error: Too many philosophers (max 250)");
			return (false);
		}

		if (temp > INT_MAX)
{
			print_error(ERR_INVALID);
			return (false);
		}

		i++;
	}

	return (true);
}
