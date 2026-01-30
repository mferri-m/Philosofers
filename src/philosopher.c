/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                       :+:      :+:    :+:   */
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
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (!is_simulation_end(philo->table))
{
		philo_think(philo);
		if (is_simulation_end(philo->table))
			break;
		if (take_forks(philo))
{
			philo_eat(philo);
			release_forks(philo);
			if (philo->table->meals_required > 0
				&& get_meals_eaten(philo) >= philo->table->meals_required)
{
				break;
			}
}
		philo_sleep(philo);
	}
	return (NULL);
}
