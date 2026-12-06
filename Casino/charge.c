/*
 * charge.c
 * 충전소 게임: 가위바위보 / 숫자 맞추기 / 수 암기
 */
#include "charge.h"
#include "menu.h"
#include "ui.h"
#include "art.h"

/* 게임 설명 화면 (1: 시작, 0: 뒤로) */
static int introScreen(const char *title, const char *const lines[], int count)
{
    int i;
    screenStart(title);
    for (i = 0; i < count; i++) printRule(lines[i]);
    divider();
    menuInline("1", "시작하기", "0", "뒤로가기", NULL);
    return readInt(0, 1);
}

/* ───────── 가위바위보 ───────── */

static const char *HAND[3] = { "가위", "바위", "보" };

/* a가 b를 이기면 1 (0:가위 1:바위 2:보) */
static int beats(int a, int b)
{
    return (a - b + 3) % 3 == 1;
}

Screen rpsScreen(void)
{
    static const char *const INTRO[] = {
        "COM과 가위바위보를 하여 이기세요!",
        "[ TIP ] : 15%의 확률로 COM의 속마음이 들립니다."
    };
    const char *title = "*가위바위보*";

    if (!directStart && introScreen(title, INTRO, 2) == 0) return S_CHARGE;
    directStart = 0;
    P.challengesUsed++;

    for (;;) {   /* 비기면 다시 */
        int thought = rand() % 3;
        int heard = (rand() % 100) < 15;
        int com, user;

        /* 속마음이 들리면 그 패를 80% 확률로 냄, 아니면 나머지 둘 중 하나 */
        if (heard) com = (rand() % 100 < 80) ? thought : (thought + 1 + rand() % 2) % 3;
        else       com = rand() % 3;

        screenStart(title);
        if (heard) printf("COM : " C_CYAN "(%s를 내볼까..?)" C_RESET "\n", HAND[thought]);
        else       printf("COM : " C_GRAY "..." C_RESET "\n");
        divider();
        menuInline("1", "가위", "2", "바위", "3", "보", "4", "내지 않는다", NULL);
        user = readInt(1, 4) - 1;

        screenStart(title);
        printf("COM : 안 내면 진 거~ ");  fflush(stdout); SLEEP_MS(600);
        printf("가위.. ");                fflush(stdout); SLEEP_MS(600);
        printf("바위.. ");                fflush(stdout); SLEEP_MS(600);
        printf(C_GOLD C_BOLD "보..!!!" C_RESET "\n\n");            fflush(stdout); SLEEP_MS(400);

        if (user == 3) {
            printf("%s : ......\n", P.name);
            printf("COM : " C_GOLD C_BOLD "%s" C_RESET "\n\n", HAND[com]);
            resultLine(-1, "COM의 승리입니다.");
            puts("COM : 안타깝습니다~");
            break;
        }

        printf("%s : " C_GOLD C_BOLD "%s!!!!!" C_RESET "\n", P.name, HAND[user]);
        printf("COM : " C_GOLD C_BOLD "%s" C_RESET "\n\n", HAND[com]);

        if (user == com) {
            resultLine(0, "비겼습니다! 한 번 더!");
            divider();
            pauseEnter();
            continue;
        }
        if (beats(user, com)) {
            P.money += RPS_REWARD;                 /* 반영 후 화면을 다시 그림 */
            screenStart(title);
            printf("COM : 안 내면 진 거~ 가위.. 바위.. " C_GOLD C_BOLD "보..!!!" C_RESET "\n\n");
            printf("%s : " C_GOLD C_BOLD "%s!!!!!" C_RESET "\n", P.name, HAND[user]);
            printf("COM : " C_GOLD C_BOLD "%s" C_RESET "\n\n", HAND[com]);
            resultLine(1, "플레이어의 승리입니다.");
            printf(C_GREEN "** 승리머니로 %d만 코인을 획득합니다. **" C_RESET "\n", RPS_REWARD / 10000);
        } else {
            resultLine(-1, "COM의 승리입니다.");
            puts("COM : 안타깝습니다~");
        }
        break;
    }
    return afterCharge(S_RPS);
}

/* ───────── 숫자 맞추기 ───────── */

