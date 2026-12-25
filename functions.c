#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <stdbool.h>
#include <sys/ioctl.h>
#include <sys/signal.h>
#include <sys/types.h>
#include "functions.h"



// Function that enables "raw mode" by configuring the terminal enviroment using functions from the terimios.h header file
void raw_mode() {
  struct termios current_mode;
  tcgetattr(STDIN_FILENO, & current_mode);
  current_mode.c_lflag &= ~(ECHO);
  current_mode.c_lflag &= ~(ICANON);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &current_mode);
}

// Function that disables "raw mode" by re-configuring the terminal enviroment using functions from the terimios.h header file
void disable_raw_mode() {
  struct termios current_mode;
  tcgetattr(STDIN_FILENO, & current_mode);
  current_mode.c_lflag |= (ECHO);
  current_mode.c_lflag |= (ICANON);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &current_mode);
}

// Shifts buffer back after backspace pressed. 
void shift_buffer_back(char* cursor){
  char* temp = cursor;
  while (true){
    if(*(temp + 1) == EOF){
      *temp = '\0';
      return;
    }
    *(temp) = *(temp + 1);
    temp++;
  }

}

// INCOMPLETE: Shifts buffer forwards after spacebar pressed. 
// Not sure yet how to check that the chunk of text we shift forward is not pushed past the final elem in buffer
void shift_buffer_forward(char* cursor){
  char* temp = cursor;
  while (true){
    if(*(temp) == EOF){
      return;
    }
    *(temp + 1) = *(temp);
    temp++;
  }

}

void resize_handler(int signal){
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

}

// Prints the entire buffer 
void print_buffer(char* start_ptr, char* cursor){
    
    while (*start_ptr != EOF) { 
      if (start_ptr == cursor){
        if(*start_ptr == '\0' || *start_ptr == ' ' || *start_ptr == '\x1B'){
            printf("█"); // cursor is represented by inverted char
            start_ptr++;
            continue;
        }
        else if ( *start_ptr == '\n'){
          printf("\n");
          printf("\033[7m\\n\033[m");
          start_ptr++;
          continue;

        }
        printf("\033[7m%c\033[m", *start_ptr); // cursor is represented by inverted char
        start_ptr++;
        continue;
      }
      if (*start_ptr == ' ' || *start_ptr == '\0') {
        printf("%c", ' ');
        start_ptr++;
        continue;
      }
      printf("%c", *start_ptr); 
      start_ptr++;
    }
}

// Display the terminal UI and formatting
void display_ui(char* start_ptr, char* cursor){
  printf("\033[J"); // clear screen
    printf("\033[H"); // send cursor top left (terminal home)
    printf("\033[J"); // clear screen

    printf("\033[7mSIMPLE TEXT EDITOR - V1\033[m");//23 chars long
    
    for(int i = 0; i < (w.ws_col-23); i++){
      printf("\033[7m \033[m");
    }

    printf("\033[3H"); // send cursor to program output home (Starts 3rd row)
    
    print_buffer(start_ptr, cursor);
    printf("\033[3H"); // send cursor to program output home (Starts 3rd row)
}


// Function that handles user input and buffer writing
int add_char(char *start_ptr, char *end_ptr, char *cursor) {
  char c, z;
  z = getchar();

  if (z == '`') {
    return 0;
  } 
  else if (z == '\t'){ //tab clears the next 4 character for now, fix shift_buffer_forward() to make work
    return 7;
  }
  // ESC character received, begin check for escape sequence
  else if (z == '\x1B') {
    // seems these two getchar calls move the stdin cursor past [ and the next letter, they both get ignored on the next read call run
    getchar(); // ignore [
    c = getchar();
    switch (c) {
    
    case 'A':
      return 5; // Move cursor up, not entirley finished
    case 'B':
      return 4; // Move cursor down, not entirley finished
    case 'C':
      return 1; // Moves cursor right
    case 'D':
      return 2; // Moves cursor left

    default:
      return 10;
    }
  } 
  // Backspace received, delete character
  else if(z == '\x7F'){
    return 3;
  }
  else {
    *cursor = z;
    num_chars++;
    return 1;

  }
}