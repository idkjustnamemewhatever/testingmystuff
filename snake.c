#include <string.h>
#include <stdlib.h>

// TODO Necessary local includes
#include "snake.h"
#include "mouse.h"

struct snake create_snake() {
	// TODO Implement per instructions in lab document
	struct snake s; // the don, the big boss and the one and only snake

	// initializing the previous location of the tail to be the same as the head, since the snake is just one segment long at the start
	s.prev_tail_location.row = 0;
    s.prev_tail_location.column = 0;

	// the defaul snake length 
	s.n_segments = 4;
    s.segments = malloc(sizeof(struct snake_segment) * s.n_segments); // allocating some memory for the snake body
    if (!s.segments) {
		// if malloc fails just run away
		exit(1);

	}

	// building our snake boi
	s.segments[0].row = 0; s.segments[0].column = 0;
    s.segments[1].row = 0; s.segments[1].column = 1;
    s.segments[2].row = 0; s.segments[2].column = 2;
    s.segments[3].row = 0; s.segments[3].column = 3;

	return s; // returning the snake we just made 
}

void delete_snake(struct snake* s) {
	free(s->segments);
	s->n_segments = 0;
	s->segments = NULL;
}

void move_snake(struct snake* s, const char* direction) {
	if (s->n_segments == 0) {
		return;
	}

	s->prev_tail_location = s->segments[0];

	for (size_t i = 0; i < s->n_segments - 1; ++i) {
		s->segments[i] = s->segments[i+1];
	}

	if (strcmp(direction, "left") == 0) {
		--(s->segments[s->n_segments - 1].column);
	} else if (strcmp(direction, "right") == 0) {
		++(s->segments[s->n_segments - 1].column);
	} else if (strcmp(direction, "up") == 0) {
		--(s->segments[s->n_segments - 1].row);
	} else {
		++(s->segments[s->n_segments - 1].row);
	}

	s->segments[s->n_segments - 1].row += 10;
	s->segments[s->n_segments - 1].row %= 10;
	s->segments[s->n_segments - 1].column += 10;
	s->segments[s->n_segments - 1].column %= 10;
}

_Bool snake_colliding_with_self(const struct snake* s) {
	int head_row = s->segments[s->n_segments - 1].row;
	int head_column = s->segments[s->n_segments - 1].column;
	for (size_t i = 0; i < s->n_segments - 1; ++i) {
		if (s->segments[i].row == head_row &&
				s->segments[i].column == head_column) {
			return 1;
		}
	}
	return 0;
}

struct snake_segment get_snake_head(const struct snake* s) {
	return s->segments[s->n_segments - 1];
}

void grow_snake(struct snake* s) {
	s->segments = realloc(
		s->segments,
		sizeof(struct snake_segment) * (s->n_segments + 1)
	);
	for (size_t i = s->n_segments; i >= 1; --i) {
		s->segments[i] = s->segments[i-1];
	}
	s->segments[0] = s->prev_tail_location;
	++s->n_segments;
}

_Bool snake_occupies_space(const struct snake* s, int row, int column) {
	for (size_t i = 0; i < s->n_segments; ++i) {
		if (s->segments[i].row == row && s->segments[i].column == column) {
			return 1;
		}
	}
	return 0;
}

void find_random_empty_space(const struct snake* s, int* row, int* column) {
	do {
		*row = rand() % 10;
		*column = rand() % 10;
	} while (snake_occupies_space(s, *row, *column));
}
