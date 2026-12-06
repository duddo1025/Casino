/*
 * games.h
 * 카지노 게임: 블랙잭 / 인디언포커 / 요트다이스 / 홀짝 / 슬롯머신
 * + 베팅 공통 처리
 */
#ifndef GAMES_H
#define GAMES_H

#include "casino.h"

/* 각 게임 (blackjack.c, indianpoker.c, yacht.c, oddeven.c, slot.c) */
Screen blackjackScreen(void);
Screen indianScreen(void);
Screen yachtScreen(void);
Screen oddevenScreen(void);
Screen slotScreen(void);

/* 베팅 공통 (bet.c) */
#define BET_BACK   0     /* 뒤로가기 */
#define BET_BROKE  (-1)  /* 소지 머니 부족 */
#define BET_REST   (-2)  /* '잠깐 쉬어가세요'에서 쉬어가기 */

long long askBet(const char *title, const char *const rules[], int ruleCount);
Screen    betExit(long long bet);                 /* askBet이 0/-1일 때 갈 화면 */
void      betLine(long long bet);                 /* 베팅: @@ */
void      settle(long long ret, long long bet);   /* 결과 화면 전에 돈 반영 */
void      payout(long long ret, long long bet);   /* 결과 금액 표시 (settle 안 했으면 지급도) */
Screen    afterCasino(Screen self);               /* 게임이 끝난 뒤 공통 메뉴 */

#endif
