part1:

gcc -O0 -pthread philosophes.c -o philosophes
./philosophes 4

gcc -O0 -pthread -DDEBUG philosophes.c -o philo_debug
./philo_debug 4
