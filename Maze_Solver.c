#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 50
#define MAX_STACK (MAX_SIZE * MAX_SIZE * 4)
#define TIME_LIMIT_SEC 600.0 /* 10 دقائق */
typedef struct {
    int r;
    int c;
    int dir; /* 0: أسفل, 1: يمين, 2: أعلى, 3: يسار */
} Frame;

typedef struct {
    int r;
    int c;
} Point;

static const int DR[4] = { 1, 0, -1, 0 };
static const int DC[4] = { 0, 1,  0, -1 };
void printMaze(int R, int C, char maze[R][C]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}
// Task 1: Recursive Implementation 
int isPathExists(int R, int C, char maze[R][C], int r, int c) {
    if (r < 0 || r >= R || c < 0 || c >= C) {
        return 0;
    }

    if (maze[r][c] == '1' || maze[r][c] == '*') {
        return 0;
    }

    if (maze[r][c] == 'E') {
        return 1;
    }

    char original = maze[r][c];
    if (original == '0') {
        maze[r][c] = '*';
    }

    if (isPathExists(R, C, maze, r + 1, c) ||
        isPathExists(R, C, maze, r, c + 1) ||
        isPathExists(R, C, maze, r - 1, c) ||
        isPathExists(R, C, maze, r, c - 1)) {
        return 1;
    }

    /* Backtracking: إرجاع الخلية إذا لم تؤدِّ إلى مخرج */
    if (original == '0') {
        maze[r][c] = '0';
    }

    return 0;
}
/* 2. النسخة التكرارية بالـ Stack (Iterative بدون Recursion) */
int isPathExistsIter(int R, int C, char maze[R][C], int startR, int startC) {
    int visited[MAX_SIZE][MAX_SIZE] = {0};
    Point parent[MAX_SIZE][MAX_SIZE];
    Frame stack[MAX_STACK];
    int top = 0;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            parent[i][j].r = -1;
            parent[i][j].c = -1;
        }
    }

    visited[startR][startC] = 1;
    stack[top++] = (Frame){ startR, startC, 0 };

    int found = 0;
    int endR = -1, endC = -1;

    while (top > 0) {
        Frame *curr = &stack[top - 1];
        int r = curr->r;
        int c = curr->c;

        if (maze[r][c] == 'E') {
            found = 1;
            endR = r;
            endC = c;
            break;
        }

        int moved = 0;
        while (curr->dir < 4) {
            int d = curr->dir++;
            int nr = r + DR[d];
            int nc = c + DC[d];

            if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                maze[nr][nc] != '1' && !visited[nr][nc]) {
                visited[nr][nc] = 1;
                parent[nr][nc] = (Point){ r, c };
                if (top < MAX_STACK) {
                    stack[top++] = (Frame){ nr, nc, 0 };
                    moved = 1;
                    break;
                }
            }
        }

        if (!moved) {
            top--;
        }
    }

    if (!found) {
        return 0;
    }

    /* تعليم المسار بـ '*' مع الحفاظ على 'S' و 'E' */
    int r = endR, c = endC;
    while (r != -1 && c != -1) {
        if (maze[r][c] == '0') {
            maze[r][c] = '*';
        }
        Point p = parent[r][c];
        r = p.r;
        c = p.c;
    }

    return 1;
}

void copyMaze(int R, int C, char src[R][C], char dst[R][C]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            dst[i][j] = src[i][j];
        }
    }
}
int main(int argc, char *argv[]) {
    int displayEnabled = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--display") == 0) {
            displayEnabled = 1;
        }
    }

    int R = 0, C = 0;
    printf("Enter number of rows and columns (1..%d): ", MAX_SIZE);
    if (scanf("%d %d", &R, &C) != 2 || R <= 0 || C <= 0 ||
        R > MAX_SIZE || C > MAX_SIZE) {
        printf("Invalid dimensions.\n");
        return 1;
    }

    if (argc == 1) {
        int opt = 0;
        printf("Enable display? (1 = yes, 0 = no): ");
        if (scanf("%d", &opt) == 1 && opt == 1) {
            displayEnabled = 1;
        }
    }

    char baseMaze[R][C];
    int startR = -1, startC = -1, hasExit = 0;

    printf("Enter maze cells (S: start, E: exit, 0: empty, 1: wall):\n");
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            char ch;
            int valid = 0;
            do {
                if (scanf(" %c", &ch) != 1) return 1;
                if (ch == 'S' || ch == 'E' || ch == '0' || ch == '1') {
                    valid = 1;
                } else {
                    printf("Invalid cell '%c'. Use S, E, 0, or 1: ", ch);
                }
            } while (!valid);

            baseMaze[i][j] = ch;
            if (ch == 'S' && startR == -1) {
                startR = i;
                startC = j;
            } else if (ch == 'E') {
                hasExit = 1;
            }
        }
    }

    if (startR == -1 || !hasExit) {
        printf("Maze must contain both 'S' and 'E'.\n");
        return 1;
    }

    char mazeRec[R][C];
    char mazeIter[R][C];
    copyMaze(R, C, baseMaze, mazeRec);
    copyMaze(R, C, baseMaze, mazeIter);

    /* 1. قياس النسخة التكرارية */
    clock_t t0 = clock();
    int foundRec = isPathExists(R, C, mazeRec, startR, startC);
    clock_t t1 = clock();
    double timeRec = (double)(t1 - t0) / CLOCKS_PER_SEC;

    if (timeRec > TIME_LIMIT_SEC) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        return 1;
    }

    printf("\n[Recursive]\n");
    if (foundRec) {
        printf("A path exists from start to destination. (CPU time: %.6f s)\n", timeRec);
    } else {
        printf("No path exists from start to destination. (CPU time: %.6f s)\n", timeRec);
    }
    if (displayEnabled) {
        printMaze(R, C, mazeRec);
    }

    /* 2. قياس النسخة التكرارية بالـ Stack */
    clock_t t2 = clock();
    int foundIter = isPathExistsIter(R, C, mazeIter, startR, startC);
    clock_t t3 = clock();
    double timeIter = (double)(t3 - t2) / CLOCKS_PER_SEC;

    if (timeIter > TIME_LIMIT_SEC) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        return 1;
    }

    printf("\n[Iterative - Explicit Stack]\n");
    if (foundIter) {
        printf("A path exists from start to destination. (CPU time: %.6f s)\n", timeIter);
    } else {
        printf("No path exists from start to destination. (CPU time: %.6f s)\n", timeIter);
    }
    if (displayEnabled) {
        printMaze(R, C, mazeIter);
    }

    printf("\nPerformance comparison: Recursive = %.6f s | Iterative = %.6f s\n", timeRec, timeIter);

    return 0;
}  