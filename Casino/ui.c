/*
 * ui.c
 * 화면 틀과 입력 처리
 */
#include "ui.h"
#include "anxiety.h"
#include <stdarg.h>

#ifdef _WIN32
#include <conio.h>   /* _getch: 비밀번호를 * 로 가리기 */
#endif

/* ───── 화면 틀 ───── */

void moveCol(int col)
{
    printf("\033[%dG", col);
}

void screenStart(const char *title)
{
    CLEAR();
    puts(LINE);
    puts("");
    printf(C_GOLD C_BOLD "%s" C_RESET, title);
    if (P.name[0] != '\0') {
        /* 오른쪽 끝에 보유 머니 (한글 1글자 = 2칸) */
        char m[32];
        int width;
        fmtMoney(P.money, m);
        width = 5 + (int)strlen(m) + 2;          /* "보유 " + 숫자 + "원" */
        moveCol(LINE_W - width + 1);
        printf(C_GRAY "보유 " C_GREEN "%s원" C_RESET, m);
    }
    puts("");
    puts("");
}

void divider(void)
{
    puts("");
    puts(DIVIDER);
}

void screenClose(void)
{
    puts("");
    puts(LINE);
    drawGauge();
    fflush(stdout);
}

void messageScreen(const char *title, const char *msg)
{
    screenStart(title);
    puts(msg);
    divider();
    pauseEnter();
}

void moneyLine(void)
{
    char m[32];
    fmtMoney(P.money, m);
    printf("** 현재 보유 머니: " C_GREEN C_BOLD "%s원" C_RESET " **\n", m);
}

void printRule(const char *s)
{
    if (strncmp(s, "[ 확률 ]", strlen("[ 확률 ]")) == 0) printf(C_CYAN "%s" C_RESET "\n", s);
    else if (strncmp(s, "[ TIP ]", 7) == 0 || s[0] == ' ') printf(C_GRAY "%s" C_RESET "\n", s);
    else puts(s);
}

void menuItem(int num, const char *label)
{
    printf(C_GOLD "%d." C_RESET " %s\n", num, label);
}

void menuInline(const char *first, ...)
{
    va_list ap;
    const char *num = first, *label;
    int firstItem = 1;
    va_start(ap, first);
    while (num != NULL) {
        label = va_arg(ap, const char *);
        printf("%s" C_GOLD "%s." C_RESET " %s", firstItem ? "" : "    ", num, label);
        firstItem = 0;
        num = va_arg(ap, const char *);
    }
    va_end(ap);
    puts("");
}

void resultLine(int kind, const char *text)
{
    if (kind > 0)      printf(C_GREEN C_BOLD "%s" C_RESET "\n", text);
    else if (kind < 0) printf(C_RED C_BOLD "%s" C_RESET "\n", text);
    else               printf(C_CYAN C_BOLD "%s" C_RESET "\n", text);
}

void flashLine(const char *text)
{
    static const char *colors[3] = { C_GOLD, C_GREEN, C_RED };
    int i;
    for (i = 0; i < 9; i++) {
        printf("\r\033[2K%s" C_BOLD "%s" C_RESET, colors[i % 3], text);
        fflush(stdout);
        SLEEP_MS(140);
    }
    printf("\r\033[2K" C_GOLD C_BOLD "%s" C_RESET "\n", text);
}

/* ───── 입력 ───── */

#define PROMPT C_GOLD "▶ " C_RESET
static const char *curPrompt = PROMPT;

/* 한 줄 입력 (줄바꿈 제거, 너무 길면 나머지 버림) */
static void readLine(char *buf, int size)
{
    size_t n;
    if (!fgets(buf, size, stdin)) {
        buf[0] = '\0';
        if (feof(stdin)) exit(0);   /* 입력이 끝나면 종료 */
        return;
    }
    n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    if (n > 0 && buf[n - 1] == '\r') buf[--n] = '\0';
}

/* 입력칸 + 빈 줄 + ===== 를 그린 뒤, 커서를 입력칸으로 올림 */
static void drawPrompt(const char *prompt)
{
    curPrompt = prompt;
    printf("%s\n\n%s", prompt, LINE);
    printf("\033[2A\r%s", prompt);    /* 두 줄 위로 */
    drawGauge();
    fflush(stdout);
}

/* 엔터 후 커서는 입력칸 아래 빈 줄에 있음: 거기에 오류를 쓰고 입력칸을 다시 그림 */
void inputError(const char *msg)
{
    printf("\r\033[2K" C_RED "%s" C_RESET, msg);
    printf("\033[1A\r\033[2K%s", curPrompt);
    drawGauge();
    fflush(stdout);
}

void readText(char *buf, int size)
{
    drawPrompt(PROMPT);
    readLine(buf, size);
    trim(buf);
}

