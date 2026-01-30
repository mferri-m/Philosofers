/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                           :+:      :+:    :+:   */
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
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

bool	check_death(t_table *table)
{
	int		i;
	long	current_time;
	long	last_meal;

	current_time = get_time();
	if (current_time == -1)
		return (false);
	i = 0;
	while (i < table->num_philos)
{
		if (table->philos[i].is_full)
{
			i++;
			continue;
		}

		last_meal = get_last_meal_time(&table->philos[i]);
		if (current_time - last_meal >= table->time_to_die)
{
			set_simulation_end(table, true);
			print_death(&table->philos[i]);
			return (true);
		}
		i++;
	}
	return (false);
}

bool	check_all_full(t_table *table)
{
	int	i;
	int	full_count;

	if (table->meals_required == -1)
		return (false);
	full_count = 0;
	i = 0;
	while (i < table->num_philos)
{
		if (get_meals_eaten(&table->philos[i]) >= table->meals_required)
{
			table->philos[i].is_full = true;
			full_count++;
		}
		i++;
	}

	if (full_count >= table->num_philos)
{
		set_simulation_end(table, true);
		return (true);
	}

	return (false);
}

void	*monitor_routine(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	while (!is_simulation_end(table))
{
		if (check_death(table))
			break;
		// Check if all philosophers are full
		if (check_all_full(table))
			break;
		// Small delay to prevent excessive CPU usage
		usleep(1000);
	}
	return (NULL);
}
