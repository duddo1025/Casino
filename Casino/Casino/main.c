/*
 * main.c
 * 카지노 미니게임 - 프로그램 시작점, 화면 전환
 *
 * 파일 구성
 *   casino.h           설정값, 자료형, 전역 변수 선언
 *   ui.h / ui.c        색상, 화면 틀, 입력 처리
 *   art.h / art.c      카드, 주사위, 큰 숫자, 슬롯, 구슬 그림
 *   menu.h / menu.c    시작, 메인, 이벤트 보상, 충전소, 게임 입장
 *   charge.h/charge.c  충전소 게임 (가위바위보, 숫자 맞추기, 수 암기)
 *   games.h / bet.c    카지노 게임 선언, 베팅 공통 처리
 *   blackjack.c        블랙잭
 *   indianpoker.c      인디언포커
 *   yacht.c            요트다이스
 *   oddeven.c          홀짝
 *   slot.c             슬롯머신
 *   save.h / save.c    로그인, 저장, 불러오기, 랭킹
 *   anxiety.h/.c       불안도 계산, 오른쪽 막대 그래프
 */
#include "casino.h"
#include "ui.h"
#include "menu.h"
#include "charge.h"
#include "games.h"
#include "save.h"
#include "anxiety.h"

/* 전역 변수 정의 */
Player P;
int showMoveMsg = 0;
int directStart = 0;

int main(void)
{
    Screen s = S_MAIN;

    enableConsole();
    srand((unsigned)time(NULL));

    startScreen();

    while (s != S_QUIT) {
        anxietyTick();
        saveGame();   /* 화면이 바뀔 때마다 자동 저장 */
        switch (s) {
        case S_MAIN:      s = mainScreen();      break;
        case S_REWARD:    s = rewardScreen();    break;
        case S_LOBBY:     s = lobbyScreen();     break;
        case S_CHARGE:    s = chargeScreen();    break;
        case S_RPS:       s = rpsScreen();       break;
        case S_UPDOWN:    s = updownScreen();    break;
        case S_MEMORY:    s = memoryScreen();    break;
        case S_BLACKJACK: s = blackjackScreen(); break;
        case S_INDIAN:    s = indianScreen();    break;
        case S_YACHT:     s = yachtScreen();     break;
        case S_ODDEVEN:   s = oddevenScreen();   break;
        case S_SLOT:      s = slotScreen();      break;
        case S_RANKING:   s = rankingScreen();   break;
        case S_ATTEND:    s = attendScreen();    break;
        default:          s = S_QUIT;            break;
        }
    }

    endScreen();
    return 0;
}
