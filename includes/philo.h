/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                             :+:      :+:    :+:   */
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
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#ifndef PHILO_H
# define PHILO_H

/* ************************************************************************** */
/*                               INCLUDES                                     */
/* ************************************************************************** */

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>
# include <limits.h>
# include <stdbool.h>

/* ************************************************************************** */
/*                               CONSTANTS                                    */
/* ************************************************************************** */

# define MAX_PHILOS		250
# define MIN_ARGS		4
# define MAX_ARGS		5

/* Action messages */
# define MSG_FORK		"has taken a fork"
# define MSG_EAT		"is eating"
# define MSG_SLEEP		"is sleeping"
# define MSG_THINK		"is thinking"
# define MSG_DIED		"died"

/* Error messages */
# define ERR_ARGS		"Error: Wrong number of arguments"
# define ERR_MALLOC		"Error: Memory allocation failed"
# define ERR_MUTEX		"Error: Mutex initialization failed"
# define ERR_THREAD		"Error: Thread creation failed"
# define ERR_INVALID	"Error: Invalid argument"

/* Colors for output (optional, can be disabled) */
# define RED			"\033[31m"
# define GREEN			"\033[32m"
# define YELLOW			"\033[33m"
# define BLUE			"\033[34m"
# define MAGENTA		"\033[35m"
# define CYAN			"\033[36m"
# define RESET			"\033[0m"

/* ************************************************************************** */
/*                               STRUCTURES                                   */
/* ************************************************************************** */

/**
	* @brief Fork structure
	* Each fork is represented by a mutex
	*/
typedef struct s_fork
{
	pthread_mutex_t	mutex;
	int				id;
}	t_fork;

/**
	* @brief Philosopher structure
	* Contains all information about a single philosopher
	*/
typedef struct s_philo
{
	int					id;
	int					meals_eaten;
	long				last_meal_time;
	bool				is_full;

	pthread_t			thread;
	t_fork				*left_fork;
	t_fork				*right_fork;

	struct s_table		*table;
}	t_philo;

/**
	* @brief Table structure
	* Contains global information and shared resources
	*/
typedef struct s_table
{
	int					num_philos;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	int					meals_required;
	long				start_time;
	bool				simulation_end;
	bool				all_ready;

	pthread_mutex_t		print_mutex;
	pthread_mutex_t		table_mutex;
	pthread_mutex_t		ready_mutex;
	pthread_t			monitor_thread;
	t_philo				*philos;
	t_fork				*forks;
}	t_table;

/* ************************************************************************** */
/*                            FUNCTION PROTOTYPES                             */
/* ************************************************************************** */

/* ========================== INITIALIZATION ============================== */

/**
	* @brief Initialize the table and all resources
	* @param table Pointer to table structure
	* @param argc Argument count
	* @param argv Argument vector
	* @return true if successful, false otherwise
	*/
bool		init_table(t_table *table, int argc, char **argv);

/**
	* @brief Initialize philosophers
	* @param table Pointer to table structure
	* @return true if successful, false otherwise
	*/
bool		init_philosophers(t_table *table);

/**
	* @brief Initialize forks
	* @param table Pointer to table structure
	* @return true if successful, false otherwise
	*/
bool		init_forks(t_table *table);

/**
	* @brief Initialize mutexes
	* @param table Pointer to table structure
	* @return true if successful, false otherwise
	*/
bool		init_mutexes(t_table *table);

/* ========================== PHILOSOPHER ROUTINE =========================== */

/**
	* @brief Main philosopher routine
	* @param arg Pointer to philosopher structure
	* @return NULL
	*/
void		*philosopher_routine(void *arg);

/**
	* @brief Philosopher thinking action
	* @param philo Pointer to philosopher structure
	*/
void		philo_think(t_philo *philo);

/**
	* @brief Philosopher eating action
	* @param philo Pointer to philosopher structure
	*/
void		philo_eat(t_philo *philo);

/**
	* @brief Philosopher sleeping action
	* @param philo Pointer to philosopher structure
	*/
void		philo_sleep(t_philo *philo);

/**
	* @brief Take forks (handles deadlock prevention)
	* @param philo Pointer to philosopher structure
	* @return true if successful, false otherwise
	*/
