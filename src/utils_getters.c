/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_getters.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:33:03 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:33:03 by marferri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_last_meal_time(t_philo *philo)
{
	return (philo->last_meal_time);
}

bool	all_philosophers_full(t_table *table)
{
	int	i;

	if (table->meals_required <= 0)
		return (false);
	i = 0;
	while (i < table->num_philos)
	{
		if (table->philos[i].meals_eaten < table->meals_required)
			return (false);
		i++;
	}
	return (true);
}

void	increment_meals_eaten(t_philo *philo)
{
	philo->meals_eaten++;
}

void	set_simulation_end(t_table *table, bool value)
{
	pthread_mutex_lock(&table->table_mutex);
	table->simulation_end = value;
	pthread_mutex_unlock(&table->table_mutex);
}
