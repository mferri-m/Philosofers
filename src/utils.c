/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:33:03 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:33:03 by marferri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_error(const char *msg)
{
	fprintf(stderr, "%s%s%s\n", RED, msg, RESET);
}

void	print_usage(const char *program_name)
{
	printf("%sUsage:%s %s <num_philos> <time_to_die> <time_to_eat> "
		"<time_to_sleep> [meals_count]\n\n", CYAN, RESET, program_name);
	printf("%sParameters:%s\n", YELLOW, RESET);
	printf("  num_philos   : Number of philosophers (1-250)\n");
	printf("  time_to_die  : Time in ms before a philosopher dies\n");
	printf("  time_to_eat  : Time in ms it takes to eat\n");
	printf("  time_to_sleep: Time in ms spent sleeping\n");
	printf("  meals_count  : [Optional] Number of meals each "
		"philosopher must eat\n\n");
	printf("%sExample:%s %s 5 800 200 200 7\n", GREEN, RESET,
		program_name);
}