#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR "cls"
    void pause_ms(int ms) { Sleep(ms); }
#else
    #include <unistd.h>
    #define CLEAR "clear"
    void pause_ms(int ms) { usleep(ms * 1000); }
#endif

/* =============================================================================
   SECTION 2 - CONSTANTS AND MACROS
============================================================================= */

#define MAX_SIZE 41

#define WALL     '#'
#define PATH     ' '
#define VISITED  '.'
#define DEAD     'x'
#define SOLUTION '*'
#define START    'S'
#define END      'E'

#define SYM_WALL       "⏹️"
#define SYM_VISITED    "❄ "
#define SYM_DEAD       "❌"
#define SYM_SOLUTION   "✅"
#define SYM_START      "☢️"
#define SYM_END        "☣️"
#define SYM_PATH_CON   "  "
#define SYM_PATH_TXT   "▫️"

/* =============================================================================
   SECTION 3 - STRUCTS
============================================================================= */

typedef struct {
    int row;
    int col;
} Point;

/* =============================================================================
   SECTION 4 - GLOBAL VARIABLES
============================================================================= */

char grid[MAX_SIZE][MAX_SIZE];
int  mazeSize;
int  animSpeed;

/* =============================================================================
   SECTION 5 - FUNCTION PROTOTYPES
============================================================================= */

void  initGrid();
void  renderGrid(Point start, Point end);
int   isValid(int row, int col);
void  generateMaze(int row, int col);
void  shuffleDirections(int dirs[][2], int n);
void  solveMaze(Point start, Point end);
void  saveToFile(Point start, Point end, Point *path, int pathLen);
Point getUserPoint(const char *label);
int   getOddNumber(const char *prompt, int min, int max);

/* =============================================================================
   SECTION 6 - MODULE: GRID
============================================================================= */

void initGrid() {
    for (int r = 0; r < mazeSize; r++) {
        for (int c = 0; c < mazeSize; c++) {
            grid[r][c] = WALL;
        }
    }
}

void renderGrid(Point start, Point end) {
    for (int r = 0; r < mazeSize; r++) {
        for (int c = 0; c < mazeSize; c++) {
            if      (r == start.row && c == start.col) printf(SYM_START);
            else if (r == end.row   && c == end.col)   printf(SYM_END);
            else if (grid[r][c] == WALL)               printf(SYM_WALL);
            else if (grid[r][c] == VISITED)            printf(SYM_VISITED);
            else if (grid[r][c] == DEAD)               printf(SYM_DEAD);
            else if (grid[r][c] == SOLUTION)           printf(SYM_SOLUTION);
            else                                       printf(SYM_PATH_CON);
        }
        printf("\n");
    }
}

int isValid(int row, int col) {
    return (row > 0 && row < mazeSize - 1 &&
            col > 0 && col < mazeSize - 1);
}

/* =============================================================================
   SECTION 7 - MODULE: GENERATOR
============================================================================= */

void shuffleDirections(int dirs[][2], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j      = rand() % (i + 1);
        int tmpR   = dirs[i][0];  int tmpC   = dirs[i][1];
        dirs[i][0] = dirs[j][0];  dirs[i][1] = dirs[j][1];
        dirs[j][0] = tmpR;        dirs[j][1] = tmpC;
    }
}

void generateMaze(int row, int col) {
    grid[row][col] = PATH;

    static int frameCount = 0;
    if (++frameCount % 3 == 0) {
        system(CLEAR);
        printf("Generating maze...\n\n");
        Point s = {1, 1};
        Point e = {mazeSize - 2, mazeSize - 2};
        renderGrid(s, e);
        pause_ms(animSpeed);
    }

    int dirs[4][2] = { {-2,0}, {2,0}, {0,-2}, {0,2} };
    shuffleDirections(dirs, 4);

    for (int i = 0; i < 4; i++) {
        int newRow = row + dirs[i][0];
        int newCol = col + dirs[i][1];

        if (isValid(newRow, newCol) && grid[newRow][newCol] == WALL) {
            grid[row + dirs[i][0] / 2][col + dirs[i][1] / 2] = PATH;
            generateMaze(newRow, newCol);
        }
    }
}

