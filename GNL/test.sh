#!/bin/bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4096 main.c get_next_line.c get_next_line_utils.c -o test
valgrind --leak-check=full --show-leak-kinds=all ./test
rm -f ./test
