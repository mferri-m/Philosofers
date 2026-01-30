/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                           :+:      :+:    :+:   */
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
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

void	destroy_mutexes(t_table *table)
{
	int	i;

	if (table->forks)
{
		i = 0;
		while (i < table->num_philos)
{
			pthread_mutex_destroy(&table->forks[i].mutex);
			i++;
		}
}

	// Destroy table mutexes
	pthread_mutex_destroy(&table->print_mutex);
	pthread_mutex_destroy(&table->table_mutex);
	pthread_mutex_destroy(&table->ready_mutex);
}

void	join_threads(t_table *table)
{
	int	i;

	if (table->philos)
{
		i = 0;
		while (i < table->num_philos)
{
			if (table->philos[i].thread != 0)
{
				pthread_join(table->philos[i].thread, NULL);
				table->philos[i].thread = 0;
			}
			i++;
		}
}

	// Join monitor thread
	if (table->monitor_thread != 0)
{
		pthread_join(table->monitor_thread, NULL);
		table->monitor_thread = 0;
	}
}

void	cleanup_table(t_table *table)
{
	if (!table)
		return;
	// Set simulation end flag to stop all threads
	if (table->philos) // Only set if initialized
		set_simulation_end(table, true);
	// Join all threads before destroying resources
	join_threads(table);
	// Destroy mutexes
	destroy_mutexes(table);
	// Free allocated memory
	if (table->philos)
{
		free(table->philos);
		table->philos = NULL;
	}

	if (table->forks)
{
		free(table->forks);
		table->forks = NULL;
	}
}
