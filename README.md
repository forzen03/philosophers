
# philo

A 42 school project that simulates the Dining Philosophers problem using multithreading and mutexes in C.

## Description

**philo** is a concurrency project that simulates the classic Dining Philosophers problem. The goal is to manage a set of philosophers who alternate between eating, sleeping, and thinking, using a limited number of forks (shared resources) without causing deadlocks or starvation.

The project demonstrates thread synchronization, deadlock avoidance, and timing precision using POSIX threads and mutexes.

### Key Features

- **Input validation** — checks for valid arguments and edge cases
- **Thread-safe** — uses pthreads and mutexes for synchronization
- **Deadlock avoidance** — staggered start and careful fork acquisition
- **Death monitoring** — a separate thread checks for philosopher starvation
- **Optional meal limit** — simulation can stop after a set number of meals

## Simulation Rules

| Rule | Description |
|------|-------------|
| Eating | A philosopher must pick up both left and right forks to eat |
| Sleeping | After eating, the philosopher sleeps for a set time |
| Thinking | After sleeping, the philosopher thinks |
| Death | If a philosopher doesn't eat in time, they die and the simulation ends |
| Meal limit | (Optional) Simulation ends if all philosophers eat enough times |

## Build

```bash
cd philo
make

# Clean object files
make clean

# Full clean (objects + executable)
make fclean

# Rebuild
make re
```

## Usage

```bash
# Run the simulation
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

### Arguments

| Argument | Description |
|----------|-------------|
| `number_of_philosophers` | Number of philosophers (and forks) |
| `time_to_die` | Time (ms) before a philosopher dies if not eating |
| `time_to_eat` | Time (ms) a philosopher spends eating |
| `time_to_sleep` | Time (ms) a philosopher spends sleeping |
| `number_of_times_each_philosopher_must_eat` | *(Optional)* End simulation when all have eaten this many times |

### Examples

```bash
# 5 philosophers, 800ms to die, 200ms to eat, 200ms to sleep
./philo 5 800 200 200

# 4 philosophers, each must eat 7 times
./philo 4 410 200 200 7

# Single philosopher (will die - cannot eat with only one fork)
./philo 1 800 200 200
```

## Project Structure

```
philo/
├── main.c             # Entry point, argument parsing
├── parsing.c          # Input validation
├── initialize.c       # Mutex and philosopher initialization
├── threads.c          # Thread creation and management
├── routines.c         # Philosopher routine (eat, sleep, think)
├── actions.c          # Actions implementation
├── actions_utils.c    # Helper functions for actions
├── monitor_thread.c   # Death monitoring thread
├── ft_atoi.c          # String to integer conversion
├── philo.h            # Header file
├── Makefile           # Build system
```

## Algorithm Overview

1. **Input parsing & validation** — arguments are checked and stored
2. **Initialization** — mutexes and philosopher structs are set up
3. **Thread creation** — one thread per philosopher, plus a monitor thread
4. **Philosopher routine** — each philosopher alternates eating, sleeping, and thinking
5. **Fork management** — mutexes prevent simultaneous fork use
6. **Monitoring** — a separate thread checks for death or meal completion
7. **Termination** — simulation ends on death or when all have eaten enough

## Author

**njaradat** — 42 School
