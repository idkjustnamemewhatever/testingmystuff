// TODO Complete this file as per the instructions in the lab document
#ifndef HEADER_GUARD_MACRO_2
#define HEADER_GUARD_MACRO_2
// should be all of our header guard scopes

#include <stddef.h>   // for size_t
#include <stdbool.h>  // i wanted to test this boolean thing out, but it was giving me errors, so i switched to _Bool instead



// creating the our own data type woohoo
// definig the snake (at least one part of it) and the snake segment
struct snake_segment {
    int row;
    int column;
};

// whole snake definition stuff
struct snake {
    struct snake_segment* segments;
    size_t n_segments;
    struct snake_segment prev_tail_location;
};

// Prototypes for functions defined in snake.c 
struct snake create_snake(void);
void delete_snake(struct snake* s);
void move_snake(struct snake* s, const char* direction);
_Bool snake_colliding_with_self(const struct snake* s);
struct snake_segment get_snake_head(const struct snake* s);
void grow_snake(struct snake* s);
_Bool snake_occupies_space(const struct snake* s, int row, int column);
void find_random_empty_space(const struct snake* s, int* row, int* column);

#endif