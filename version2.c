#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <stdbool.h>


/*This is version two, with arrays of arrays. Probably more akin to actual text ediors. Still needs work.*/


#define LINESIZE 100


int num_chars = 0;
int cursor_position = 0;
int current_line = 0;



void raw_mode(){
    struct termios current_mode;
    tcgetattr(STDIN_FILENO, &current_mode);
    current_mode.c_lflag &= ~(ECHO);
    current_mode.c_lflag &= ~(ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &current_mode);
}

void disable_raw_mode(){
    struct termios current_mode;
    tcgetattr(STDIN_FILENO, &current_mode);
    current_mode.c_lflag |= (ECHO);
    current_mode.c_lflag |= (ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &current_mode);
}

// Prints the entire buffer 
void print_buffer(char* start_ptr, char** buff, char* cursor){
    char *temp = start_ptr;
    for (int i = 1; i < 11; i++){
        for(int z = 0; z < 100; z++){
            //if (cursor == (temp + z)){printf("\033[7m%c\033[m", *(temp + z));}
            printf("%c", *(temp + z));
        }
        printf("\n");
        if (i != 10){temp = *(buff + i);}
    }
    
}
void display_ui(char* start_ptr, char** buff, char* cursor){
    printf("\033[J"); // clear screen
    printf("\033[H"); // send cursor top left (terminal home)
    printf("\033[J"); // clear screen

    printf("\033[7mSIMPLE TEXT EDITOR - V2\033[m");//23 chars long
    
    /*for(int i = 0; i < (w); i++){
      printf("\033[7m \033[m");
    }*/

    printf("\033[3H"); // send cursor to program output home (Starts 3rd row)
    
    print_buffer(start_ptr, buff, cursor);
}

int add_char(char**buff, char** cursor, char* start_ptr){
    char c, z;
    z = getchar();
    if (z == '`'){return 0;}

    else if (z == '\n'){
        if (current_line != 9){
            current_line++;
            *cursor = *(buff + current_line) + cursor_position;
        }
        return 1;
    }
    else if (z == '\x1B'){
        getchar(); 
        c = getchar();
     switch (c)
        {
        case 'A':
            if (current_line > 0){
                current_line--;
                *cursor = *(buff + current_line) + cursor_position;
            }
            return 1;
        case 'B':
            if (current_line < 9){
                current_line++;
                *cursor = *(buff + current_line)+ cursor_position;
            }
            return 1;
        case 'C':
            if(cursor_position != 99){
                cursor_position++;
                *cursor = *(buff + current_line) + cursor_position;
            }
            return 1;
        case 'D':
            if(cursor_position != 0){
                cursor_position--;
                *cursor = *(buff + current_line)+ cursor_position;

            }
            return 1;
        
        default:
            return 1;
        }
   }
   else {
    **cursor = z;
    if(cursor_position != 99){
        cursor_position++;
        *cursor = *(buff + current_line) + cursor_position;
    }
    return 1;
   }
}

int main() {
    int cond = 0;
    char **buff = malloc(sizeof(char*) * 10);
    char **temp = buff;
    for (int i = 0; i < 10; i++){
        *temp = calloc(LINESIZE, sizeof(char));
        temp++;
    }
    char *start_ptr = *buff;
    char *cursor = *buff;


    raw_mode();

    printf("\033[?25l");
    printf("\033[J"); // clear screen
    printf("\033[H"); // send cursor top left (terminal home)

while (true) {
    start_ptr = *buff;
    display_ui(start_ptr, buff, cursor);
    
    cond = add_char(buff, &cursor, start_ptr);
    if (!cond){break;}

  }

    disable_raw_mode();

    
    temp = buff;
    for (int i = 0; i < 10; i++){
        free(*temp);
        temp++;
    }

    free(buff);

    temp = NULL;
    buff = NULL;

    printf("\033[H"); // send cursor home
    printf("\033[J"); // clear screen
    printf("\033[?25h"); // show cursor

    return 0;
 }