void readTextAgain(char *buf, int size)
{
    readLine(buf, size);
    trim(buf);
}

/* 비밀번호 입력: 글자 대신 * 를 보여줌. again=1이면 입력칸을 다시 그리지 않음 */
void readSecret(char *buf, int size, int again)
{
    if (!again) drawPrompt(PROMPT);
#ifdef _WIN32
    {
        int n = 0, ch;
        for (;;) {
            ch = _getch();
            if (ch == '\r' || ch == '\n') break;
            if (ch == 3) exit(0);                       /* Ctrl+C */
            if (ch == 0 || ch == 224) { _getch(); continue; }   /* 방향키 등 무시 */
            if (ch == '\b') {
                if (n > 0) { n--; printf("\b \b"); fflush(stdout); }
                continue;
            }
            if (ch >= 32 && ch < 127 && n < size - 1) {
                buf[n++] = (char)ch;
                putchar('*');
                fflush(stdout);
            }
        }
        buf[n] = '\0';
        printf("\n");   /* 엔터를 친 것처럼 다음 줄로 */
        fflush(stdout);
    }
#else
    readLine(buf, size);
#endif
    trim(buf);
}

/* lo~hi 사이 정수를 받을 때까지 반복 */
int readInt(int lo, int hi)
{
    char buf[64], msg[64];
    char *end;
    long v;

    drawPrompt(PROMPT);
    for (;;) {
        readLine(buf, sizeof buf);
        trim(buf);
        v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= lo && v <= hi) return (int)v;
        if (lo == hi) sprintf(msg, "%d번을 입력해 주세요.", lo);
        else          sprintf(msg, "%d~%d 사이의 숫자를 입력해 주세요.", lo, hi);
        inputError(msg);
    }
}

void pauseEnter(void)
{
    char buf[8];
    drawPrompt(C_GRAY "엔터를 누르면 계속합니다..." C_RESET);
    readLine(buf, sizeof buf);
}

/* ───── 기타 ───── */

/* 커서 이동 기능(VT) 켜기 */
void enableConsole(void)
{
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#ifndef _MSC_VER
    /* Dev-C++ / Code::Blocks(MinGW)는 UTF-8로 출력되므로 콘솔도 UTF-8로 맞춤 */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
#endif
}

/* 앞뒤 공백 제거 */
void trim(char *s)
{
    char *start = s;
    size_t n;
    while (*start == ' ' || *start == '\t') start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
    n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t')) s[--n] = '\0';
}

/* 콘솔 문자 인코딩에 맞춰 글자 수 세기 (한글 1글자 = 1) */
int countChars(const char *s)
{
    int n = 0;
    int utf8 = 1;
#ifdef _WIN32
    utf8 = (GetConsoleCP() == CP_UTF8);
#endif
    while (*s) {
        unsigned char c = (unsigned char)*s;
        if (utf8) {
            s++;
            while ((*s & 0xC0) == 0x80) s++;          /* UTF-8 이어지는 바이트 */
        } else {
            s += (c >= 0x81 && s[1] != '\0') ? 2 : 1;  /* CP949 한글은 2바이트 */
        }
        n++;
    }
    return n;
}

/* 화면 칸 수: 영어/숫자 1칸, 한글 2칸 */
int textWidth(const char *s)
{
    int w = 0;
    int utf8 = 1;
#ifdef _WIN32
    utf8 = (GetConsoleOutputCP() == CP_UTF8);
#endif
    while (*s) {
        unsigned char c = (unsigned char)*s;
        if (c < 0x80) { w += 1; s++; continue; }
        w += 2;
        if (utf8) { s++; while ((*s & 0xC0) == 0x80) s++; }
        else      s += (s[1] != '\0') ? 2 : 1;
    }
    return w;
}

void printRight(const char *color, const char *s)
{
    moveCol(LINE_W - textWidth(s) + 1);
    printf("%s%s" C_RESET, color, s);
}

/* 300000 -> "300,000" */
void fmtMoney(long long v, char *out)
{
    char tmp[32];
    int len, i, j = 0, start = 0;
    sprintf(tmp, "%lld", v);
    if (tmp[0] == '-') { out[j++] = '-'; start = 1; }
    len = (int)strlen(tmp);
    for (i = start; i < len; i++) {
        if (i > start && (len - i) % 3 == 0) out[j++] = ',';
        out[j++] = tmp[i];
    }
    out[j] = '\0';
}

/* 만 원 단위로 떨어지면 "5만 원", 아니면 "15,000원" */
void fmtWon(long long v, char *out)
{
    if (v != 0 && v % 10000 == 0) {
        char m[32];
        fmtMoney(v / 10000, m);
        sprintf(out, "%s만 원", m);
    } else {
        char m[32];
        fmtMoney(v, m);
        sprintf(out, "%s원", m);
    }
}
