/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                              :+:      :+:    :+:   */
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
/*   main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

/**
	* @brief Start the simulation by creating philosopher threads
	* @param table Pointer to table structure
	* @return true if successful, false otherwise
	*/
static bool	start_simulation(t_table *table)
{
	int	i;

	table->start_time = get_time();
	if (table->start_time == -1)
		return (false);
	// Create philosopher threads
	i = 0;
	while (i < table->num_philos)
{
		table->philos[i].last_meal_time = table->start_time;
		if (pthread_create(&table->philos[i].thread, NULL,
			philosopher_routine, &table->philos[i]) != 0)
{
			print_error(ERR_THREAD);
			return (false);
		}
		i++;
	}

	// Create monitor thread
	if (pthread_create(&table->monitor_thread, NULL,
		monitor_routine, table) != 0)
{
		print_error(ERR_THREAD);
		return (false);
	}

	return (true);
}

/**
	* @brief Main function
	* @param argc Argument count
	* @param argv Argument vector
	* @return EXIT_SUCCESS or EXIT_FAILURE
	*/
int	main(int argc, char **argv)
{
	t_table	table;

	if (!validate_args(argc, argv))
{
		print_usage(argv[0]);
		return (EXIT_FAILURE);
	}
	// Initialize table and resources
	memset(&table, 0, sizeof(t_table));
	if (!init_table(&table, argc, argv))
{
		cleanup_table(&table);
		return (EXIT_FAILURE);
	}
	// Handle single philosopher case
	if (table.num_philos == 1)
{
		printf("0 1 %s\n", MSG_FORK);
		ft_usleep(table.time_to_die);
		printf("%ld 1 %s\n", table.time_to_die, MSG_DIED);
		cleanup_table(&table);
		return (EXIT_SUCCESS);
	}

	// Start simulation
	if (!start_simulation(&table))
{
		cleanup_table(&table);
		return (EXIT_FAILURE);
	}

	// Wait for simulation to complete
	join_threads(&table);

	// Clean up resources
	cleanup_table(&table);

	return (EXIT_SUCCESS);
}
