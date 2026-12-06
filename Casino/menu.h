/*
 * menu.h
 * 시작 / 메인 / 이벤트 보상 / 충전소 / 게임 입장 화면
 */
#ifndef MENU_H
#define MENU_H

#include "casino.h"

void   startScreen(void);
void   endScreen(void);
Screen mainScreen(void);
Screen rewardScreen(void);
Screen chargeScreen(void);
Screen lobbyScreen(void);
Screen attendScreen(void);
Screen rankingScreen(void);

Screen goLobby(void);              /* 소지 머니 0원이면 충전소로 */
Screen afterCharge(Screen self);   /* 충전소 게임이 끝난 뒤 공통 메뉴 */

#endif
