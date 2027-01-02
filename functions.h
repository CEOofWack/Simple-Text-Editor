#ifndef FUNCTIONS_H
#define FUNCTIONS_H

int num_chars = 0;
struct winsize w;

char* start_ptr;
char* cursor;

void raw_mode();
void disable_raw_mode();
void shift_buffer_back(char* cursor);
void shift_buffer_forward(char* cursor);
void resize_handler(int signal);
void print_buffer(char* start_ptr, char* cursor);
void display_ui(char* start_ptr, char* cursor);
int add_char(char *start_ptr, char *end_ptr, char *cursor);


#endif