Screen updownScreen(void)
{
    static const char *const INTRO[] = {
        "제한 횟수 내에 숫자를 맞추세요!",
        "[ TIP ] : 숫자는 1부터 100 사이의 정수입니다.",
        "[ TIP ] : COM이 업/다운으로 힌트를 알려줘요."
    };
    const char *title = "*숫자 맞추기*";
    int answer, left, guess, last = 0;

    if (!directStart && introScreen(title, INTRO, 3) == 0) return S_CHARGE;
    directStart = 0;
    P.challengesUsed++;

    answer = rand() % 100 + 1;
    left = UPDOWN_TRIES;

    for (;;) {
        screenStart(title);
        printf(C_GRAY "남은 횟수 " C_RESET C_CYAN "[%d/%d]" C_RESET "\n", left, UPDOWN_TRIES);
        if (last != 0) {
            puts("");
            resultLine(-1, "** 땡!! **");
            if (answer > last) printf("COM : " C_GOLD C_BOLD "업!" C_RESET " %d보다 높아요\n", last);
            else               printf("COM : " C_CYAN C_BOLD "다운!" C_RESET " %d보다 낮아요\n", last);
        }
        divider();
        printf("숫자를 입력하세요. " C_GRAY "(1~100)" C_RESET "\n");

        guess = readInt(1, 100);
        left--;

        if (guess == answer) {
            int reward = (10 + rand() % 11) * 10000;   /* 10~20만 */
            P.money += reward;                         /* 화면 그리기 전에 반영 */
            screenStart(title);
            {
                char t[64];
                sprintf(t, "** %d 정답입니다!! **", answer);
                resultLine(1, t);
            }
            printf(C_GREEN "승리머니로 %d만 코인을 획득합니다." C_RESET "\n", reward / 10000);
            return afterCharge(S_UPDOWN);
        }
        if (left == 0) break;
        last = guess;
    }

    screenStart(title);
    resultLine(-1, "** 땡!! **");
    puts("기회를 모두 사용했습니다.");
    printf("정답: " C_CYAN C_BOLD "%d" C_RESET "\n", answer);
    puts("COM : 안타깝습니다~");
    return afterCharge(S_UPDOWN);
}

/* ───────── 수 암기 ───────── */

Screen memoryScreen(void)
{
    static const char *const INTRO[] = {
        "화면에 나온 수를 암기해서 답을 해요!",
        "[ TIP ] : \"화면에 [숫자]이 나온 횟수는?\" 이라고 질문해요.",
        "[ TIP ] : 1부터 9까지의 수가 나와요!"
    };
    /* 숫자 뒤 조사: 일이, 이가, 삼이, 사가, 오가, 육이, 칠이, 팔이, 구가 */
    static const char *JOSA[10] = { "", "이", "가", "이", "가", "가", "이", "이", "이", "가" };
    const char *title = "*수 암기*";
    int seq[MEMORY_COUNT];
    int i, q, count = 0, input, reward;

    if (!directStart && introScreen(title, INTRO, 3) == 0) return S_CHARGE;
    directStart = 0;
    P.challengesUsed++;

    for (i = 0; i < MEMORY_COUNT; i++) seq[i] = rand() % 9 + 1;

    /* 준비 카운트다운 */
    for (i = 3; i >= 1; i--) {
        screenStart(title);
        printf(C_GRAY "집중하세요..." C_RESET "\n\n");
        drawBigDigit(i, 23);
        screenClose();
        SLEEP_MS(1000);
    }

    /* 숫자를 하나씩 보여주고 사라지게 (화면 높이는 항상 같게) */
    for (i = 0; i < MEMORY_COUNT; i++) {
        screenStart(title);
        printf(C_GRAY "%d / %d" C_RESET "\n\n", i + 1, MEMORY_COUNT);
        drawBigDigit(seq[i], 23);
        screenClose();
        SLEEP_MS(MEMORY_SHOW_MS);

        screenStart(title);
        printf("%d / %d\n\n\n\n\n\n\n", i + 1, MEMORY_COUNT);   /* 같은 높이의 빈 화면 */
        screenClose();
        SLEEP_MS(MEMORY_BLANK_MS);
    }

    /* 실제로 나온 숫자 중에서 질문 */
    q = seq[rand() % MEMORY_COUNT];
    for (i = 0; i < MEMORY_COUNT; i++) if (seq[i] == q) count++;

    screenStart(title);
    printf("COM : 화면에 %d%s 몇 번 나왔나요?\n", q, JOSA[q]);
    divider();
    printf("횟수를 입력하세요. " C_GRAY "(0~%d)" C_RESET "\n", MEMORY_COUNT);
    input = readInt(0, MEMORY_COUNT);

    reward = (20 + rand() % 21) * 10000;           /* 20~40만 */
    if (input == count) P.money += reward;         /* 화면 그리기 전에 반영 */
    screenStart(title);
    if (input == count) {
        resultLine(1, "** 정답입니다! **");
        printf(C_GREEN "승리머니로 %d만 코인을 획득합니다." C_RESET "\n", reward / 10000);
    } else {
        resultLine(-1, "** 땡!! **");
        printf("%d%s 나온 횟수: " C_CYAN C_BOLD "%d번" C_RESET "\n", q, JOSA[q], count);
        printf("나온 숫자: ");
        for (i = 0; i < MEMORY_COUNT; i++)
            printf("%s%d " C_RESET, seq[i] == q ? C_GOLD C_BOLD : C_GRAY, seq[i]);
        puts("");
        puts("COM : 안타깝습니다~");
    }
    return afterCharge(S_MEMORY);
}
