/*
 * menu.c
 * 시작 / 메인 / 이벤트 보상 / 충전소 / 게임 입장 화면
 */
#include "menu.h"
#include "ui.h"
#include "save.h"
#include "anxiety.h"

/* 비밀번호 형식 검사: 숫자 4자리 */
static int validPw(const char *s)
{
    int i;
    if (strlen(s) != 4) return 0;
    for (i = 0; i < 4; i++) if (s[i] < '0' || s[i] > '9') return 0;
    return 1;
}

/* 이름 입력. 올바른 이름이 들어올 때까지 반복 */
static void askName(char *buf, int size)
{
    char msg[64];
    int n;

    screenStart("*카지노*");
    puts("카지노에 오신 걸 환영합니다.");
    divider();
    puts("플레이어 이름을 입력해주세요.");
    printf("(최대 %d글자)\n", MAX_NAME_CHARS);

    readText(buf, size);
    for (;;) {
        n = countChars(buf);
        if (n >= 1 && n <= MAX_NAME_CHARS && !strchr(buf, '\t')) break;
        if (n == 0) inputError("이름을 입력해 주세요.");
        else { sprintf(msg, "이름은 최대 %d글자까지 가능합니다.", MAX_NAME_CHARS); inputError(msg); }
        readTextAgain(buf, size);
    }
}

/* 저장된 플레이어 로그인. 성공 1, 뒤로가기 0 */
static int loginScreen(const char *name)
{
    char pw[32];

    screenStart("*로그인*");
    printf("다시 오셨군요, %s님!\n", name);
    divider();
    puts("비밀번호를 입력하세요. (숫자 4자리)");
    menuItem(0, "뒤로가기");

    readSecret(pw, sizeof pw, 0);
    for (;;) {
        if (strcmp(pw, "0") == 0) return 0;
        if (validPw(pw) && loginPlayer(name, pw)) return 1;
        inputError("비밀번호가 틀렸습니다.");
        readSecret(pw, sizeof pw, 1);
    }
}

/* 새 플레이어 가입. 성공 1, 뒤로가기 0 */
static int signUpScreen(const char *name)
{
    char pw[32], pw2[32];

    for (;;) {
        screenStart("*신규 가입*");
        printf("처음 오셨네요! %s님으로 가입합니다.\n", name);
        divider();
        puts("사용할 비밀번호를 입력하세요. (숫자 4자리)");
        menuItem(0, "뒤로가기");

        readSecret(pw, sizeof pw, 0);
        while (strcmp(pw, "0") != 0 && !validPw(pw)) {
            inputError("비밀번호는 숫자 4자리입니다.");
            readSecret(pw, sizeof pw, 1);
        }
        if (strcmp(pw, "0") == 0) return 0;

        screenStart("*신규 가입*");
        printf("처음 오셨네요! %s님으로 가입합니다.\n", name);
        divider();
        puts("비밀번호를 한 번 더 입력하세요.");
        readSecret(pw2, sizeof pw2, 0);

        if (strcmp(pw, pw2) != 0) {
            messageScreen("*신규 가입*", "비밀번호가 일치하지 않습니다.\n처음부터 다시 입력해 주세요.");
            continue;
        }
        if (!createPlayer(name, pw)) {
            messageScreen("*신규 가입*", "저장 공간이 가득 차서 가입할 수 없습니다.");
            return 0;
        }
        return 1;
    }
}

void startScreen(void)
{
    char name[256];
    int isNew, newDay;

    for (;;) {
        askName(name, sizeof name);
        isNew = !playerExists(name);
        if (isNew ? signUpScreen(name) : loginScreen(name)) break;
    }

    newDay = refreshDay();
    anxietyStart();

    screenStart("*카지노*");
    if (isNew) printf(C_GOLD C_BOLD "** 가입을 환영합니다, %s님! **" C_RESET "\n", P.name);
    else       printf(C_GOLD C_BOLD "** %s님, 이어서 시작합니다! **" C_RESET "\n", P.name);
    moneyLine();
    if (!isNew && newDay) {
        puts("");
        printf(C_CYAN "새로운 날이 밝았습니다! 충전소 도전 횟수가 초기화됐습니다." C_RESET "\n");
    }
    puts("");
    printRule("[ TIP ] : 게임 진행 상황은 자동으로 저장돼요.");
    divider();
    pauseEnter();
}