/* =============================================================================
   SECTION 8 - MODULE: SOLVER
============================================================================= */

void solveMaze(Point start, Point end) {
    int   visited[MAX_SIZE][MAX_SIZE] = {0};
    Point stack[MAX_SIZE * MAX_SIZE];
    int   top = 0, cellsExplored = 0, deadEnds = 0, found = 0;
    int   dirs[4][2] = { {-1,0}, {1,0}, {0,-1}, {0,1} };

    stack[top++] = start;
    visited[start.row][start.col] = 1;

    while (top > 0 && !found) {
        Point current = stack[top - 1];

        if (current.row == end.row && current.col == end.col) {
            found = 1;
            break;
        }

        int movedForward = 0;
        for (int i = 0; i < 4; i++) {
            int nr = current.row + dirs[i][0];
            int nc = current.col + dirs[i][1];

            if (isValid(nr, nc) && grid[nr][nc] != WALL && !visited[nr][nc]) {
                visited[nr][nc] = 1;
                stack[top++] = (Point){nr, nc};

                if (grid[nr][nc] != START && grid[nr][nc] != END)
                    grid[nr][nc] = VISITED;

                system(CLEAR);
                printf("Solving... (exploring)\n\n");
                renderGrid(start, end);
                pause_ms(animSpeed * 2);
                cellsExplored++;
                movedForward = 1;
                break;
            }
        }

        if (!movedForward) {
            if (grid[current.row][current.col] != START &&
                grid[current.row][current.col] != END)
                grid[current.row][current.col] = DEAD;

            top--;
            deadEnds++;

            system(CLEAR);
            printf("Solving... (backtracking)\n\n");
            renderGrid(start, end);
            pause_ms(animSpeed);
        }
    }

    if (found) {
        for (int i = 0; i < top; i++)
            if (grid[stack[i].row][stack[i].col] != START &&
                grid[stack[i].row][stack[i].col] != END)
                grid[stack[i].row][stack[i].col] = SOLUTION;

        system(CLEAR);
        printf("╔══════════════════════════════╗\n");
        printf("║         PATH FOUND!          ║\n");
        printf("╚══════════════════════════════╝\n\n");
        renderGrid(start, end);

        printf("\n┌─ Stats ──────────────────────┐\n");
        printf("│ Path length   : %-12d │\n", top);
        printf("│ Cells explored: %-12d │\n", cellsExplored);
        printf("│ Dead ends hit : %-12d │\n", deadEnds);
        printf("└──────────────────────────────┘\n");
        printf("  %s=Start  %s=End  %s=Path  %s=Explored  %s=Dead end\n\n",
               SYM_START, SYM_END, SYM_SOLUTION, SYM_VISITED, SYM_DEAD);

        char save;
        printf("Save to file? (y/n): ");
        scanf(" %c", &save);
        if (save == 'y' || save == 'Y')
            saveToFile(start, end, stack, top);
    } else {
        system(CLEAR);
        printf("╔══════════════════════════════╗\n");
        printf("║       NO PATH EXISTS!        ║\n");
        printf("╚══════════════════════════════╝\n\n");
        renderGrid(start, end);
        printf("\nTry different coordinates.\n\n");
    }
}

/* =============================================================================
   SECTION 9 - MODULE: FILE I/O
============================================================================= */

