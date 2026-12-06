/*
 * save.h
 * 플레이어 저장 / 불러오기 / 로그인
 *
 * 저장 파일: casino_save.txt (프로그램을 실행한 폴더)
 * 한 줄에 플레이어 한 명:
 *   이름 [탭] 비밀번호해시 [탭] 머니 [탭] 플레이횟수 [탭] 이벤트수령 [탭] 도전횟수 [탭] 날짜
 *   [탭] 불안도 [탭] 출석일수 [탭] 마지막출석날짜
 * (예전 파일처럼 앞의 7개만 있어도 읽힘)
 */
#ifndef SAVE_H
#define SAVE_H

#include "casino.h"

#define SAVE_FILE    "casino_save.txt"
#define MAX_PLAYERS  100

int  playerExists(const char *name);                  /* 저장된 이름이면 1 */
int  loginPlayer(const char *name, const char *pw);   /* 비밀번호가 맞으면 P에 불러오고 1 */
int  createPlayer(const char *name, const char *pw);  /* 새 플레이어 만들고 저장. 가득 차면 0 */
void saveGame(void);                                  /* 현재 P를 파일에 저장 */
int  refreshDay(void);                                /* 날짜가 바뀌었으면 도전 횟수 초기화하고 1 */
int  todayStamp(void);                                /* 오늘 날짜 (예: 20261206) */

/* 랭킹용 */
typedef struct {
    char name[64];
    long long money;
    int plays;
} RankEntry;

int  loadRanking(RankEntry *out, int max);            /* 보유 머니 순으로 채우고 인원 수 반환 */

#endif
