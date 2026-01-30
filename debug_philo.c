/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_philo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marferri <marferri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 12:00:00 by marferri          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:58 by marferri         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "philo.h"

// Simple debug version to test basic functionality
int main(int argc, char **argv)
{
    if (argc != 5) {
        printf("Usage: %s <philos> <die> <eat> <sleep>\n", argv[0]);
        return 1;
    }
    
    printf("🔧 DEBUG: Starting simple test\n");
    printf("🔧 DEBUG: Args: %s %s %s %s\n", argv[1], argv[2], argv[3], argv[4]);
    
    // Simple mutex test
    pthread_mutex_t test_mutex;
    if (pthread_mutex_init(&test_mutex, NULL) != 0) {
        printf("❌ Mutex init failed\n");
        return 1;
    }
    
    printf("✅ Mutex init success\n");
    
    pthread_mutex_lock(&test_mutex);
    printf("✅ Mutex lock success\n");
    
    pthread_mutex_unlock(&test_mutex);
    printf("✅ Mutex unlock success\n");
    
    pthread_mutex_destroy(&test_mutex);
    printf("✅ Mutex destroy success\n");
    
    return 0;
}