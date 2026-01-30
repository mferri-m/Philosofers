/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                              :+:      :+:    :+:   */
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
/*   init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

bool	init_mutexes(t_table *table)
{
	if (pthread_mutex_init(&table->print_mutex, NULL) != 0)
		return (false);
	if (pthread_mutex_init(&table->table_mutex, NULL) != 0)
		return (false);
	if (pthread_mutex_init(&table->ready_mutex, NULL) != 0)
		return (false);
	return (true);
}

bool	init_forks(t_table *table)
{
	int	i;

	table->forks = malloc(sizeof(t_fork) * table->num_philos);
	if (!table->forks)
		return (false);
	i = 0;
	while (i < table->num_philos)
{
		table->forks[i].id = i;
		if (pthread_mutex_init(&table->forks[i].mutex, NULL) != 0)
			return (false);
		i++;
	}
	return (true);
}

bool	init_philosophers(t_table *table)
{
	int	i;

	table->philos = malloc(sizeof(t_philo) * table->num_philos);
	if (!table->philos)
		return (false);
	i = 0;
	while (i < table->num_philos)
{
		table->philos[i].id = i + 1;
		table->philos[i].meals_eaten = 0;
		table->philos[i].last_meal_time = 0;
		table->philos[i].is_full = false;
		table->philos[i].thread = 0;
		table->philos[i].table = table;
		table->philos[i].left_fork = &table->forks[i];
		table->philos[i].right_fork = &table->forks[(i + 1) % table->num_philos];
		i++;
	}
	return (true);
}

bool	init_table(t_table *table, int argc, char **argv)
{
	if (!ft_atol(argv[1], (long *)&table->num_philos)
		|| table->num_philos <= 0 || table->num_philos > MAX_PHILOS)
		return (false);
	if (!ft_atol(argv[2], &table->time_to_die) || table->time_to_die <= 0)
		return (false);
	if (!ft_atol(argv[3], &table->time_to_eat) || table->time_to_eat <= 0)
		return (false);
	if (!ft_atol(argv[4], &table->time_to_sleep) || table->time_to_sleep <= 0)
		return (false);
	if (argc == 6)
{
		if (!ft_atol(argv[5], (long *)&table->meals_required)
			|| table->meals_required <= 0)
			return (false);
	}
	else
		table->meals_required = -1;
	table->simulation_end = false;
	table->all_ready = false;
	table->monitor_thread = 0;
	if (!init_mutexes(table))
		return (false);
	if (!init_forks(table))
		return (false);
	if (!init_philosophers(table))
		return (false);
	return (true);
}
