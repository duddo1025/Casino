/*
 * save.c
 * 플레이어 저장 / 불러오기 / 로그인
 */
#include "save.h"

typedef struct {
    char name[64];
    unsigned long pwHash;
    long long money;
    int plays;
    int rewardClaimed;
    int challengesUsed;
    int lastDay;
    int anxiety;
    int attendDays;
    int lastAttendDay;
} Record;

static Record recs[MAX_PLAYERS];
static int recCount = 0;
static int loaded = 0;
static int cur = -1;   /* 지금 로그인한 플레이어 번호 */

/* 비밀번호를 그대로 저장하지 않으려고 숫자로 바꿈 (djb2 해시) */
static unsigned long hashPw(const char *s)
{
    unsigned long h = 5381;
    while (*s) h = (h * 33 + (unsigned char)*s++) & 0xFFFFFFFFUL;   /* 32비트로 고정 */
    return h;
}

int todayStamp(void)
{
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    return (lt->tm_year + 1900) * 10000 + (lt->tm_mon + 1) * 100 + lt->tm_mday;
}

/* 파일에서 전체 플레이어 읽기 (처음 한 번) */
static void loadAll(void)
{
    FILE *fp;
    char line[256];

    if (loaded) return;
    loaded = 1;
    recCount = 0;

    fp = fopen(SAVE_FILE, "r");
    if (!fp) return;   /* 처음 실행이면 파일이 없음 */

    while (recCount < MAX_PLAYERS && fgets(line, sizeof line, fp)) {
        Record r;
        memset(&r, 0, sizeof r);
        if (sscanf(line, "%63[^\t]\t%lu\t%lld\t%d\t%d\t%d\t%d\t%d\t%d\t%d",
                   r.name, &r.pwHash, &r.money, &r.plays,
                   &r.rewardClaimed, &r.challengesUsed, &r.lastDay,
                   &r.anxiety, &r.attendDays, &r.lastAttendDay) >= 7) {
            recs[recCount++] = r;
        }
    }
    fclose(fp);
}

static void writeAll(void)
{
    FILE *fp = fopen(SAVE_FILE, "w");
    int i;
    if (!fp) return;
    for (i = 0; i < recCount; i++) {
        fprintf(fp, "%s\t%lu\t%lld\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                recs[i].name, recs[i].pwHash, recs[i].money, recs[i].plays,
                recs[i].rewardClaimed, recs[i].challengesUsed, recs[i].lastDay,
                recs[i].anxiety, recs[i].attendDays, recs[i].lastAttendDay);
    }
    fclose(fp);
}

static int findIndex(const char *name)
{
    int i;
    loadAll();
    for (i = 0; i < recCount; i++)
        if (strcmp(recs[i].name, name) == 0) return i;
    return -1;
}

int playerExists(const char *name)
{
    return findIndex(name) >= 0;
}

int loginPlayer(const char *name, const char *pw)
{
    int i = findIndex(name);
    Record *r;
    if (i < 0 || recs[i].pwHash != hashPw(pw)) return 0;

    r = &recs[i];
    cur = i;
    memset(&P, 0, sizeof P);
    strcpy(P.name, r->name);
    P.money = r->money;
    P.plays = r->plays;
    P.rewardClaimed = r->rewardClaimed;
    P.challengesUsed = r->challengesUsed;
    P.lastDay = r->lastDay;
    P.anxiety = r->anxiety;
    P.attendDays = r->attendDays;
    P.lastAttendDay = r->lastAttendDay;
    return 1;
}

int createPlayer(const char *name, const char *pw)
{
    Record *r;
    loadAll();
    if (recCount >= MAX_PLAYERS) return 0;

    r = &recs[recCount];
    memset(r, 0, sizeof *r);
    strcpy(r->name, name);
    r->pwHash = hashPw(pw);
    r->lastDay = todayStamp();
    cur = recCount++;

    memset(&P, 0, sizeof P);
    strcpy(P.name, name);
    P.lastDay = r->lastDay;
    saveGame();
    return 1;
}

void saveGame(void)
{
    Record *r;
    if (cur < 0) return;
    r = &recs[cur];
    r->money = P.money;
    r->plays = P.plays;
    r->rewardClaimed = P.rewardClaimed;
    r->challengesUsed = P.challengesUsed;
    r->lastDay = P.lastDay;
    r->anxiety = P.anxiety;
    r->attendDays = P.attendDays;
    r->lastAttendDay = P.lastAttendDay;
    writeAll();
}

int refreshDay(void)
{
    int d = todayStamp();
    if (P.lastDay == d) return 0;
    P.lastDay = d;
    P.challengesUsed = 0;
    P.anxiety /= 2;          /* 하루 쉬면 불안도 절반 */
    saveGame();
    return 1;
}

int loadRanking(RankEntry *out, int max)
{
    int i, j, n = 0;
    loadAll();
    for (i = 0; i < recCount && n < max; i++) {
        strcpy(out[n].name, recs[i].name);
        out[n].money = recs[i].money;
        out[n].plays = recs[i].plays;
        n++;
    }
    /* 보유 머니가 많은 순 (같으면 플레이 횟수가 적은 순) */
    for (i = 1; i < n; i++) {
        RankEntry key = out[i];
        j = i - 1;
        while (j >= 0 && (out[j].money < key.money ||
                          (out[j].money == key.money && out[j].plays > key.plays))) {
            out[j + 1] = out[j];
            j--;
        }
        out[j + 1] = key;
    }
    return n;
}
