/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                           :+:      :+:    :+:   */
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
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

void	philo_think(t_philo *philo)
{
	print_action(philo, MSG_THINK, CYAN);
	usleep(1000);
}

void	philo_eat(t_philo *philo)
{
	print_action(philo, MSG_EAT, GREEN);
	set_last_meal_time(philo, get_time());
	ft_usleep(philo->table->time_to_eat);
	increment_meals_eaten(philo);
}

void	philo_sleep(t_philo *philo)
{
	print_action(philo, MSG_SLEEP, BLUE);
	ft_usleep(philo->table->time_to_sleep);
}

static bool	take_odd_forks(t_philo *philo)
{
	pthread_mutex_lock(&philo->left_fork->mutex);
	if (is_simulation_end(philo->table))
{
		pthread_mutex_unlock(&philo->left_fork->mutex);
		return (false);
	}
	print_action(philo, MSG_FORK, YELLOW);
	pthread_mutex_lock(&philo->right_fork->mutex);
	if (is_simulation_end(philo->table))
{
		pthread_mutex_unlock(&philo->right_fork->mutex);
		pthread_mutex_unlock(&philo->left_fork->mutex);
		return (false);
	}
	print_action(philo, MSG_FORK, YELLOW);
	return (true);
}

static bool	take_even_forks(t_philo *philo)
{
	pthread_mutex_lock(&philo->right_fork->mutex);
	if (is_simulation_end(philo->table))
{
		pthread_mutex_unlock(&philo->right_fork->mutex);
		return (false);
	}
	print_action(philo, MSG_FORK, YELLOW);
	pthread_mutex_lock(&philo->left_fork->mutex);
	if (is_simulation_end(philo->table))
{
		pthread_mutex_unlock(&philo->left_fork->mutex);
		pthread_mutex_unlock(&philo->right_fork->mutex);
		return (false);
	}
	print_action(philo, MSG_FORK, YELLOW);
	return (true);
}

bool	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 1)
		return (take_odd_forks(philo));
	else
		return (take_even_forks(philo));
}

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(&philo->left_fork->mutex);
	pthread_mutex_unlock(&philo->right_fork->mutex);
}
