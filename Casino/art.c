/*
 * art.c
 * 글자로 그리는 그림: 카드, 주사위, 큰 숫자, 슬롯 릴, 구슬
 */
#include "art.h"
#include "ui.h"

/* ───── 카드 ─────
 *  .-----.
 *  |A    |
 *  |  ♠  |
 *  |    A|
 *  '-----'
 */
static const char *SUIT_SYM[4] = { "♠", "♥", "◆", "♣" };

static const char *cardColor(int suit)
{
    if (suit == 1 || suit == 2) return C_RED;     /* ♥ ◆ 빨강 */
    if (suit == CARD_BACK)      return C_GRAY;
    return C_WHITE;
}

void drawCards(const char *const ranks[], const int suits[], int n, int col)
{
    int row, i, c;
    for (row = 0; row < 5; row++) {
        for (i = 0; i < n; i++) {
            const char *clr = cardColor(suits[i]);
            int back = suits[i] == CARD_BACK;
            int len = back ? 1 : (int)strlen(ranks[i]);
            c = col + i * 8;
            moveCol(c);
            switch (row) {
            case 0: printf(".-----."); break;
            case 4: printf("'-----'"); break;
            case 1:
                if (back) printf("|" C_GRAY "#####" C_RESET "|");
                else { printf("|%s%s" C_RESET, clr, ranks[i]); moveCol(c + 6); printf("|"); }
                break;
            case 2:
                printf("|");
                if (back)                    printf(C_GRAY "#####" C_RESET);
                else if (suits[i] >= 0)    { moveCol(c + 3); printf("%s%s" C_RESET, clr, SUIT_SYM[suits[i]]); }
                else                       { moveCol(c + 3 - (len > 1)); printf(C_BOLD "%s%s" C_RESET, clr, ranks[i]); }
                moveCol(c + 6); printf("|");
                break;
            case 3:
                if (back) printf("|" C_GRAY "#####" C_RESET "|");
                else { moveCol(c + 6 - len); printf("%s%s" C_RESET, clr, ranks[i]); moveCol(c); printf("|"); moveCol(c + 6); printf("|"); }
                break;
            }
        }
        puts("");
    }
}

/* ───── 주사위 ─────
 *  +-------+
 *  | o   o |
 *  |   o   |
 *  | o   o |
 *  +-------+
 */
/* 7칸 위치: 왼위, 오위, 왼가운데, 가운데, 오가운데, 왼아래, 오아래 */
static const int PIPS[7][7] = {
    { 0 },
    { 0, 0, 0, 1, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 1, 0, 0, 1 },
    { 1, 1, 0, 0, 0, 1, 1 },
    { 1, 1, 0, 1, 0, 1, 1 },
    { 1, 1, 1, 0, 1, 1, 1 }
};

#define PIP(v, k) (PIPS[v][k] ? C_WHITE C_BOLD "o" C_RESET : " ")

void drawDice(const int d[], int n, int col, int showNum)
{
    int row, i;
    for (row = 0; row < 5; row++) {
        for (i = 0; i < n; i++) {
            int v = d[i];
            moveCol(col + i * 10);
            switch (row) {
            case 0: case 4: printf("+-------+"); break;
            case 1: printf("| %s   %s |", PIP(v, 0), PIP(v, 1)); break;
            case 2: printf("| %s %s %s |", PIP(v, 2), PIP(v, 3), PIP(v, 4)); break;
            case 3: printf("| %s   %s |", PIP(v, 5), PIP(v, 6)); break;
            }
        }
        puts("");
    }
    if (showNum) {
        for (i = 0; i < n; i++) {
            moveCol(col + i * 10 + 4);
            printf(C_GOLD "%d" C_RESET, i + 1);
        }
        puts("");
    }
}

/* ───── 큰 숫자 (5줄 x 5칸) ───── */
static const char *BIG[10][5] = {
    { " ### ", "#   #", "#   #", "#   #", " ### " },
    { "  #  ", " ##  ", "  #  ", "  #  ", " ### " },
    { " ### ", "#   #", "  ## ", " #   ", "#####" },
    { "#### ", "    #", " ### ", "    #", "#### " },
    { "#   #", "#   #", "#####", "    #", "    #" },
    { "#####", "#    ", "#### ", "    #", "#### " },
    { " ### ", "#    ", "#### ", "#   #", " ### " },
    { "#####", "    #", "   # ", "  #  ", "  #  " },
    { " ### ", "#   #", " ### ", "#   #", " ### " },
    { " ### ", "#   #", " ####", "    #", " ### " }
};

void drawBigDigit(int digit, int col)
{
    int row;
    for (row = 0; row < 5; row++) {
        moveCol(col);
        printf(C_CYAN C_BOLD "%s" C_RESET "\n", BIG[digit][row]);
    }
}

/* ───── 슬롯머신 ─────
 *  +--------+--------+--------+
 *  |        |        |        |
 *  |   ★    |   ７   |   ♣    |
 *  |        |        |        |
 *  +--------+--------+--------+
 */
static void slotBorder(int col, char edge, char fill)
{
    int k, j;
    moveCol(col);
    for (k = 0; k < 3; k++) {
        putchar(edge);
        for (j = 0; j < 8; j++) putchar(fill);
    }
    putchar(edge);
    puts("");
}

void redrawSlotLine(const char *const sym[3], int col)
{
    int k;
    printf("\r\033[2K");
    for (k = 0; k < 3; k++) {
        moveCol(col + k * 9);
        printf("|");
        moveCol(col + k * 9 + 4);
        printf(C_BOLD "%s" C_RESET, sym[k]);
    }
    moveCol(col + 27);
    printf("|");
    fflush(stdout);
}

void drawSlotFrame(const char *const sym[3], int col)
{
    slotBorder(col, '+', '-');
    slotBorder(col, '|', ' ');
    redrawSlotLine(sym, col);
    puts("");
    slotBorder(col, '|', ' ');
    slotBorder(col, '+', '-');
}

/* ───── 구슬 ───── */
void drawMarbles(int n, int col)
{
    int i;
    moveCol(col);
    for (i = 0; i < n; i++) {
        printf("%s" C_BOLD "o" C_RESET, (i % 2) ? C_CYAN : C_WHITE);
        if (i % 10 == 9 && i != n - 1) { puts(""); moveCol(col); }
        else if (i % 5 == 4)            printf("   ");
        else                            printf(" ");
    }
    puts("");
}
