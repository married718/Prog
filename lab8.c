#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIR_LEFT   0
#define DIR_RIGHT  1
#define DIR_UP     2
#define DIR_DOWN   3

#define P_FOUR     10

static int **alloc_grid(int n) {
    int **g = malloc((size_t)n * sizeof(*g));
    if (!g) { perror("malloc"); exit(1); }
    for (int i = 0; i < n; i++) {
        g[i] = calloc((size_t)n, sizeof(**g));
        if (!g[i]) { perror("calloc"); exit(1); }
    }
    return g;
}

static void free_grid(int **g, int n) {
    for (int i = 0; i < n; i++) { free(g[i]); g[i] = NULL; }
    free(g);
}

static void slide_line(int *row, int n, int *score) {
    int dst = 0;
    for (int src = 0; src < n; src++)
        if (row[src] != 0)
            row[dst++] = row[src];
    while (dst < n) row[dst++] = 0;

    dst = 0;
    for (int src = 0; src < n; src++) {
        if (src + 1 < n && row[src] != 0 && row[src] == row[src + 1]) {
            row[dst] = row[src] * 2;
            *score += row[dst];
            src++;
        } else {
            row[dst] = row[src];
        }
        dst++;
    }
    while (dst < n) row[dst++] = 0;
}

static void reverse_row(int *row, int n) {
    for (int i = 0; i < n / 2; i++) {
        int tmp = row[i];
        row[i] = row[n - 1 - i];
        row[n - 1 - i] = tmp;
    }
}

static void transpose(int **g, int n) {
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int tmp = g[i][j];
            g[i][j] = g[j][i];
            g[j][i] = tmp;
        }
}

static void apply_move(int **g, int n, int dir, int *score) {
    switch (dir) {
    case DIR_LEFT:
        for (int i = 0; i < n; i++) slide_line(g[i], n, score);
        break;
    case DIR_RIGHT:
        for (int i = 0; i < n; i++) {
            reverse_row(g[i], n);
            slide_line(g[i], n, score);
            reverse_row(g[i], n);
        }
        break;
    case DIR_UP:
        transpose(g, n);
        for (int i = 0; i < n; i++) slide_line(g[i], n, score);
        transpose(g, n);
        break;
    case DIR_DOWN:
        transpose(g, n);
        for (int i = 0; i < n; i++) {
            reverse_row(g[i], n);
            slide_line(g[i], n, score);
            reverse_row(g[i], n);
        }
        transpose(g, n);
        break;
    }
}

static void spawn_tile(int **g, int n) {
    int empties = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] == 0) empties++;
    if (empties == 0) return;

    int pick  = rand() % empties;
    int value = (rand() % 100 < P_FOUR) ? 4 : 2;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] == 0) {
                if (pick == 0) { g[i][j] = value; return; }
                pick--;
            }
}

static int has_empty(int **g, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] == 0) return 1;
    return 0;
}

static int can_merge(int **g, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (j + 1 < n && g[i][j] == g[i][j + 1]) return 1;
            if (i + 1 < n && g[i][j] == g[i + 1][j]) return 1;
        }
    return 0;
}

static int is_game_over(int **g, int n) {
    return !has_empty(g, n) && !can_merge(g, n);
}

static int is_win(int **g, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] >= 2048) return 1;
    return 0;
}

typedef struct {
    int  n;
    int *cells;
    int *scores;
    int  capacity;
    int  count;
} History;

static void history_init(History *h, int n) {
    h->n = n;
    h->cells = NULL;
    h->scores = NULL;
    h->capacity = 0;
    h->count = 0;
}

static void history_push(History *h, int **g, int score) {
    if (h->count == h->capacity) {
        int newcap = h->capacity ? h->capacity * 2 : 8;

        int *nc = realloc(h->cells, (size_t)newcap * h->n * h->n * sizeof(int));
        if (!nc) { perror("realloc"); exit(1); }
        h->cells = nc;

        int *ns = realloc(h->scores, (size_t)newcap * sizeof(int));
        if (!ns) { perror("realloc"); exit(1); }
        h->scores = ns;

        h->capacity = newcap;
    }

    int *block = h->cells + (size_t)h->count * h->n * h->n;
    for (int i = 0; i < h->n; i++)
        for (int j = 0; j < h->n; j++)
            block[i * h->n + j] = g[i][j];

    h->scores[h->count] = score;
    h->count++;
}

static int history_undo(History *h, int **g, int *score) {
    if (h->count == 0) return 0;
    h->count--;
    const int *block = h->cells + (size_t)h->count * h->n * h->n;
    for (int i = 0; i < h->n; i++)
        for (int j = 0; j < h->n; j++)
            g[i][j] = block[i * h->n + j];
    *score = h->scores[h->count];
    return 1;
}

static int history_matches_top(const History *h, int **g) {
    if (h->count == 0) return 0;
    const int *block = h->cells + (size_t)(h->count - 1) * h->n * h->n;
    for (int i = 0; i < h->n; i++)
        for (int j = 0; j < h->n; j++)
            if (block[i * h->n + j] != g[i][j]) return 0;
    return 1;
}

static void history_free(History *h) {
    free(h->cells);  h->cells  = NULL;
    free(h->scores); h->scores = NULL;
    h->capacity = h->count = 0;
}

static void print_frame(int **g, int n, int score, int moves, int can_undo) {
    printf("\033[H\033[J");
    printf("score: %d    moves: %d", score, moves);
    if (can_undo) printf("    [u] undo");
    printf("\n\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (g[i][j]) printf("%6d", g[i][j]);
            else         printf("%6s", ".");
        }
        putchar('\n');
    }
    printf("\n[w]up  [a]left  [s]down  [d]right  [u]undo  [q]quit\n> ");
    fflush(stdout);
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? atoi(argv[1]) : 4;
    if (n < 2 || n > 32) {
        fprintf(stderr, "usage: %s [size 2..32]\n", argv[0]);
        return 1;
    }
    srand((unsigned)time(NULL));

    int **grid = alloc_grid(n);
    History hist;
    history_init(&hist, n);

    int score = 0, moves = 0;
    spawn_tile(grid, n);
    spawn_tile(grid, n);

    while (1) {
        print_frame(grid, n, score, moves, hist.count > 0);

        char line[64];
        if (!fgets(line, sizeof(line), stdin)) break;
        int cmd = line[0];

        if (cmd == 'q') break;

        if (cmd == 'u') {
            if (history_undo(&hist, grid, &score)) {
                if (moves > 0) moves--;
            }
            continue;
        }

        int dir = -1;
        switch (cmd) {
        case 'a': dir = DIR_LEFT;  break;
        case 'd': dir = DIR_RIGHT; break;
        case 'w': dir = DIR_UP;    break;
        case 's': dir = DIR_DOWN;  break;
        }
        if (dir < 0) continue;

        history_push(&hist, grid, score);
        int score_before = score;

        apply_move(grid, n, dir, &score);

        if (history_matches_top(&hist, grid)) {
            hist.count--;
            score = score_before;
            continue;
        }

        moves++;
        spawn_tile(grid, n);

        if (is_win(grid, n)) {
            print_frame(grid, n, score, moves, hist.count > 0);
            printf("Победа! Плитка 2048 собрана.\n");
            break;
        }
        if (is_game_over(grid, n)) {
            print_frame(grid, n, score, moves, hist.count > 0);
            printf("Игра окончена. Итоговый счёт: %d\n", score);
            break;
        }
    }

    free_grid(grid, n);
    history_free(&hist);
    return 0;
}
