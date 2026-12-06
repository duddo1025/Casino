/*
 * casino.h
 * 프로젝트 전체에서 쓰는 설정값, 자료형, 전역 변수 선언
 */
#ifndef CASINO_H
#define CASINO_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef _WIN32
#define _DEFAULT_SOURCE   /* 리눅스에서 usleep 사용 */
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR()      (fflush(stdout), system("cls"))
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#define CLEAR()      (fflush(stdout), system("clear"))
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

/* ───── 게임 설정 ───── */
#define MAX_NAME_CHARS    9        /* 이름 최대 글자 수 */
#define DAILY_CHALLENGES  3        /* 충전소 1일 도전 가능 횟수 */
#define SIGNUP_REWARD     100000   /* 신규가입 머니 */
#define RPS_REWARD        100000   /* 가위바위보 승리 머니 */
#define UPDOWN_TRIES      7        /* 숫자 맞추기 제한 횟수 */
#define MEMORY_COUNT      10       /* 수 암기에서 보여줄 숫자 개수 */
#define MEMORY_SHOW_MS    1000     /* 숫자 하나 보여주는 시간 */
#define MEMORY_BLANK_MS   400      /* 숫자 사이 빈 화면 시간 */
#define BET_UNIT          10000    /* 베팅 단위 (만 원) */
#define MAX_BET_UNITS     100000   /* 최대 베팅 (10억 원) */
#define ANX_WARN          70       /* 불안도가 이 이상이면 '잠깐 쉬어가세요' */
#define ATTEND_DAYS       30       /* 출석 이벤트 기간 */

/* 화면 종류 */
typedef enum {
    S_MAIN, S_REWARD, S_LOBBY, S_CHARGE,
    S_RPS, S_UPDOWN, S_MEMORY,
    S_BLACKJACK, S_INDIAN, S_YACHT, S_ODDEVEN, S_SLOT,
    S_RANKING, S_ATTEND,
    S_QUIT
} Screen;

/* 플레이어 정보 */
typedef struct {
    char name[64];
    long long money;
    int plays;            /* 플레이 횟수 (카지노 게임) */
    int rewardClaimed;    /* 신규가입 머니 받았는지 */
    int challengesUsed;   /* 오늘 사용한 충전소 도전 횟수 */
    int lastDay;          /* 마지막으로 접속한 날짜 (예: 20261206) */
    int anxiety;          /* 불안도 0~100 (%) */
    int attendDays;       /* 출석한 날 수 (0~30) */
    int lastAttendDay;    /* 마지막으로 출석한 날짜 */
} Player;

/* 전역 변수 (main.c에 정의) */
extern Player P;
extern int showMoveMsg;   /* 1이면 충전소 위에 '소지 머니 부족' 문구 표시 */
extern int directStart;   /* 1이면 '다시하기'라서 게임 설명 화면을 건너뜀 */

#endif
