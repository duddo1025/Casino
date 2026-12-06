/*
 * anxiety.c
 * 불안도 계산과 막대 그래프
 *
 * 오르는 경우                      내려가는 경우
 *  - 잃음: +5, 연패마다 +2 더 (최대 +15)   - 이김: -3
 *  - 가진 돈의 절반 이상 베팅: +5          - 2분마다: -1
 *  - 가진 돈 전부(올인): +10               - '쉬어가기': -20
 *                                          - 날짜가 바뀌면: 절반
 */
#include "anxiety.h"
#include "ui.h"

#define GAUGE_ROW 3     /* 막대가 시작하는 줄 (제목 줄) */
#define GAUGE_COL 62    /* 막대가 시작하는 칸 (틀 오른쪽 바깥) */

static int lossStreak = 0;
static int betsSinceWarn = 3;    /* 처음 70%를 넘으면 바로 경고 */
static time_t lastTick = 0;

static void clampAnx(void)
{
    if (P.anxiety < 0)   P.anxiety = 0;
    if (P.anxiety > 100) P.anxiety = 100;
}

void anxietyStart(void)
{
    lossStreak = 0;
    betsSinceWarn = 3;
    lastTick = time(NULL);
}

void anxietyTick(void)
{
    time_t now = time(NULL);
    long steps;
    if (lastTick == 0) lastTick = now;
    steps = (long)((now - lastTick) / 120);    /* 2분마다 1% */
    if (steps > 0) {
        P.anxiety -= (int)(steps > 100 ? 100 : steps);
        lastTick += steps * 120;
        clampAnx();
    }
}

void anxietyOnBet(long long bet, long long before)
{
    if (bet >= before)          P.anxiety += 10;   /* 올인 */
    else if (bet * 2 >= before) P.anxiety += 5;    /* 절반 이상 */
    betsSinceWarn++;
    clampAnx();
}

void anxietyOnResult(long long diff)
{
    if (diff < 0) {
        int up;
        lossStreak++;
        up = 5 + 2 * (lossStreak - 1);
        P.anxiety += up > 15 ? 15 : up;
    } else if (diff > 0) {
        lossStreak = 0;
        P.anxiety -= 3;
    }
    clampAnx();
}

void anxietyRest(void)
{
    P.anxiety -= 20;
    lossStreak = 0;
    clampAnx();
}

int anxietyNeedWarn(void)
{
    if (P.anxiety >= ANX_WARN && betsSinceWarn >= 3) {
        betsSinceWarn = 0;
        return 1;
    }
    return 0;
}

int anxietyLossStreak(void)
{
    return lossStreak;
}

/* 화면 오른쪽 세로 막대 (아래가 0%, 위가 100%)
 *   불안도
 *   |  |
 *   |##|  <- 칸마다 10%
 *    45%
 */
void drawGauge(void)
{
    int i, row;
    const char *lvl;
    if (P.name[0] == '\0') return;

    lvl = P.anxiety >= ANX_WARN ? C_RED : P.anxiety >= 40 ? C_GOLD : C_GREEN;

    printf("\0337");                                   /* 커서 위치 저장 */
    printf("\033[%d;%dH" C_GRAY "불안도" C_RESET, GAUGE_ROW, GAUGE_COL);
    for (i = 9; i >= 0; i--) {
        const char *clr = i >= 7 ? C_RED : i >= 4 ? C_GOLD : C_GREEN;
        row = GAUGE_ROW + 1 + (9 - i);
        printf("\033[%d;%dH" C_GRAY "|" C_RESET, row, GAUGE_COL + 1);
        if (P.anxiety > i * 10) printf("%s##" C_RESET, clr);
        else                    printf("  ");
        printf(C_GRAY "|" C_RESET);
    }
    printf("\033[%d;%dH%s" C_BOLD "%3d%%" C_RESET, GAUGE_ROW + 11, GAUGE_COL + 1, lvl, P.anxiety);
    printf("\0338");                                   /* 커서 원래 자리로 */
    fflush(stdout);
}
