/*
 * indianpoker.c
 * 인디언포커: 내 카드는 나만 못 보고, COM 카드는 보임. 숫자가 큰 쪽이 이김.
 */
#include "games.h"
#include "ui.h"
#include "art.h"

static const char *NUM[11] = { "", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10" };

static void drawTable(long long bet, int com, int me)
{
    const char *ranks[2];
    int suits[2];

    screenStart("*인디언포커*");
    betLine(bet);
    puts("");

    ranks[0] = NUM[com];
    suits[0] = CARD_PLAIN;
    ranks[1] = me ? NUM[me] : "?";
    suits[1] = me ? CARD_PLAIN : CARD_BACK;

    printf(C_GRAY "COM" C_RESET);
    moveCol(9);
    printf(C_GRAY "나" C_RESET "\n");
    drawCards(ranks, suits, 2, 1);
}

Screen indianScreen(void)
{
    static const char *const RULES[] = {
        "이마에 카드를 붙이고 숫자가 큰 쪽이 이겨요. (1~10)",
        "[ TIP ] : COM 카드는 보이지만 내 카드는 안 보여요.",
        "[ TIP ] : COM은 내 카드를 보고 표정을 지어요. (30%는 연기!)",
        "[ TIP ] : 포기하면 절반만 잃어요. 10을 들고 포기하면 전액!",
        "[ 확률 ] : 항상 승부하면 이길 확률 약 47%, 비김 약 5%",
        "[ 확률 ] : 100만 원을 걸면 평균 100만 원이 돌아와요."
    };
    long long bet = askBet("*인디언포커*", RULES, 6);
    int deck[20], i, j, t, me, com, lie, high;
    char msg[64];

    if (bet <= 0) return betExit(bet);

    /* 1~10 카드 두 벌에서 두 장 뽑기 */
    for (i = 0; i < 20; i++) deck[i] = i % 10 + 1;
    for (i = 19; i > 0; i--) { j = rand() % (i + 1); t = deck[i]; deck[i] = deck[j]; deck[j] = t; }
    me = deck[0];
    com = deck[1];

    /* COM 표정: 내 카드가 높으면 불안, 낮으면 여유 (30% 확률로 반대로 연기) */
    lie = rand() % 100 < 30;
    high = me >= 6;
    if (lie) high = !high;

    drawTable(bet, com, 0);
    puts("");
    if (high) puts(rand() % 2 ? "COM : (식은땀을 흘린다...)" : "COM : (눈을 피한다...)");
    else      puts(rand() % 2 ? "COM : (여유롭게 웃는다)" : "COM : 후후... 승부하시죠?");
    divider();
    menuInline("1", "승부", "2", "포기", NULL);

    if (readInt(1, 2) == 2) {
        settle(me == 10 ? 0 : bet / 2, bet);
        drawTable(bet, com, me);
        puts("");
        if (me == 10) {
            resultLine(-1, "10을 들고 포기했습니다! 베팅 전액을 잃습니다.");
            payout(0, bet);
        } else {
            resultLine(-1, "포기했습니다. 베팅의 절반을 잃습니다.");
            payout(bet / 2, bet);
        }
        return afterCasino(S_INDIAN);
    }

    settle(me > com ? bet * 2 : me == com ? bet : 0, bet);
    drawTable(bet, com, me);
    puts("");
    if (me > com)       { sprintf(msg, "%d 대 %d, 승리입니다!", me, com);  resultLine(1, msg);  payout(bet * 2, bet); }
    else if (me == com) { sprintf(msg, "%d 대 %d, 무승부입니다.", me, com); resultLine(0, msg);  payout(bet, bet); }
    else                { sprintf(msg, "%d 대 %d, 패배입니다.", me, com);  resultLine(-1, msg); payout(0, bet); }
    return afterCasino(S_INDIAN);
}
