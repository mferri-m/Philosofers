/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                           :+:      :+:    :+:   */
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
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

void	print_action(t_philo *philo, const char *action, const char *color)
{
	long	timestamp;

	if (is_simulation_end(philo->table))
		return;
	timestamp = get_elapsed_time(philo->table->start_time);
	if (timestamp == -1)
		return;
	pthread_mutex_lock(&philo->table->print_mutex);
	if (!is_simulation_end(philo->table))
{
		printf("%s%ld %d %s%s\n", color, timestamp, philo->id, action, RESET);
	}
	pthread_mutex_unlock(&philo->table->print_mutex);
}

void	print_death(t_philo *philo)
{
	long	timestamp;

	timestamp = get_elapsed_time(philo->table->start_time);
	if (timestamp == -1)
		return;
	pthread_mutex_lock(&philo->table->print_mutex);
	printf("%s%ld %d %s%s\n", RED, timestamp, philo->id, MSG_DIED, RESET);
	pthread_mutex_unlock(&philo->table->print_mutex);
}
