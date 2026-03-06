#include <string.h>
#include <stdlib.h>
#include <stdio.h>


// TODO Local includes
#include "snake.h"
#include "mouse.h"

void print_board(const struct snake* s, const struct mouse* m) {
	for (int i = 0; i < 10; ++i) {
		for (int j = 0; j < 10; ++j) {
			if (snake_occupies_space(s, i, j)) {
				printf("*");
			} else if (m->row == i && m->column == j) {
				printf("M");
			} else {
				printf(" ");
			}
		}
		printf("\n");
	}
}

const char* prompt_direction() {
	const char* res = NULL;
	do {
		char* user_input = NULL;
		size_t n = 0;
		ssize_t len = getline(&user_input, &n, stdin);
		if (len == -1) {
			printf("Error on getline()\n");
			free(user_input);
			exit(1);
		}
		if (len >= 1 && user_input[len - 1] == '\n') {
			user_input[len - 1] = '\0';
		}
		if (len >= 2 && user_input[len - 2] == '\r') {
			user_input[len - 2] = '\0';
		}
		if (strcmp(user_input, "a") == 0) {
			res = "left";
		} else if (strcmp(user_input, "s") == 0) {
			res = "down";
		} else if (strcmp(user_input, "d") == 0) {
			res = "right";
		} else if (strcmp(user_input, "w") == 0) {
			res = "up";
		}
		free(user_input);
	} while(!res);
	return res;
}

int main(void) {
	struct snake s = create_snake();
	struct mouse m;
	find_random_empty_space(&s, &m.row, &m.column);
	print_board(&s, &m);
	while (!snake_colliding_with_self(&s)) {
		const char* direction = prompt_direction();
		move_snake(&s, direction);
		if (s.segments[s.n_segments - 1].row == m.row &&
				s.segments[s.n_segments - 1].column == m.column) {
			grow_snake(&s);
			find_random_empty_space(&s, &m.row, &m.column);
		}
		printf("\n\n");
		print_board(&s, &m);
	}
	delete_snake(&s);
}
