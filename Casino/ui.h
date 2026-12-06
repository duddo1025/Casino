/*
 * ui.h
 * 색상, 화면 틀, 입력 처리 함수
 *
 * 모든 화면은 이 모양으로 나온다.
 *
 *  ==================================================   <- screenStart (금색)
 *
 *  *제목*                               보유 100,000원
 *
 *  내용
 *  [ TIP ] : 설명은 회색                                <- printRule
 *
 *  --------------------------------------------------   <- divider
 *  1. 메뉴                                              <- menuItem (번호 금색)
 *  0. 뒤로가기
 *  ▶ _                                                  <- readInt
 *
 *  ==================================================
 */
#ifndef UI_H
#define UI_H

#include "casino.h"

/* ───── 색상 (콘솔 VT 색 코드) ───── */
#define C_RESET "\033[0m"
#define C_BOLD  "\033[1m"
#define C_GOLD  "\033[93m"   /* 틀, 제목, 메뉴 번호 */
#define C_GREEN "\033[92m"   /* 돈, 승리 */
#define C_RED   "\033[91m"   /* 잃은 돈, 패배, 빨간 카드 */
#define C_CYAN  "\033[96m"   /* 점수, 강조 숫자 */
#define C_GRAY  "\033[90m"   /* TIP, 설명 */
#define C_WHITE "\033[97m"

#define LINE_W  50
#define LINE    C_GOLD "==================================================" C_RESET
#define DIVIDER C_GRAY "--------------------------------------------------" C_RESET

/* ───── 화면 틀 ───── */
void screenStart(const char *title);    /* 윗줄 + 제목 + 오른쪽에 보유 머니 */
void divider(void);
void screenClose(void);                 /* 입력 없이 끝나는 화면의 아랫줄 */
void messageScreen(const char *title, const char *msg);
void moneyLine(void);                   /* ** 현재 보유 머니: @@원 ** */
void printRule(const char *s);          /* [ TIP ] 줄은 회색으로 */
void menuItem(int num, const char *label);
void menuInline(const char *first, ...);/* "1","히트","2","스탠드",NULL -> 한 줄 메뉴 */
void resultLine(int kind, const char *text);   /* kind: 1 승리(초록) 0 무승부 -1 패배(빨강) */
void flashLine(const char *text);       /* 잭팟, 블랙잭: 반짝이는 글자 */
void moveCol(int col);                  /* 커서를 col번째 칸으로 */

/* ───── 입력 (입력칸 아래에 빈 줄과 ===== 를 미리 그려둠) ───── */
int  readInt(int lo, int hi);
void readText(char *buf, int size);
void readTextAgain(char *buf, int size);
void readSecret(char *buf, int size, int again);
void inputError(const char *msg);
void pauseEnter(void);

/* ───── 기타 ───── */
void enableConsole(void);
void trim(char *s);
int  countChars(const char *s);
int  textWidth(const char *s);           /* 화면에서 차지하는 칸 수 (한글 2칸) */
void printRight(const char *color, const char *s);  /* 줄 오른쪽 끝에 맞춰 출력 */
void fmtMoney(long long v, char *out);
void fmtWon(long long v, char *out);

#endif