void endScreen(void)
{
    screenStart("*카지노*");
    saveGame();
    printf("%s님, 다음에 또 오세요!\n", P.name);
    puts("진행 상황이 저장됐습니다.");
    screenClose();
}

Screen goLobby(void)
{
    if (P.money <= 0) {
        showMoveMsg = 1;
        return S_CHARGE;
    }
    return S_LOBBY;
}

/* 오늘 출석할 수 있으면 1 */
static int canAttend(void)
{
    return P.attendDays < ATTEND_DAYS && P.lastAttendDay != todayStamp();
}

/* n일차 출석 보상: 매일 3만, 7/14/21일차 10만, 30일차 50만 */
static int attendReward(int day)
{
    if (day == ATTEND_DAYS)  return 500000;
    if (day % 7 == 0)        return 100000;
    return 30000;
}

Screen mainScreen(void)
{
    char m[32];
    fmtMoney(P.money, m);
    anxietyTick();

    screenStart("*메인 화면*");
    printf("플레이어 이름: %s\n", P.name);
    printf("소지 머니: " C_GREEN C_BOLD "%s원" C_RESET "\n", m);
    printf("플레이 횟수: " C_CYAN "%d회" C_RESET "\n", P.plays);
    puts("");
    if (!P.rewardClaimed) {
        printf(C_GOLD "*[이벤트] 신규가입 머니*" C_RESET "\n");
        printRule("[ TIP ] : 이벤트 보상을 받으세요!");
    } else if (canAttend()) {
        printf(C_GOLD "*[이벤트] 30일 출석 체크*" C_RESET "\n");
        printRule("[ TIP ] : 오늘 출석 보상을 받으세요!");
    } else {
        printRule("[ TIP ] : 충전소에서 COM을 이기면 돈을 벌 수 있어요.");
    }
    divider();
    menuItem(1, "보상 받기");
    menuItem(2, "게임 입장");
    menuItem(3, "충전소");
    menuItem(4, "랭킹");
    menuItem(0, "종료");

    switch (readInt(0, 4)) {
    case 1:  return S_REWARD;
    case 2:  return goLobby();
    case 3:  return S_CHARGE;
    case 4:  return S_RANKING;
    default: return S_QUIT;
    }
}

/* 신규가입 머니 */
static Screen signupScreen(void)
{
    screenStart("*[이벤트] 신규가입 머니*");

    if (P.rewardClaimed) {
        puts("신규가입 머니는 이미 받았습니다.");
        divider();
        menuItem(0, "뒤로가기");
        readInt(0, 0);
        return S_REWARD;
    }

    printf("신규가입 머니로 %d만 코인 받아가세요!\n", SIGNUP_REWARD / 10000);
    divider();
    menuItem(1, "받기");
    menuItem(0, "뒤로가기");
    if (readInt(0, 1) == 0) return S_REWARD;

    P.money += SIGNUP_REWARD;
    P.rewardClaimed = 1;

    screenStart("*[이벤트] 신규가입 머니*");
    {
        char t[64];
        sprintf(t, "** %d만 코인을 받았습니다. **", SIGNUP_REWARD / 10000);
        resultLine(1, t);
    }
    moneyLine();
    divider();
    menuItem(1, "게임 입장");
    menuItem(2, "충전소");
    menuItem(0, "뒤로가기");

    switch (readInt(0, 2)) {
    case 1:  return goLobby();
    case 2:  return S_CHARGE;
    default: return S_REWARD;
    }
}

/* 이벤트 목록 (메인 > 1. 보상 받기) */
Screen rewardScreen(void)
{
    screenStart("*이벤트*");
    printf(C_GOLD "1." C_RESET " 신규가입 머니");
    moveCol(30);
    if (P.rewardClaimed) printf(C_GRAY "받음" C_RESET "\n");
    else                 printf(C_GREEN C_BOLD "받을 수 있음" C_RESET "\n");

    printf(C_GOLD "2." C_RESET " 30일 출석 체크");
    moveCol(30);
    if (P.attendDays >= ATTEND_DAYS) printf(C_GRAY "%d/%d일 · 완주" C_RESET "\n", P.attendDays, ATTEND_DAYS);
    else if (canAttend())            printf(C_GREEN C_BOLD "%d/%d일 · 오늘 출석 가능" C_RESET "\n", P.attendDays, ATTEND_DAYS);
    else                             printf(C_GRAY "%d/%d일 · 오늘 출석 완료" C_RESET "\n", P.attendDays, ATTEND_DAYS);
    divider();
    menuItem(0, "뒤로가기");

    switch (readInt(0, 2)) {
    case 1:  return signupScreen();
    case 2:  return S_ATTEND;
    default: return S_MAIN;
    }
}

