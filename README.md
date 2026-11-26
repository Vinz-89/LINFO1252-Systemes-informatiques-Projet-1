part1:

gcc -O0 -pthread philosophes.c -o philosophes
./philosophes 4

gcc -O0 -pthread -DDEBUG philosophes.c -o philo_debug
./philo_debug 4



Pour visualiser à la fin
https://nafuka11.github.io/philosophers-visualizer/
