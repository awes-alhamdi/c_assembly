#include <stdio.h>
#include <conio.h>
#include <windows.h>

#define ROWS 20
#define COLS 40
#define MAX_LEN 200

char grid[ROWS][COLS];
unsigned char snake_x[MAX_LEN];
unsigned char snake_y[MAX_LEN];
unsigned char snake_len = 5;
unsigned char dir = 1; // 0=up,1=right,2=down,3=left

void clear_grid() {
    for(int i=0;i<ROWS;i++)
        for(int j=0;j<COLS;j++)
            grid[i][j]=' ';
}

void print_grid() {
    system("cls");
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++)
            putchar(grid[i][j]);
        putchar('\n');
    }
}

int move_snake() {
    unsigned char head_x = snake_x[0];
    unsigned char head_y = snake_y[0];
    int collision = 0;

    // Move head
    asm volatile (
        "movb %[d], %%al\n\t"
        "cmp $0, %%al\n\t"
        "je move_up\n\t"
        "cmp $1, %%al\n\t"
        "je move_right\n\t"
        "cmp $2, %%al\n\t"
        "je move_down\n\t"
        "cmp $3, %%al\n\t"
        "je move_left\n\t"
        "jmp done_move\n"
        "move_up:\n\t"
        "dec %[hy]\n\t"
        "jmp done_move\n"
        "move_right:\n\t"
        "inc %[hx]\n\t"
        "jmp done_move\n"
        "move_down:\n\t"
        "inc %[hy]\n\t"
        "jmp done_move\n"
        "move_left:\n\t"
        "dec %[hx]\n\t"
        "jmp done_move\n"
        "done_move:\n\t"
        : [hx]"+r"(head_x), [hy]"+r"(head_y)
        : [d]"r"(dir)
        : "al"
    );

    // Shift body in C (simpler than assembly in GCC)
    for(int i=snake_len-1;i>0;i--){
        snake_x[i] = snake_x[i-1];
        snake_y[i] = snake_y[i-1];
    }

    snake_x[0] = head_x;
    snake_y[0] = head_y;

    // Collision with walls
    if(head_x >= COLS || head_x < 0 || head_y >= ROWS || head_y < 0)
        collision = 1;

    return collision;
}

int main() {
    // Initialize snake
    for(int i=0;i<snake_len;i++){
        snake_x[i] = 20 - i;
        snake_y[i] = 10;
    }

    while(1){
        if(_kbhit()){
            char c=_getch();
            if(c=='z') dir=0;
            else if(c=='d') dir=1;
            else if(c=='s') dir=2;
            else if(c=='q') dir=3;
        }

        clear_grid();

        if(move_snake()){
            printf("Game Over!\n");
            break;
        }

        for(int i=0;i<snake_len;i++){
            grid[snake_y[i]][snake_x[i]]='@';
        }

        print_grid();
        Sleep(200);
    }

    return 0;
}
