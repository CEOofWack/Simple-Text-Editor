#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <stdbool.h>
#include <sys/ioctl.h>
#include <sys/signal.h>
#include "functions.c"
#include "functions.h"

/**
 * Simple Text Editor
 * 
 * (Currently) a half functional text editor.
 * Manual character changing (for now), and no concept of lines of text (continuous buffer of text for now) 
 * 
 * Supports buffer indexing using left and right arrow-keys, deletion in place with the backspace key. 
 * Supports "moving to next line" with up and down arrow-keys, actually moves cursor by terminal width, not complete yet
 * 
 * TODO: 
 * -STATUS UNKNOWN: SEGFAULT in print_buffer when dereferncing start_ptr on linux systems, investigate!
 * -num_chars does not update properly since it counts overwritten characters as well
 * -PARTIALLY DONE: add shifting buffer to make deletion more seemless
 * -PARTIALLY DONE: add logic for tab characters so they appear as multiple spaces and improve insertion between chars
 * -PARTIALLY DONE: up and down work now, buffer display logic needs adjustment slightly
 * -Clean up the code
 * 
 * FIXED: 
 * Problem: Prints whole buffer, probably not good since there could be garbage. Handle that by fixing the prev thing.
 * Fix: used calloc to zero memory with null characters (\0). Continue to investigate potential issues for now.
 * 
 * Problem: Test increment and decrement logic for left and right arrow keys, not sure if fixed.
 * Fix: moving left and right through the buffer appears to work fine, cursor stops moving at both ends, continue testing.
 * 
 * Problem: Termination at end of buffer is not ideal, add logic to handle dynamically moving the "end" in the buffer (sum like dat?).
 * Fix: End buffer with EOF, expands to -1 at compile time but I'm told it's good practice? Calloc should have taken care of any issues with garbage
 * 
 * Problem: Issue with print buffer when inserting newline inbetween characters
 * Fix: clear terminal screen after before displaying buffer, should have done this before lmao
 * 
 * Problem: Bus error when pressing tab continuously, investigate
 * Partial fix: The problem wasn't exactly this. The buffer ends with EOF at the last character, however I wasn't taking 
 * into account that that last character can get overwritten after cursor gets to the end, then the end 
 * check would fail at the next run and if the user increments the cursor the program attempts to access inaccessible memory. 
 * At that, the buffer was holding X chars and at the X-1th idx a EOF, so in reality it would actually hold X-1 chars 
 * which also isn't ideal. The fix is simply adding space for one more char to hold EOF and to run the check for the 
 * final char at the X-2th idx.
 */


int main() {
  int cond = 0;
  // Not dynamicaly growing buffer for now, only 1000 chars
  char *buff = calloc(1001, sizeof(char)); // Buffer where all characters are written/read
  if (buff == NULL){printf("Error allocating buffer\n"); return -1;}
  char *start_ptr = buff; // Pointer to the start of the buffer
  char *last_char_ptr = buff; // last character is at the start of buffer initially;
  char *end_ptr = buff + 1000; // Pointer to the end of the buffer
  *end_ptr = EOF;
  char *cursor = buff; // Cursor in buffer

  // Pointer to last character in buffer. My idea was that we can place a pointer at the last char to know how far
  // we can push a chunk of text. It ought to move forward when text_end_ptr == cursor and the cursor is moved forward,
  // decrement when chars are deleted in the chars before 
  char* text_end_ptr = cursor; 

  //pid_t p = fork();

  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

  raw_mode();

  printf("\033[?25l"); // hide terminal cursor

  while (true) {
  
    
    // right now, the re-sizing only occurs after user input. Will explore running the terminal resizing in a child process very soon
    signal(SIGWINCH, resize_handler);
    display_ui(start_ptr, cursor);
    
    
    start_ptr = buff;
    cond = add_char(start_ptr, end_ptr, cursor);

    // Do nothing
    if (cond == 10){
      continue;
    }
    // Moves cursor right
    else if (cond == 1) {
      if ((cursor + 1) == end_ptr) {
        continue;
      }
      cursor++;
      
    } 
    // Moves cursor left
    else if (cond == 2) {
      if (cursor == start_ptr) {
        continue;
      }
      cursor--;
    } 
    // Backspace received, delete character
    else if (cond == 3) {
        *cursor = '\0';
        if (cursor == start_ptr) {
          //num_chars--;
          continue;
        }
        shift_buffer_back(cursor);
        cursor--;
        num_chars--;
    }
    else if(cond == 4){
      if(cursor + w.ws_col > end_ptr){continue;}
      cursor += w.ws_col;
      continue;
    }
    else if(cond == 5){
      if(cursor - w.ws_col < start_ptr){continue;}
      cursor -= w.ws_col;
      continue;
    }
    // tab recieved
    else if (cond == 7){
      int i = 0;
      for(; i < 4; i++){
        //shift_buffer_forward(cursor);
        *(cursor + i ) = '\0';
    }   
    cursor += i;

    }
    else {
      break;
    }
  }

  disable_raw_mode();

  free(buff);
  printf("\033[H"); // send cursor home
  printf("\033[J"); // clear screen
  printf("\033[?25h"); // show cursor


  return 0;
}