/*
 * yacht.c
 * 요트다이스: 주사위 5개로 COM과 족보 대결. 최대 3번까지 굴릴 수 있음.
 */
#include "games.h"
#include "ui.h"
#include "art.h"

#define DICE  5
#define ROLLS 3

static const char *RANK_NAME[9] = {
    "노 페어", "원 페어", "투 페어", "트리플", "스몰 스트레이트",
    "풀하우스", "라지 스트레이트", "포카드", "요트"
};

/* 족보 점수 (클수록 강함) */
static int handRank(const int *d)
{
    int cnt[7] = { 0 }, i, pairs = 0, three = 0, four = 0, five = 0, run = 0, best = 0;
    for (i = 0; i < DICE; i++) cnt[d[i]]++;
    for (i = 1; i <= 6; i++) {
        if (cnt[i] == 5) five = 1;
        if (cnt[i] == 4) four = 1;
        if (cnt[i] == 3) three = 1;
        if (cnt[i] == 2) pairs++;
        run = cnt[i] ? run + 1 : 0;     /* 연속된 숫자 길이 */
        if (run > best) best = run;
    }
    if (five)              return 8;
    if (four)              return 7;
    if (best == 5)         return 6;
    if (three && pairs)    return 5;
    if (best == 4)         return 4;
    if (three)             return 3;
    if (pairs == 2)        return 2;
    if (pairs == 1)        return 1;
    return 0;
}

static int diceSum(const int *d)
{
    int i, s = 0;
    for (i = 0; i < DICE; i++) s += d[i];
    return s;
}

static void printDice(const char *who, const int *d, int showNum)
{
    printf(C_GRAY "%s" C_RESET, who);
    printRight(C_CYAN C_BOLD, RANK_NAME[handRank(d)]);
    puts("");
    drawDice(d, DICE, 1, showNum);
}

/* COM이 다음에 다시 굴릴 주사위 고르기 (1이면 다시 굴림). 다 지키면 0 반환 */
static int comChoose(const int *d, int *reroll)
{
    int cnt[7] = { 0 }, i, v, keep = 0, rank = handRank(d);

    for (i = 0; i < DICE; i++) reroll[i] = 0;
    if (rank == 8 || rank == 6 || rank == 5) return 0;   /* 요트, 라지, 풀하우스는 그대로 */

    for (i = 0; i < DICE; i++) cnt[d[i]]++;

    if (rank == 4) {
        /* 스몰 스트레이트: 연속 4개만 남기고 하나 다시 */
        int start = 1, used[7] = { 0 };
        for (v = 3; v >= 1; v--)
            if (cnt[v] && cnt[v + 1] && cnt[v + 2] && cnt[v + 3]) { start = v; break; }
        for (i = 0; i < DICE; i++) {
            v = d[i];
            if (v >= start && v < start + 4 && !used[v]) used[v] = 1;
            else reroll[i] = 1;
        }
        return 1;
    }

    /* 가장 많이 나온 숫자(같으면 큰 숫자)만 남김 */
    for (v = 6; v >= 1; v--) if (cnt[v] > cnt[keep]) keep = v;
    for (i = 0; i < DICE; i++) if (d[i] != keep) reroll[i] = 1;
    return 1;
}

/* "134" 같은 입력을 다시 굴릴 주사위 목록으로. 잘못되면 0 */
static int parsePick(const char *s, int *reroll)
{
    int i, any = 0;
    for (i = 0; i < DICE; i++) reroll[i] = 0;
    for (; *s; s++) {
        if (*s == ' ' || *s == ',') continue;
        if (*s < '1' || *s > '5') return 0;
        if (reroll[*s - '1']) return 0;
        reroll[*s - '1'] = 1;
        any = 1;
    }
    return any;
}

static void rollDice(int *d, const int *reroll)
{
    int i;
    for (i = 0; i < DICE; i++) if (!reroll || reroll[i]) d[i] = rand() % 6 + 1;
}

Screen yachtScreen(void)
{
    static const char *const RULES[] = {
        "주사위 5개로 COM과 족보 대결! 최대 3번까지 굴려요.",
        "[ TIP ] : 요트 > 포카드 > 라지 스트레이트 > 풀하우스",
        "          > 스몰 스트레이트 > 트리플 > 투 페어 > 원 페어",
        "[ TIP ] : 족보가 같으면 주사위 합이 큰 쪽이 이겨요.",
        "[ TIP ] : 요트로 이기면 베팅의 4배를 받아요!",
        "[ 확률 ] : 이길 확률 약 49%, 비길 확률 약 1%",
        "[ 확률 ] : 100만 원을 걸면 평균 107만 원이 돌아와요."
    };
    long long bet = askBet("*요트다이스*", RULES, 7);
    int me[DICE], com[DICE], reroll[DICE];
    int roll, mr, cr;
    char buf[64];

    if (bet <= 0) return betExit(bet);

    /* 내 차례 */
    rollDice(me, NULL);
    for (roll = 1; roll <= ROLLS; roll++) {
        screenStart("*요트다이스*");
        betLine(bet);
        printf(C_GRAY "굴린 횟수 " C_RESET C_CYAN "[%d/%d]" C_RESET "\n", roll, ROLLS);
        puts("");
        printDice("나", me, roll < ROLLS);
        if (roll == ROLLS) break;
        divider();
        printf("다시 굴릴 주사위 번호를 입력하세요. " C_GRAY "(예: 134)" C_RESET "\n");
        menuItem(0, "이대로 결정");

        readText(buf, sizeof buf);
        while (strcmp(buf, "0") != 0 && !parsePick(buf, reroll)) {
            inputError("1~5 번호를 붙여서 입력하세요. (예: 25)");
            readTextAgain(buf, sizeof buf);
        }
        if (strcmp(buf, "0") == 0) break;
        rollDice(me, reroll);
    }

    /* COM 차례 */
    rollDice(com, NULL);
    for (roll = 1; roll <= ROLLS; roll++) {
        screenStart("*요트다이스*");
        betLine(bet);
        printf(C_GRAY "COM이 굴리는 중... " C_RESET C_CYAN "[%d/%d]" C_RESET "\n", roll, ROLLS);
        puts("");
        printDice("나", me, 0);
        printDice("COM", com, 0);
        screenClose();
        SLEEP_MS(1200);
        if (roll == ROLLS || !comChoose(com, reroll)) break;
        rollDice(com, reroll);
    }

    /* 결과: 돈부터 계산하고 화면을 그림 */
    {
        int ms = diceSum(me), cs = diceSum(com), bySum = 0;
        long long ret;
        mr = handRank(me);
        cr = handRank(com);
        if (mr == cr && ms != cs) {
            bySum = 1;
            mr += ms > cs;
            cr += cs > ms;
        }
        ret = mr > cr ? (handRank(me) == 8 ? bet * 4 : bet * 2) : mr == cr ? bet : 0;
        settle(ret, bet);

        screenStart("*요트다이스*");
        betLine(bet);
        puts("");
        printDice("나", me, 0);
        printDice("COM", com, 0);
        puts("");
        if (bySum) printf(C_GRAY "족보가 같아서 합으로 비교! %d 대 %d" C_RESET "\n", ms, cs);

        if (mr > cr) {
            if (handRank(me) == 8) flashLine("★ 요트로 승리! 4배를 받습니다! ★");
            else                   resultLine(1, "승리입니다!");
        } else if (mr == cr) {
            resultLine(0, "무승부입니다.");
        } else {
            resultLine(-1, "패배입니다.");
        }
        payout(ret, bet);
    }
    return afterCasino(S_YACHT);
}
