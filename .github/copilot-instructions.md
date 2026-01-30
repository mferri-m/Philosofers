# Copilot Instructions for Philosophers Project

## Project Overview
This is a **42 School Dining Philosophers** implementation solving the classic concurrency problem using pthreads and mutexes. Each philosopher is a separate thread that cycles through thinking, eating, and sleeping while competing for shared forks (mutexes).

## Architecture & Critical Components

### Core Data Flow
- **`t_table`**: Global state container with shared mutexes (`print_mutex`, `table_mutex`) and simulation control flags
- **`t_philo`**: Individual philosopher state with thread handle and fork pointers 
- **`t_fork`**: Each fork is a mutex wrapper with ID for deadlock prevention
- **Monitor Thread**: Separate thread checking for deaths and simulation completion

### Thread Synchronization Pattern
- **Deadlock Prevention**: Odd philosophers take left→right forks, even philosophers take right→left ([routine.c](src/routine.c#L47-L80))
- **Atomic Operations**: All shared state access through getter/setter functions with mutex protection ([getters.c](src/getters.c), [utils_getters.c](src/utils_getters.c))
- **Race Condition Prevention**: Double-check simulation end flag after acquiring mutexes in actions

### Critical Code Patterns
```c
// Always check simulation end after mutex locks
if (is_simulation_end(philo->table)) {
    pthread_mutex_unlock(&mutex);
    return false;
}
```
- **Time Handling**: Precision microsleep `ft_usleep()` instead of `usleep()` for accurate timing ([time.c](src/time.c))
- **Single Philosopher Edge Case**: Special handling in [main.c](src/main.c#L77-L83) since one philosopher cannot eat

## Build & Test Workflows

### Essential Make Targets
- `make` - Standard build with thread safety flags
- `make debug` - Builds with ThreadSanitizer (`-fsanitize=thread`)
- `make helgrind` - Runs valgrind's helgrind tool for race condition detection
- `make test` - Runs basic test suite via [tests/run_tests.sh](tests/run_tests.sh)

### Testing Strategy
- **External Tester**: [42-philosophers-tester/](42-philosophers-tester/) for comprehensive validation
- **Common Test Cases**: 
  - `./philo 5 800 200 200` (should never die)
  - `./philo 4 410 200 200 7` (meal limit test)
  - `./philo 1 800 200 200` (edge case - should die)

### Debug Workflow
1. Build debug version: `make debug`
2. Run with helgrind: `make helgrind` 
3. Check test suite: `bash tests/run_tests.sh`

## Project-Specific Conventions

### Code Organization
- **Separation of Concerns**: Actions, monitoring, initialization, and cleanup in separate files
- **42 Header Standard**: All files have the mandatory 42 header format
- **Doxygen Documentation**: Function prototypes include detailed parameter descriptions in [philo.h](includes/philo.h)

### Error Handling Pattern
- Boolean return values for all init/setup functions
- Proper cleanup on any failure via `cleanup_table()`
- Error messages defined as constants (e.g., `ERR_THREAD`, `ERR_MUTEX`)

### Memory Management
- Stack allocation for main `t_table` structure
- Heap allocation only for philosopher and fork arrays
- Comprehensive cleanup in [cleanup.c](src/cleanup.c) with mutex destruction

## Integration Points

### External Dependencies
- **pthreads**: Core threading library with `-pthread` compiler flag
- **sys/time.h**: For `gettimeofday()` precision timing
- **Optional**: ThreadSanitizer and Valgrind tools for debugging

### Key Interfaces
- **Philosopher Routine**: [philosopher.c](src/philosopher.c#L29) - main thread entry point
- **Monitor Routine**: [monitor.c](src/monitor.c) - death detection and completion checking
- **Fork Management**: [routine.c](src/routine.c) - deadlock-free fork acquisition

When modifying this codebase, always consider thread safety implications and test with both normal builds and sanitizers to catch race conditions.