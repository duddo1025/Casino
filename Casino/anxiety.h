/*
 * anxiety.h
 * 불안도: 지거나 크게 걸수록 오르고, 이기거나 쉬면 내려감.
 * 화면 오른쪽에 세로 막대로 표시하고, 70% 이상이면 '잠깐 쉬어가세요' 경고.
 */
#ifndef ANXIETY_H
#define ANXIETY_H

#include "casino.h"

void anxietyStart(void);                            /* 로그인 직후 */
void anxietyTick(void);                             /* 시간이 지나면 조금씩 내려감 */
void anxietyOnBet(long long bet, long long before); /* 큰 베팅, 올인 */
void anxietyOnResult(long long diff);               /* 결과: 잃음 +, 땀 - */
void anxietyRest(void);                             /* 쉬어가기 */
int  anxietyNeedWarn(void);                         /* 경고를 띄울 때면 1 */
int  anxietyLossStreak(void);
void drawGauge(void);                               /* 화면 오른쪽 막대 그래프 */

#endif
