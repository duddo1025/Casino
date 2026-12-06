/*
 * bet.c
 * 카지노 게임 베팅 공통 처리
 */
#include "games.h"
#include "menu.h"
#include "ui.h"
#include "save.h"
#include "anxiety.h"

/* 불안도가 높을 때: 잠깐 쉬어가세요. 쉬어가면 1 */
static int restScreen(void)
{
    char t[80];
    int streak = anxietyLossStreak();

    screenStart("*잠깐 쉬어가세요*");
    sprintf(t, "불안도가 %d%%까지 올랐습니다.", P.anxiety);
    resultLine(-1, t);
    if (streak >= 2) printf("지금 %d연패 중이에요.\n", streak);
    puts("조금 쉬었다가 다시 해도 늦지 않아요.");
    puts("");
    printRule("[ TIP ] : 쉬어가면 불안도가 20% 내려가요.");
    printRule("[ TIP ] : 시간이 지나도 2분마다 1%씩 내려가요.");
    divider();
    menuItem(1, "쉬어가기 (메인 화면으로)");
    menuItem(2, "계속하기");
    if (readInt(1, 2) == 1) {
        anxietyRest();
        saveGame();
        return 1;
    }
    return 0;
}

/* 규칙 설명 + 베팅 금액 입력
 * 반환: 베팅한 금액(원) / BET_BACK / BET_BROKE */
long long askBet(const char *title, const char *const rules[], int ruleCount)
{
    long long maxUnits = P.money / BET_UNIT;
    long long before;
    char m[32];
    int i, units;

    anxietyTick();
    if (anxietyNeedWarn() && restScreen()) return BET_REST;

    if (maxUnits > MAX_BET_UNITS) maxUnits = MAX_BET_UNITS;

    screenStart(title);
    for (i = 0; i < ruleCount; i++) printRule(rules[i]);
    (void)m;
    if (maxUnits < 1) {
        puts("");
        resultLine(-1, "소지 머니가 부족합니다. (최소 베팅 1만 원)");
        divider();
        pauseEnter();
        return BET_BROKE;
    }

    divider();
    printf("베팅할 금액을 입력하세요. " C_GRAY "(만 원 단위, 1~%lld)" C_RESET "\n", maxUnits);
    menuItem(0, "뒤로가기");
    units = readInt(0, (int)maxUnits);
    if (units == 0) return BET_BACK;

    before = P.money;
    P.money -= (long long)units * BET_UNIT;
    P.plays++;
    anxietyOnBet((long long)units * BET_UNIT, before);
    saveGame();
    return (long long)units * BET_UNIT;
}

Screen betExit(long long bet)
{
    if (bet == BET_REST) return S_MAIN;
    if (bet == BET_BROKE) {
        showMoveMsg = 1;
        return S_CHARGE;
    }
    return S_LOBBY;
}

void betLine(long long bet)
{
    char b[32];
    fmtWon(bet, b);
    printf(C_GRAY "베팅 " C_RESET C_GOLD "%s" C_RESET "\n", b);
}

static int settled = 0;

/* 결과 화면을 그리기 전에 돈부터 반영 (제목 옆 보유 머니가 맞게) */
void settle(long long ret, long long bet)
{
    P.money += ret;
    anxietyOnResult(ret - bet);
    settled = 1;
}

/* ret: 돌려받는 총액 (베팅금 포함). 0이면 전부 잃음.
 * settle()을 먼저 불렀으면 출력만 한다. */
void payout(long long ret, long long bet)
{
    char d[32];
    long long diff = ret - bet;
    if (!settled) {
        P.money += ret;
        anxietyOnResult(diff);
    }
    settled = 0;
    fmtMoney(diff < 0 ? -diff : diff, d);
    if (diff > 0)      printf(C_GREEN C_BOLD "** +%s원 **" C_RESET "\n", d);
    else if (diff < 0) printf(C_RED C_BOLD "** -%s원 **" C_RESET "\n", d);
    else               printf(C_CYAN "** 베팅 금액을 돌려받았습니다. **" C_RESET "\n");
}

Screen afterCasino(Screen self)
{
    puts("");
    moneyLine();
    divider();
    menuInline("1", "다시하기", "0", "뒤로가기", NULL);
    if (readInt(0, 1) == 1) return self;
    return goLobby();
}
