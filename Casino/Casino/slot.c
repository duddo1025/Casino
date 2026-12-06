/*
 * slot.c
 * 슬롯머신: 릴 3개를 돌려 같은 그림이 나오면 당첨
 */
#include "games.h"
#include "ui.h"
#include "art.h"

#define SYM_COUNT 5
#define SLOT_COL  11   /* 슬롯 틀이 시작하는 칸 */

static const char *SYM[SYM_COUNT]  = { "♣", "◆", "♥", "★", "７" };
static const char *SYM_C[SYM_COUNT] = {        /* 색을 입힌 그림 */
    C_WHITE "♣", C_RED "◆", C_RED "♥", C_GOLD "★", C_GREEN "７"
};
static const int   WEIGHT[SYM_COUNT] = { 35, 25, 20, 13, 7 };   /* 나올 확률(%) */
static const int   MULT[SYM_COUNT]   = { 3, 5, 8, 15, 50 };     /* 3개 같을 때 배수 */

static int spinOne(void)
{
    int r = rand() % 100, i, acc = 0;
    for (i = 0; i < SYM_COUNT; i++) {
        acc += WEIGHT[i];
        if (r < acc) return i;
    }
    return 0;
}

Screen slotScreen(void)
{
    static const char *const RULES[] = {
        "같은 그림 3개가 나오면 당첨!",
        "[ TIP ] : ♣ x3   ◆ x5   ♥ x8   ★ x15   ７ x50",
        "[ TIP ] : 같은 그림 2개면 베팅 금액을 돌려받아요.",
        "[ 확률 ] : 3개 일치 약 7%, 2개 일치 약 53%, ７７７ 0.03%",
        "[ 확률 ] : 100만 원을 걸면 평균 85만 원이 돌아와요."
    };
    long long bet = askBet("*슬롯머신*", RULES, 5);
    int result[3], frame, k, same, i;
    long long ret;
    const char *show[3];
    char msg[64];

    if (bet <= 0) return betExit(bet);

    for (k = 0; k < 3; k++) result[k] = spinOne();

    screenStart("*슬롯머신*");
    betLine(bet);
    puts("");
    for (k = 0; k < 3; k++) show[k] = SYM_C[rand() % SYM_COUNT];
    drawSlotFrame(show, SLOT_COL);

    /* 릴이 하나씩 멈추는 연출: 가운데 줄로 올라가서 덮어쓰기 */
    printf("\033[3A");
    for (frame = 0; frame < 24; frame++) {
        for (k = 0; k < 3; k++) {
            int stopAt = 8 + k * 8;
            show[k] = SYM_C[frame >= stopAt ? result[k] : rand() % SYM_COUNT];
        }
        redrawSlotLine(show, SLOT_COL);
        SLEEP_MS(70 + frame * 4);
    }
    for (k = 0; k < 3; k++) show[k] = SYM_C[result[k]];
    redrawSlotLine(show, SLOT_COL);
    printf("\n\n\n\n");
    SLEEP_MS(500);

    same = 1;
    if (result[0] == result[1] && result[1] == result[2]) same = 3;
    else if (result[0] == result[1] || result[1] == result[2] || result[0] == result[2]) same = 2;
    ret = same == 3 ? bet * MULT[result[0]] : same == 2 ? bet : 0;

    /* 돈 반영 후 결과 화면 */
    settle(ret, bet);
    screenStart("*슬롯머신*");
    betLine(bet);
    puts("");
    drawSlotFrame(show, SLOT_COL);
    puts("");

    if (same == 3) {
        i = result[0];
        if (i == SYM_COUNT - 1) flashLine("!!! 잭팟 !!! ７ ７ ７");
        sprintf(msg, "%s 3개! %d배 당첨!", SYM[i], MULT[i]);
        resultLine(1, msg);
    } else if (same == 2) {
        resultLine(0, "2개 일치!");
    } else {
        resultLine(-1, "꽝! 다음 기회에...");
    }
    payout(ret, bet);
    return afterCasino(S_SLOT);
}