bool		take_forks(t_philo *philo);

/**
	* @brief Release forks
	* @param philo Pointer to philosopher structure
	*/
void		release_forks(t_philo *philo);

/* ========================== MONITORING ================================== */

/**
	* @brief Monitor routine to check for deaths and completion
	* @param arg Pointer to table structure
	* @return NULL
	*/
void		*monitor_routine(void *arg);

/**
	* @brief Check if a philosopher has died
	* @param table Pointer to table structure
	* @return true if a philosopher died, false otherwise
	*/
bool		check_death(t_table *table);

/**
	* @brief Check if all philosophers are full
	* @param table Pointer to table structure
	* @return true if all are full, false otherwise
	*/
bool		check_all_full(t_table *table);

/* ========================== ACTIONS ===================================== */

/**
	* @brief Print philosopher action with timestamp
	* @param philo Pointer to philosopher structure
	* @param action Action message to print
	* @param color Color code for the message
	*/
void		print_action(t_philo *philo, const char *action, const char *color);

/**
	* @brief Print death message
	* @param philo Pointer to philosopher structure
	*/
void		print_death(t_philo *philo);

/* ========================== TIME UTILITIES ============================== */

/**
	* @brief Get current time in milliseconds
	* @return Current time in milliseconds
	*/
long		get_time(void);

/**
	* @brief Get elapsed time since start
	* @param start_time Start time in milliseconds
	* @return Elapsed time in milliseconds
	*/
long		get_elapsed_time(long start_time);

/**
	* @brief Precision sleep function
	* @param duration Duration to sleep in milliseconds
	*/
void		ft_usleep(long duration);

/* ========================== VALIDATION ================================== */

/**
	* @brief Validate command line arguments
	* @param argc Argument count
	* @param argv Argument vector
	* @return true if valid, false otherwise
	*/
bool		validate_args(int argc, char **argv);

/**
	* @brief Convert string to positive long
	* @param str String to convert
	* @param result Pointer to store result
	* @return true if successful, false otherwise
	*/
bool		ft_atol(const char *str, long *result);

/**
	* @brief Check if string contains only digits
	* @param str String to check
	* @return true if only digits, false otherwise
	*/
bool		is_digits(const char *str);

/* ========================== UTILITIES =================================== */

/**
	* @brief Safe getter for simulation end flag
	* @param table Pointer to table structure
	* @return true if simulation should end, false otherwise
	*/
bool		is_simulation_end(t_table *table);

/**
	* @brief Safe setter for simulation end flag
	* @param table Pointer to table structure
	* @param value Value to set
	*/
void		set_simulation_end(t_table *table, bool value);

/**
	* @brief Safe getter for philosopher's last meal time
	* @param philo Pointer to philosopher structure
	* @return Last meal time in milliseconds
	*/
long		get_last_meal_time(t_philo *philo);

/**
	* @brief Safe setter for philosopher's last meal time
	* @param philo Pointer to philosopher structure
	* @param time Time to set
	*/
void		set_last_meal_time(t_philo *philo, long time);

/**
	* @brief Safe getter for philosopher's meal count
	* @param philo Pointer to philosopher structure
	* @return Number of meals eaten
	*/
int			get_meals_eaten(t_philo *philo);

/**
	* @brief Safe increment of philosopher's meal count
	* @param philo Pointer to philosopher structure
	*/
void		increment_meals_eaten(t_philo *philo);

/* ========================== CLEANUP ==================================== */

/**
	* @brief Clean up all resources
	* @param table Pointer to table structure
	*/
void		cleanup_table(t_table *table);

/**
	* @brief Destroy all mutexes
	* @param table Pointer to table structure
	*/
void		destroy_mutexes(t_table *table);

/**
	* @brief Join all threads
	* @param table Pointer to table structure
	*/
void		join_threads(t_table *table);

/* ========================== ERROR HANDLING ============================== */

/**
	* @brief Print error message to stderr
	* @param msg Error message to print
	*/
void		print_error(const char *msg);

/**
	* @brief Print usage information
	* @param program_name Name of the program
	*/
void		print_usage(const char *program_name);

#endif