/* 30일 출석 달력: 6칸 x 5줄 */
static void drawCalendar(int highlightToday)
{
    int d;
    for (d = 1; d <= ATTEND_DAYS; d++) {
        const char *clr;
        if (d <= P.attendDays)                         clr = C_GREEN C_BOLD;   /* 출석한 날 */
        else if (highlightToday && d == P.attendDays + 1) clr = C_GOLD C_BOLD; /* 오늘 받을 날 */
        else                                           clr = C_GRAY;
        printf("%s[%02d]" C_RESET, clr, d);
        if (d % 7 == 0 || d == ATTEND_DAYS) printf(C_GOLD "*" C_RESET);       /* 큰 보상 날 */
        else                                printf(" ");
        if (d % 6 == 0) puts(""); else printf(" ");
    }
}

Screen attendScreen(void)
{
    int day, reward;
    char t[80];

    screenStart("*[이벤트] 30일 출석 체크*");
    printf("출석 " C_GREEN C_BOLD "%d" C_RESET " / %d일\n\n", P.attendDays, ATTEND_DAYS);
    drawCalendar(canAttend());
    puts("");
    printRule("[ TIP ] : 하루에 한 번 출석할 수 있어요.");
    printRule("[ TIP ] : 매일 3만, 7·14·21일차 10만, 30일차 50만 (*)");

    if (!canAttend()) {
        puts("");
        if (P.attendDays >= ATTEND_DAYS) resultLine(0, "30일 출석을 모두 마쳤습니다!");
        else                             resultLine(0, "오늘은 이미 출석했습니다. 내일 또 오세요!");
        divider();
        menuItem(0, "뒤로가기");
        readInt(0, 0);
        return S_REWARD;
    }

    divider();
    menuItem(1, "출석하기");
    menuItem(0, "뒤로가기");
    if (readInt(0, 1) == 0) return S_REWARD;

    day = P.attendDays + 1;
    reward = attendReward(day);
    P.attendDays = day;
    P.lastAttendDay = todayStamp();
    P.money += reward;

    screenStart("*[이벤트] 30일 출석 체크*");
    printf("출석 " C_GREEN C_BOLD "%d" C_RESET " / %d일\n\n", P.attendDays, ATTEND_DAYS);
    drawCalendar(0);
    puts("");
    sprintf(t, "** %d일차 출석! %d만 코인을 받았습니다. **", day, reward / 10000);
    if (reward >= 100000) flashLine(t); else resultLine(1, t);
    moneyLine();
    divider();
    menuItem(1, "게임 입장");
    menuItem(2, "충전소");
    menuItem(0, "뒤로가기");

    switch (readInt(0, 2)) {
    case 1:  return goLobby();
    case 2:  return S_CHARGE;
    default: return S_REWARD;
    }
}

/* 랭킹: 보유 머니 순위표 */
Screen rankingScreen(void)
{
    static RankEntry list[MAX_PLAYERS];
    int n, i, myRank = -1;
    char m[32], row[96];

    saveGame();                 /* 내 최신 돈부터 반영 */
    n = loadRanking(list, MAX_PLAYERS);
    for (i = 0; i < n; i++) if (strcmp(list[i].name, P.name) == 0) myRank = i;

    screenStart("*랭킹*");
    printf(C_GRAY "순위");
    moveCol(8);  printf("이름");
    moveCol(30); printf("보유 머니");
    moveCol(44); printf("플레이" C_RESET "\n");

    for (i = 0; i < n && i < 10; i++) {
        const char *clr = i == myRank ? C_GOLD C_BOLD : (i < 3 ? C_WHITE C_BOLD : "");
        fmtMoney(list[i].money, m);
        printf("%s%3d" C_RESET, clr, i + 1);
        moveCol(8);
        printf("%s%s" C_RESET, clr, list[i].name);
        sprintf(row, "%s원", m);
        moveCol(41 - textWidth(row));
        printf("%s%s" C_RESET, i == myRank ? C_GOLD C_BOLD : C_GREEN, row);
        moveCol(44);
        printf("%s%d회" C_RESET, clr, list[i].plays);
        if (i == myRank) printf(C_GOLD " ◀" C_RESET);
        puts("");
    }
    if (myRank >= 10) {
        fmtMoney(P.money, m);
        printf(C_GRAY "  ..." C_RESET "\n");
        printf(C_GOLD C_BOLD "%3d" C_RESET, myRank + 1);
        moveCol(8);
        printf(C_GOLD C_BOLD "%s" C_RESET, P.name);
        sprintf(row, "%s원", m);
        moveCol(41 - textWidth(row));
        printf(C_GOLD C_BOLD "%s" C_RESET, row);
        moveCol(44);
        printf(C_GOLD "%d회 ◀" C_RESET "\n", P.plays);
    }
    puts("");
    printf(C_GRAY "전체 %d명 중 " C_RESET C_GOLD C_BOLD "%d위" C_RESET "\n", n, myRank + 1);
    divider();
    menuItem(0, "뒤로가기");
    readInt(0, 0);
    return S_MAIN;
}

