/*
 * snakes_and_ladders.c (C89 Compatible)
 * All variables declared before statements/loops.
 *
 * Compile:
 *   gcc -Wall -std=c89 -pedantic -O2 -o s_and_l snakes_and_ladders.c
 *
 * Run:
 *   ./s_and_l
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 100
#define ROWS 10
#define COLS 10
#define MAX_PLAYERS 10

int mapping[BOARD_SIZE + 1];
int players[MAX_PLAYERS];
char player_names[MAX_PLAYERS][32];
int num_players;

void flush_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void print_legend(void) {
    printf("Legend: S = snake head, L = ladder bottom\n");
    printf("Players: P1,P2,...\n\n");
}

void print_board(void) {
    int row, col;
    int p, idx, base, hasPlayer;
    char cell[64];
    char players_here[32];
    char tmp[8];

    printf("\n+----- Snakes & Ladders Board -----+\n");

    for (row = 0; row < ROWS; ++row) {
        base = BOARD_SIZE - row * COLS;

        for (col = 0; col < COLS; ++col) {

            if (row % 2 == 0) {
                idx = base - col;
            } else {
                idx = base - (COLS - 1 - col);
            }

            hasPlayer = 0;
            players_here[0] = '\0';

            for (p = 0; p < num_players; ++p) {
                if (players[p] == idx) {
                    if (hasPlayer) {
                        strcat(players_here, ",");
                    }
                    sprintf(tmp, "P%d", p + 1);
                    strcat(players_here, tmp);
                    hasPlayer = 1;
                }
            }

            if (hasPlayer) {
                sprintf(cell, "%3d(%s)", idx, players_here);
            } else if (mapping[idx] != 0 && mapping[idx] < idx) {
                sprintf(cell, "%3d(S->%d)", idx, mapping[idx]);
            } else if (mapping[idx] != 0 && mapping[idx] > idx) {
                sprintf(cell, "%3d(L->%d)", idx, mapping[idx]);
            } else {
                sprintf(cell, "%3d     ", idx);
            }

            printf("|%s", cell);
        }
        printf("|\n");
    }
    printf("+----------------------------------+\n\n");
}

int roll_dice(void) {
    return (rand() % 6) + 1;
}

int read_int_range(const char *prompt, int minv, int maxv) {
    int x;
    while (1) {
        printf("%s (%d-%d): ", prompt, minv, maxv);
        if (scanf("%d", &x) != 1) {
            printf("Invalid input.\n");
            flush_stdin();
            continue;
        }
        flush_stdin();
        if (x < minv || x > maxv) {
            printf("Out of range.\n");
            continue;
        }
        return x;
    }
}

/* Configure board interactively */
void configure_board(void) {
    int num_snakes, num_ladders;
    int i, head, tail, bottom, top;

    printf("Configure board:\n");
    num_snakes = read_int_range("Enter number of snakes", 0, 20);
    num_ladders = read_int_range("Enter number of ladders", 0, 20);

    for (i = 0; i < num_snakes; ++i) {
        printf("\nSnake #%d:\n", i + 1);
        while (1) {
            head = read_int_range("  Enter head (higher square where snake starts)", 2, BOARD_SIZE - 1);
            tail = read_int_range("  Enter tail (lower square where snake ends)", 1, head - 1);

            if (head == BOARD_SIZE) {
                printf("  Head can't be 100.\n");
                continue;
            }
            if (mapping[head] != 0) {
                printf("  That head square already used. Choose different.\n");
                continue;
            }
            if (mapping[tail] != 0) {
                printf("  That tail square already used as a source. Choose different.\n");
                continue;
            }
            mapping[head] = tail;
            break;
        }
    }

    for (i = 0; i < num_ladders; ++i) {
        printf("\nLadder #%d:\n", i + 1);
        while (1) {
            bottom = read_int_range("  Enter bottom (lower square where ladder starts)", 1, BOARD_SIZE - 2);
            top = read_int_range("  Enter top (higher square where ladder ends)", bottom + 1, BOARD_SIZE - 1);

            if (mapping[bottom] != 0) {
                printf("  That bottom square already used. Choose different.\n");
                continue;
            }
            if (mapping[top] != 0) {
                printf("  That top square already used as a source. Choose different.\n");
                continue;
            }
            mapping[bottom] = top;
            break;
        }
    }
}

