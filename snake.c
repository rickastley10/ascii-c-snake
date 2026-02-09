#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 20
#define H 15
#define MAX (W * H)

typedef struct {
    int x, y;
} Point;

Point snake[MAX];
int length = 3;
int dx = 1, dy = 0;
Point food;
int gameover = 0;

void spawn_food(void) {
    int ok, i;
    do {
        ok = 1;
        food.x = rand() % W;
        food.y = rand() % H;
        for (i = 0; i < length; i++) {
            if (snake[i].x == food.x && snake[i].y == food.y) {
                ok = 0;
                break;
            }
        }
    } while (!ok);
}

void draw(void) {
    int x, y, i, printed;

    for (y = -1; y <= H; y++) {
        for (x = -1; x <= W; x++) {
            if (y == -1 || y == H || x == -1 || x == W) {
                putchar('#');
            } else if (x == food.x && y == food.y) {
                putchar('*');
            } else {
                printed = 0;
                for (i = 0; i < length; i++) {
                    if (snake[i].x == x && snake[i].y == y) {
                        putchar(i == 0 ? 'O' : 'o');
                        printed = 1;
                        break;
                    }
                }
                if (!printed) putchar(' ');
            }
        }
        putchar('\n');
    }
}

void update(void) {
    int i;
    Point next;

    next.x = snake[0].x + dx;
    next.y = snake[0].y + dy;

    if (next.x < 0 || next.y < 0 || next.x >= W || next.y >= H) {
        gameover = 1;
        return;
    }

    for (i = 0; i < length; i++) {
        if (snake[i].x == next.x && snake[i].y == next.y) {
            gameover = 1;
            return;
        }
    }

    for (i = length; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    snake[0] = next;

    if (next.x == food.x && next.y == food.y) {
        length++;
        spawn_food();
    }
}

int main(void) {
    int i;
    char c;

    srand((unsigned)time(NULL));

    for (i = 0; i < length; i++) {
        snake[i].x = W / 2 - i;
        snake[i].y = H / 2;
    }

    spawn_food();

    while (!gameover) {
        draw();

        printf("Move (WASD, q to quit): ");
        scanf(" %c", &c);

        if (c == 'q') break;
        if (c == 'w') { dx = 0; dy = -1; }
        if (c == 's') { dx = 0; dy = 1; }
        if (c == 'a') { dx = -1; dy = 0; }
        if (c == 'd') { dx = 1; dy = 0; }

        update();
    }

    printf("\nGame Over! Length: %d\n", length);
    return 0;
}