void saveToFile(Point start, Point end, Point *path, int pathLen) {
    FILE *fp = fopen("dfs_pathfinder_output.txt", "w");
    if (fp == NULL) { printf("Error: could not create file.\n"); return; }

    fprintf(fp, "\xEF\xBB\xBF");
    fprintf(fp, "DFS Pathfinder -- Output\n");
    fprintf(fp, "========================\n");
    fprintf(fp, "Size : %dx%d\n", mazeSize, mazeSize);
    fprintf(fp, "Start: (%d,%d)  End: (%d,%d)\n\n", start.row, start.col, end.row, end.col);
    fprintf(fp, "Legend: %s=Start %s=End %s=Wall %s=Path %s=Explored %s=Dead End %s=Unexplored\n\n",
            SYM_START, SYM_END, SYM_WALL, SYM_SOLUTION, SYM_VISITED, SYM_DEAD, SYM_PATH_TXT);

    for (int r = 0; r < mazeSize; r++) {
        for (int c = 0; c < mazeSize; c++) {
            if      (r == start.row && c == start.col) fprintf(fp, "%s", SYM_START);
            else if (r == end.row   && c == end.col)   fprintf(fp, "%s", SYM_END);
            else if (grid[r][c] == WALL)               fprintf(fp, "%s", SYM_WALL);
            else if (grid[r][c] == VISITED)            fprintf(fp, "%s", SYM_VISITED);
            else if (grid[r][c] == DEAD)               fprintf(fp, "%s", SYM_DEAD);
            else if (grid[r][c] == SOLUTION)           fprintf(fp, "%s", SYM_SOLUTION);
            else                                       fprintf(fp, "%s", SYM_PATH_TXT);
        }
        fprintf(fp, "\n");
    }

    fprintf(fp, "\nSolution path (%d steps):\n", pathLen);
    for (int i = 0; i < pathLen; i++)
        fprintf(fp, "  Step %2d: row %d, col %d\n", i + 1, path[i].row, path[i].col);

    fclose(fp);
    printf("Saved to dfs_pathfinder_output.txt\n\n");
}

/* =============================================================================
   SECTION 10 - MODULE: INPUT
============================================================================= */

Point getUserPoint(const char *label) {
    Point p;
    int valid = 0;
    while (!valid) {
        printf("  %s row (1 to %d, odd): ", label, mazeSize - 2);
        scanf("%d", &p.row);
        printf("  %s col (1 to %d, odd): ", label, mazeSize - 2);
        scanf("%d", &p.col);

        if (p.row >= 1 && p.row <= mazeSize - 2 &&
            p.col >= 1 && p.col <= mazeSize - 2 &&
            grid[p.row][p.col] == PATH) {
            valid = 1;
        } else {
            printf("\n  Invalid. Must be on an open cell.\n");
            printf("  Tip: odd numbers (1, 3, 5...) are always open.\n\n");
        }
    }
    return p;
}

int getOddNumber(const char *prompt, int min, int max) {
    int n;
    do {
        printf("%s", prompt);
        scanf("%d", &n);
        if (n < min || n > max) printf("  Must be between %d and %d.\n", min, max);
        else if (n % 2 == 0)    printf("  Must be an odd number.\n");
    } while (n < min || n > max || n % 2 == 0);
    return n;
}

/* =============================================================================
   SECTION 11 - MAIN
============================================================================= */

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    srand(time(NULL));
    char again = 'y';

    while (again == 'y' || again == 'Y') {
        system(CLEAR);
        printf("╔══════════════════════════════╗\n");
        printf("║  DFS Pathfinder -- Solver    ║\n");
        printf("╚══════════════════════════════╝\n\n");

        mazeSize = getOddNumber("Enter maze size (odd, 11-41): ", 11, 41);

        printf("\nAnimation speed:\n");
        printf("  1: fast\n  2: medium\n  3: slow\n");
        printf("Choice: ");
        int sc;
        scanf("%d", &sc);
        animSpeed = (sc == 3) ? 80 : (sc == 2) ? 30 : 5;

        initGrid();
        generateMaze(1, 1);

        Point dummyS = {1, 1};
        Point dummyE = {mazeSize - 2, mazeSize - 2};
        system(CLEAR);
        printf("Maze generated!\n\n");
        renderGrid(dummyS, dummyE);

        printf("\nEnter START point:\n");
        Point start = getUserPoint("Start");

        printf("\nEnter END point:\n");
        Point end = getUserPoint("End");

        printf("\nSolving...\n");
        pause_ms(600);
        solveMaze(start, end);

        printf("Play again? (y/n): ");
        scanf(" %c", &again);
    }

    printf("\nThanks for using DFS Pathfinder!\n");
    return 0;
}