Screen chargeScreen(void)
{
    int c;

    refreshDay();   /* 자정이 지났으면 도전 횟수 초기화 */
    CLEAR();
    if (showMoveMsg) {
        puts(LINE);
        puts("");
        printf(C_RED "소지 머니 부족으로 충전소로 이동합니다." C_RESET "\n");
        puts("");
        showMoveMsg = 0;
    }
    puts(LINE);
    puts("");
    printf(C_GOLD C_BOLD "*충전소*" C_RESET);
    {
        char mm[32];
        fmtMoney(P.money, mm);
        moveCol(LINE_W - (5 + (int)strlen(mm) + 2) + 1);
        printf(C_GRAY "보유 " C_GREEN "%s원" C_RESET, mm);
    }
    puts("");
    puts("");
    puts("COM을 이겨 돈을 버세요");
    printRule("[ TIP ] : 난이도가 높을 수록 많은 코인을 얻을 수 있습니다.");
    puts("");
    printf("1일 도전 가능 횟수 " C_CYAN "[%d/%d]" C_RESET "\n", P.challengesUsed, DAILY_CHALLENGES);
    divider();
    menuItem(1, "가위바위보 (★★☆☆☆)");
    menuItem(2, "숫자 맞추기 (★★★☆☆)");
    menuItem(3, "수 암기 (★★★★★)");
    menuItem(0, "뒤로가기");

    c = readInt(0, 3);
    if (c == 0) return S_MAIN;
    if (P.challengesUsed >= DAILY_CHALLENGES) {
        messageScreen("*충전소*", "오늘 도전 횟수를 모두 사용했습니다.\n내일 다시 도전하세요!");
        return S_CHARGE;
    }
    if (c == 1) return S_RPS;
    if (c == 2) return S_UPDOWN;
    return S_MEMORY;
}

Screen afterCharge(Screen self)
{
    int c;

    puts("");
    moneyLine();
    puts("");
    printf("1일 도전 가능 횟수 " C_CYAN "[%d/%d]" C_RESET "\n", P.challengesUsed, DAILY_CHALLENGES);
    divider();
    menuItem(1, "다시하기");
    menuItem(2, "충전소로 이동");
    menuItem(3, "게임 입장");

    c = readInt(1, 3);
    if (c == 1) {
        if (P.challengesUsed >= DAILY_CHALLENGES) {
            messageScreen("*충전소*", "오늘 도전 횟수를 모두 사용했습니다.\n내일 다시 도전하세요!");
            return S_CHARGE;
        }
        directStart = 1;
        return self;
    }
    if (c == 2) return S_CHARGE;
    return goLobby();
}

Screen lobbyScreen(void)
{
    screenStart("*게임 입장*");
    printf("** %s님 어서오세요 **\n", P.name);
    printRule("[ TIP ] : 베팅은 만 원 단위로 해요.");
    divider();
    menuItem(1, "블랙잭");
    menuItem(2, "인디언포커");
    menuItem(3, "요트다이스");
    menuItem(4, "홀짝");
    menuItem(5, "슬롯머신");
    menuItem(0, "뒤로가기");

    switch (readInt(0, 5)) {
    case 1:  return S_BLACKJACK;
    case 2:  return S_INDIAN;
    case 3:  return S_YACHT;
    case 4:  return S_ODDEVEN;
    case 5:  return S_SLOT;
    default: return S_MAIN;
    }
}
