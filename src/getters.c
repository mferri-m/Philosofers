/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getters.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:33:03 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:33:03 by marferri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	is_simulation_end(t_table *table)
{
	pthread_mutex_lock(&table->table_mutex);
	if (table->simulation_end)
	{
		pthread_mutex_unlock(&table->table_mutex);
		return (true);
	}
	pthread_mutex_unlock(&table->table_mutex);
	return (false);
}

int	get_meals_eaten(t_philo *philo)
{
	return (philo->meals_eaten);
}

void	set_last_meal_time(t_philo *philo, long time)
{
	philo->last_meal_time = time;
}