/* Preload an example board (if user wants quick start) */
void preload_example(void) {
    if (mapping[14] == 0) mapping[14] = 7;
    if (mapping[31] == 0) mapping[31] = 26;
    if (mapping[38] == 0) mapping[38] = 3;
    if (mapping[47] == 0) mapping[47] = 34;
    if (mapping[84] == 0) mapping[84] = 63;
    if (mapping[87] == 0) mapping[87] = 24;
    if (mapping[5]  == 0) mapping[5]  = 12;
    if (mapping[16] == 0) mapping[16] = 30;
    if (mapping[22] == 0) mapping[22] = 41;
    if (mapping[28] == 0) mapping[28] = 76;
}

/* Move a player according to dice, handle snakes/ladders and exact finish rule */
void move_player(int pidx, int dice) {
    int pos, target, dest;

    pos = players[pidx];
    target = pos + dice;

    if (target > BOARD_SIZE) {
        printf("  Player %d rolled %d but needs exact roll to reach %d. Stay at %d.\n",
               pidx + 1, dice, BOARD_SIZE, pos);
        return;
    }

    printf("  Player %d moves from %d to %d.\n", pidx + 1, pos, target);
    players[pidx] = target;

    if (mapping[target] != 0) {
        dest = mapping[target];
        if (dest < target) {
            printf("    Oh no! Snake: %d -> %d\n", target, dest);
        } else {
            printf("    Yay! Ladder: %d -> %d\n", target, dest);
        }
        players[pidx] = dest;
    }
}

int yesno_prompt(const char *prompt) {
    char buf[8];
    while (1) {
        printf("%s (y/n): ", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        if (buf[0] == 'y' || buf[0] == 'Y') return 1;
        if (buf[0] == 'n' || buf[0] == 'N') return 0;
        printf("Please enter y or n.\n");
    }
}

int main(void) {
    int i;
    int winner = -1;
    int turn = 0;
    int pidx, d;

    srand((unsigned int)time(NULL));

    for (i = 0; i <= BOARD_SIZE; ++i) mapping[i] = 0;
    for (i = 0; i < MAX_PLAYERS; ++i) players[i] = 1;

    printf("==== Customizable Snakes & Ladders (Console C - C89) ====\n\n");

    print_legend();

    num_players = read_int_range("Enter number of players", 2, MAX_PLAYERS);

    for (i = 0; i < num_players; ++i) {
        printf("Enter name for Player %d (press Enter to use default P%d): ", i + 1, i + 1);
        if (!fgets(player_names[i], sizeof(player_names[i]), stdin)) {
            strcpy(player_names[i], "Player");
        }
        /* remove newline if present */
        if (strlen(player_names[i]) > 0 && player_names[i][strlen(player_names[i]) - 1] == '\n') {
            player_names[i][strlen(player_names[i]) - 1] = '\0';
        }
        if (strlen(player_names[i]) == 0) {
            sprintf(player_names[i], "P%d", i + 1);
        }
        players[i] = 1;
    }

    if (yesno_prompt("Would you like to manually configure snakes and ladders?")) {
        configure_board();
    } else if (yesno_prompt("Would you like to preload an example setup?")) {
        preload_example();
    } else {
        printf("No snakes or ladders added. Pure race to 100!\n");
    }

    print_board();

    while (winner == -1) {
        pidx = turn % num_players;
        printf("---- %s's turn (Player %d at %d). Press Enter to roll the dice... ----\n",
               player_names[pidx], pidx + 1, players[pidx]);
        getchar();
        d = roll_dice();
        printf("Player %d (%s) rolled: %d\n", pidx + 1, player_names[pidx], d);

        move_player(pidx, d);

        printf("Positions: ");
        for (i = 0; i < num_players; ++i) {
            printf("%s=P%d(%d)%s", player_names[i], i + 1, players[i], (i + 1 == num_players) ? "\n" : ", ");
        }

        print_board();

        if (players[pidx] == BOARD_SIZE) {
            winner = pidx;
            break;
        }

        turn++;
    }

    printf("***** CONGRATULATIONS %s (Player %d)! You reached 100 and won the game! *****\n",
           player_names[winner], winner + 1);

    return 0;
}

