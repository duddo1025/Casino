/*
 * blackjack.c
 * 블랙잭: 21에 가까운 쪽이 이김. 딜러는 16 이하면 반드시 한 장 더 받음.
 */
#include "games.h"
#include "ui.h"
#include "art.h"

#define MAX_HAND 12

static const char *RANK[13] = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };

static int deck[52];
static int top;

static void shuffleDeck(void)
{
    int i, j, t;
    for (i = 0; i < 52; i++) deck[i] = i;
    for (i = 51; i > 0; i--) {          /* Fisher-Yates 섞기 */
        j = rand() % (i + 1);
        t = deck[i]; deck[i] = deck[j]; deck[j] = t;
    }
    top = 0;
}

static int draw(void) { return deck[top++]; }

/* 카드 점수 합 (A는 11로 세다가 21을 넘으면 1로) */
static int handValue(const int *h, int n)
{
    int i, sum = 0, aces = 0;
    for (i = 0; i < n; i++) {
        int r = h[i] % 13;
        if (r == 0)      { sum += 11; aces++; }
        else if (r >= 9) sum += 10;
        else             sum += r + 1;
    }
    while (sum > 21 && aces > 0) { sum -= 10; aces--; }
    return sum;
}

static void printHand(const char *who, const int *h, int n, int hideSecond)
{
    const char *ranks[MAX_HAND];
    int suits[MAX_HAND], i;
    for (i = 0; i < n; i++) {
        ranks[i] = RANK[h[i] % 13];
        suits[i] = (hideSecond && i == 1) ? CARD_BACK : h[i] / 13;
    }
    printf(C_GRAY "%s" C_RESET, who);
    if (!hideSecond) {
        moveCol(LINE_W - 4);
        printf(C_CYAN C_BOLD "%2d점" C_RESET, handValue(h, n));
    }
    puts("");
    drawCards(ranks, suits, n > 6 ? 6 : n, 1);
    if (n > 6) drawCards(ranks + 6, suits + 6, n - 6, 1);   /* 카드가 많으면 두 줄로 */
}

static void drawTable(long long bet, const int *ph, int pn, const int *dh, int dn, int hide)
{
    screenStart("*블랙잭*");
    betLine(bet);
    puts("");
    printHand("딜러", dh, dn, hide);
    printHand("나", ph, pn, 0);
}

Screen blackjackScreen(void)
{
    static const char *const RULES[] = {
        "21에 더 가까운 쪽이 이겨요. 21을 넘으면 버스트!",
        "[ TIP ] : 딜러는 16 이하면 무조건 한 장 더 받아요.",
        "[ TIP ] : 처음 두 장이 21이면 블랙잭! 2.5배를 받아요.",
        "[ TIP ] : 더블다운은 베팅을 2배로 하고 딱 한 장만 받아요.",
        "[ 확률 ] : 17 이상에서 멈추면 이길 확률 약 41%, 비김 10%",
        "[ 확률 ] : 100만 원을 걸면 평균 94만 원이 돌아와요."
    };
    long long bet = askBet("*블랙잭*", RULES, 6);
    int ph[MAX_HAND], dh[MAX_HAND];
    int pn = 0, dn = 0, pv, dv, c, first = 1;

    if (bet <= 0) return betExit(bet);

    shuffleDeck();
    ph[pn++] = draw(); dh[dn++] = draw();
    ph[pn++] = draw(); dh[dn++] = draw();

    /* 처음 두 장 블랙잭 확인 */
    pv = handValue(ph, pn);
    dv = handValue(dh, dn);
    if (pv == 21 || dv == 21) {
        settle(pv == 21 && dv == 21 ? bet : pv == 21 ? bet * 5 / 2 : 0, bet);
        drawTable(bet, ph, pn, dh, dn, 0);
        puts("");
        if (pv == 21 && dv == 21) { resultLine(0, "둘 다 블랙잭! 무승부입니다."); payout(bet, bet); }
        else if (pv == 21)        { flashLine("★ 블랙잭! 2.5배를 받습니다! ★"); payout(bet * 5 / 2, bet); }
        else                      { resultLine(-1, "딜러 블랙잭... 패배입니다."); payout(0, bet); }
        return afterCasino(S_BLACKJACK);
    }

    /* 플레이어 차례 */
    for (;;) {
        int canDouble = first && P.money >= bet;
        drawTable(bet, ph, pn, dh, dn, 1);
        divider();
        if (canDouble) menuInline("1", "히트", "2", "스탠드", "3", "더블다운", NULL);
        else           menuInline("1", "히트", "2", "스탠드", NULL);
        c = readInt(1, canDouble ? 3 : 2);

        if (c == 2) break;
        if (c == 3) {
            P.money -= bet;
            bet *= 2;
            ph[pn++] = draw();
            break;
        }
        ph[pn++] = draw();
        first = 0;
        if (handValue(ph, pn) >= 21) break;
    }

    pv = handValue(ph, pn);
    if (pv > 21) {
        settle(0, bet);
        drawTable(bet, ph, pn, dh, dn, 0);
        puts("");
        {
            char t[64];
            sprintf(t, "%d점, 버스트! 패배입니다.", pv);
            resultLine(-1, t);
        }
        payout(0, bet);
        return afterCasino(S_BLACKJACK);
    }

    /* 딜러 차례: 16 이하면 한 장씩 */
    drawTable(bet, ph, pn, dh, dn, 0);
    screenClose();
    SLEEP_MS(900);
    while (handValue(dh, dn) < 17 && dn < MAX_HAND) {
        dh[dn++] = draw();
        drawTable(bet, ph, pn, dh, dn, 0);
        screenClose();
        SLEEP_MS(900);
    }
    dv = handValue(dh, dn);

    settle(dv > 21 || pv > dv ? bet * 2 : pv == dv ? bet : 0, bet);
    drawTable(bet, ph, pn, dh, dn, 0);
    puts("");
    {
        char t[64];
        if (dv > 21)       { sprintf(t, "딜러 %d점 버스트! 승리입니다!", dv); resultLine(1, t);  payout(bet * 2, bet); }
        else if (pv > dv)  { sprintf(t, "%d 대 %d, 승리입니다!", pv, dv);     resultLine(1, t);  payout(bet * 2, bet); }
        else if (pv == dv) { sprintf(t, "%d 대 %d, 무승부입니다.", pv, dv);   resultLine(0, t);  payout(bet, bet); }
        else               { sprintf(t, "%d 대 %d, 패배입니다.", pv, dv);     resultLine(-1, t); payout(0, bet); }
    }
    return afterCasino(S_BLACKJACK);
}
