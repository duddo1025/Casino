/*
 * oddeven.c
 * 홀짝: COM이 쥔 구슬 개수가 홀수인지 짝수인지 맞추기
 */
#include "games.h"
#include "ui.h"
#include "art.h"

Screen oddevenScreen(void)
{
    static const char *const RULES[] = {
        "COM이 쥔 구슬이 홀수인지 짝수인지 맞추세요!",
        "[ TIP ] : 구슬은 1개부터 20개까지예요.",
        "[ TIP ] : 맞추면 베팅의 2배를 받아요.",
        "[ 확률 ] : 이길 확률 50% (구슬 홀수 10가지, 짝수 10가지)",
        "[ 확률 ] : 100만 원을 걸면 평균 100만 원이 돌아와요."
    };
    long long bet = askBet("*홀짝*", RULES, 5);
    int marbles, pick, i, win;
    char msg[64];

    if (bet <= 0) return betExit(bet);

    marbles = rand() % 20 + 1;

    screenStart("*홀짝*");
    betLine(bet);
    puts("");
    puts("COM : (구슬을 꽉 쥐었다)");
    puts("COM : 홀? 짝?");
    divider();
    menuInline("1", "홀", "2", "짝", NULL);
    pick = readInt(1, 2);

    /* 손을 펼치는 연출 */
    screenStart("*홀짝*");
    betLine(bet);
    puts("");
    printf("%s : " C_GOLD C_BOLD "%s!!" C_RESET "\n", P.name, pick == 1 ? "홀" : "짝");
    printf("COM : 손을 펼칩니다");
    fflush(stdout);
    for (i = 0; i < 3; i++) { SLEEP_MS(500); printf("."); fflush(stdout); }
    SLEEP_MS(400);

    /* 돈 반영 후 결과 화면 */
    win = (marbles % 2 == 1) == (pick == 1);
    settle(win ? bet * 2 : 0, bet);
    screenStart("*홀짝*");
    betLine(bet);
    puts("");
    printf("%s : " C_GOLD C_BOLD "%s!!" C_RESET "\n", P.name, pick == 1 ? "홀" : "짝");
    puts("COM : 손을 펼칩니다...");
    puts("");
    drawMarbles(marbles, 3);
    puts("");
    sprintf(msg, "구슬 %d개! %s입니다.", marbles, marbles % 2 ? "홀" : "짝");
    printf(C_CYAN C_BOLD "%s" C_RESET "\n", msg);

    if (win) { resultLine(1, "정답! 승리입니다!"); payout(bet * 2, bet); }
    else     { resultLine(-1, "땡! 패배입니다.");  payout(0, bet); }
    return afterCasino(S_ODDEVEN);
}
