/*
 * art.h
 * 글자로 그리는 그림: 카드, 주사위, 큰 숫자, 슬롯 릴, 구슬
 *
 * ♠ ◆ 같은 기호는 콘솔에 따라 1칸 또는 2칸을 차지해서 줄이 어긋날 수 있다.
 * 그래서 테두리는 moveCol()로 정확한 칸에 찍는다.
 */
#ifndef ART_H
#define ART_H

#include "casino.h"

#define CARD_BACK  (-2)   /* 뒷면 카드 */
#define CARD_PLAIN (-1)   /* 무늬 없는 숫자 카드 (인디언포커) */

/* 카드 n장을 가로로 그림. suit: 0~3 무늬, CARD_PLAIN, CARD_BACK */
void drawCards(const char *const ranks[], const int suits[], int n, int col);

/* 주사위 n개를 가로로 그림 + 아래에 번호 (showNum=1) */
void drawDice(const int d[], int n, int col, int showNum);

/* 큰 숫자 하나 (1~9) */
void drawBigDigit(int digit, int col);

/* 슬롯머신 틀 + 가운데 줄 */
void drawSlotFrame(const char *const sym[3], int col);
void redrawSlotLine(const char *const sym[3], int col);   /* 가운데 줄만 다시 그림 */

/* 구슬 n개 (5개씩 묶음) */
void drawMarbles(int n, int col);

#endif
