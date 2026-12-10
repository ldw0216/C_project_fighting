#include "func.h"

int findStudent(Student list[], int count, const char *id)
{
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(list[i].id, id) == 0)
            return i;
    }
    return -1;

}

int isValidPw(const char *pw)
{
    int i;

    if (strlen(pw) != LEN_PW)       
        return 0;

    for (i = 0; i < LEN_PW; i++) {
        if (!isdigit((unsigned char)pw[i]))
            return 0;
    }
    return 1;
}

int isValidId(const char *id)
{
    int i;

    if (strlen(id) != LEN_ID)       
        return 0;

    for (i = 0; i < LEN_ID; i++) {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }
    return 1;
}

int signUp(Student list[], int *count)
{
    int i;

    Student *s;
    char id[20], pw[20];   

    if (*count >= MAX_STUDENT) {                 
        printf("더 이상 가입할 수 없습니다.\n");
        return 0;
    }

    printf("\n===== 회원가입 =====\n");

    while (1) {
        printf("학번(9자리, 0: 취소): ");
        scanf("%19s", id);

        if (strcmp(id, "0") == 0) {          
            printf("회원가입을 취소했습니다.\n");
            return 0;
        }
        
        if (!isValidId(id))
            printf("학번은 9자리로 입력하세요.\n");
        else if (findStudent(list, *count, id) != -1)
            printf("이미 가입된 학번입니다.\n");
        else
            break;
    }

    s = &list[*count];
    s->taskCount = 0;
    s->videoCount = 0;
    strcpy(s->id, id);

    printf("이름(0: 취소): ");
    scanf("%29s", s->name);
    if (strcmp(s -> name, "0") == 0) {          
            printf("회원가입을 취소했습니다.\n");
            return 0;
        }

    while (1) {
        printf("비밀번호(숫자 4자리, 0: 취소): ");
        scanf("%19s", pw);

        if (strcmp(pw, "0") == 0) {          
            printf("회원가입을 취소했습니다.\n");
            return 0;
        }

        if (isValidPw(pw))
            break;
        printf("비밀번호는 숫자 4자리로 입력하세요.\n");
    }
    strcpy(s->pw, pw);

    printf("듣는 과목의 개수(1~%d, 0: 취소): ", MAX_SUBJECT);  
    s->subjCount = inputRange(0, MAX_SUBJECT);                 
    if (s->subjCount == 0) {                                    
        printf("회원가입을 취소했습니다.\n");
        return 0;
    }

    for (i = 0; i < s->subjCount; i++) {
        printf("[%d] 과목명: ", i + 1);
        scanf(" %99[^\n]", s->subjects[i].name);

        printf("[%d] 교수명: ", i + 1);
        scanf(" %29[^\n]", s->subjects[i].prof);
    }

    (*count)++;
    printf("%s님, 회원가입이 완료되었습니다!\n", s->name);
    return 1;
}

void clearBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int inputRange(int min, int max)
{
    int num;

    while (1) {
        if (scanf("%d", &num) == 1 && num >= min && num <= max) {
            clearBuffer();      
            return num;
        }
        clearBuffer();                 
        printf("%d ~ %d 사이의 숫자를 입력하세요: ", min, max);
    }
}

int login(Student list[], int count)
{
    char id[20], pw[20];
    int idx;

    printf("\n===== 로그인 =====\n");
    printf("학번: ");
    scanf("%19s", id);

    idx = findStudent(list, count, id);      
    if (idx == -1) {
        printf("가입되지 않은 학번입니다.\n");
        return -1;
    }

    int fail = 0;

    while (1) {
        printf("비밀번호(0: 취소): ");
        scanf("%19s", pw);
        if (strcmp(pw, "0") == 0) {          
            printf("로그인을 취소했습니다.\n");
            return -1;
        }

        if (strcmp(list[idx].pw, pw) == 0) {   
            printf("%s님, 환영합니다!\n", list[idx].name);
            return idx;
        }

        fail++;
        printf("비밀번호가 틀렸습니다. (%d/%d)\n", fail, MAX_LOGIN);

        if (fail >= MAX_LOGIN) {
            lockDelay(LOCK_SEC);
            fail = 0;
        }
    }
}

int selectSubject(Student *s)
{
    int i, num;

    printf("과목을 선택하세요\n");
    for (i = 0; i < s->subjCount; i++) {
        printf(" %d. %s (%s)\n", i + 1, s->subjects[i].name, s->subjects[i].prof);
    }
    printf("선택: ");
    num = inputRange(1, s->subjCount);

    return num - 1;     
}

void inputDate(int *y, int *m, int *d)
{
    int lastDay[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    printf("마감 연도(2026~2030): ");
    *y = inputRange(2026, 2030);

    printf("마감 월(1~12): ");
    *m = inputRange(1, 12);

    printf("마감 일(1~%d): ", lastDay[*m]);
    *d = inputRange(1, lastDay[*m]);
}

void addAssignment(Student *s)
{
    Assignment *t;

    if (s->taskCount >= MAX_ASSIGNMENT) {
        printf("더 이상 과제를 기록할 수 없습니다.\n");
        return;
    }

    printf("\n===== 과제 기록 =====\n");
    t = &s->tasks[s->taskCount];

    t->subj = selectSubject(s);                    
    printf("과제명: ");
    scanf(" %99[^\n]", t->title);

    inputDate(&t->y, &t->m, &t->d);       

    t->done = 0;                        
    s->taskCount++;

    printf("→ [%s] %s (%d-%02d-%02d) 저장 완료!\n",
           s->subjects[t->subj].name, t->title, t->y, t->m, t->d);
}

void addVideo(Student *s)
{
    Video *v;

    if (s->videoCount >= MAX_VIDEO) {
        printf("더 이상 영상을 기록할 수 없습니다.\n");
        return;
    }

    printf("\n===== 영상 기록 =====\n");
    v = &s->videos[s->videoCount];

    v->subj = selectSubject(s);               

    printf("영상명: ");
    scanf(" %99[^\n]", v->title);

    inputDate(&v->y, &v->m, &v->d);       

    printf("현재 시청률(0~100): ");
    v->rate = inputRange(0, 100);                        
    s->videoCount++;

    printf("→ [%s] %s (%d-%02d-%02d) 시청률 %d%% 저장 완료!\n",
       s->subjects[v->subj].name, v->title, v->y, v->m, v->d, v->rate);
}

void printDday(int y, int m, int d)
{
    int dday = calcDday(y, m, d);

    if (dday > 0)
        printf(" D-%d", dday);           
    else if (dday == 0)
        printf(" D-DAY");                
    else
        printf(" D+%d", -dday);         
}

void showTasks(Student *s)
{
    int i, no;                          

    sortByDeadline(s);
    printf("\n===== 남은 과제 =====\n");

    printf("[과제]\n");
    no = 1;                             
    for (i = 0; i < s->taskCount; i++) {
        if (s->tasks[i].done == 1)
            continue;

        printf(" %d. [%s] %s (%d-%02d-%02d)",
               no++,                    
               s->subjects[s->tasks[i].subj].name,
               s->tasks[i].title,
               s->tasks[i].y, s->tasks[i].m, s->tasks[i].d);
        printDday(s->tasks[i].y, s->tasks[i].m, s->tasks[i].d);
        printf("\n");
    }

    printf("[영상]\n");
    no = 1;                             
    for (i = 0; i < s->videoCount; i++) {
        if (s->videos[i].rate == 100)
            continue;

        printf(" %d. [%s] %s (%d-%02d-%02d)",
               no++,
               s->subjects[s->videos[i].subj].name,
               s->videos[i].title,
               s->videos[i].y, s->videos[i].m, s->videos[i].d);
        printDday(s->videos[i].y, s->videos[i].m, s->videos[i].d);
        printf(" 시청률 %d%%\n", s->videos[i].rate);
    }
}

int calcDday(int y, int m, int d)
{
    time_t now = time(NULL);
    struct tm today = *localtime(&now);   
    struct tm due = {0};                  

    today.tm_hour = 0;                    
    today.tm_min = 0;
    today.tm_sec = 0;

    due.tm_year = y - 1900;
    due.tm_mon  = m - 1;
    due.tm_mday = d;
    due.tm_isdst = -1;

    return (int)(difftime(mktime(&due), mktime(&today)) / 86400);
}

void completeTask(Student *s)
{
    int i, num, act;
    Assignment *t;

    if (s->taskCount == 0) {
        printf("등록된 과제가 없습니다.\n");
        return;
    }

    printf("\n--- 과제 목록 ---\n");
    for (i = 0; i < s->taskCount; i++) {
        t = &s->tasks[i];
        printf(" %d. [%s] %s %s\n", i + 1,
               s->subjects[t->subj].name, t->title,
               t->done == 1 ? "(완료)" : "");
    }

    printf("번호 선택: ");
    num = inputRange(1, s -> taskCount) - 1; 
    t = &s->tasks[num];       

    printf("1. 완료 처리  2. 삭제\n선택: ");
    act = inputRange(1, 2);

    if (act == 1) {
        t -> done = 1;                        
        printf("완료 처리되었습니다.\n");
    } else {
        for (i = num; i < s -> taskCount - 1; i++)     
            s->tasks[i] = s->tasks[i + 1];  
        s -> taskCount--;                            
        printf("삭제되었습니다.\n");
    }
}

void manageVideo(Student *s)
{
    int i, num, act;
    Video *v;

    if (s->videoCount == 0) {
        printf("등록된 영상 과제가 없습니다.\n");
        return;
    }

    printf("\n--- 영상 과제 목록 ---\n");
    for (i = 0; i < s->videoCount; i++) {
        v = &s->videos[i];
        printf(" %d. [%s] %s %s\n", i + 1,
               s->subjects[v->subj].name, v->title,
               v-> rate == 100 ? "(완료)" : "");
    }

    printf("번호 선택: ");
    num = inputRange(1, s -> videoCount) - 1; 
    v = &s->videos[num];       

    printf("1. 시청률 수정 2. 삭제\n선택: ");
    act = inputRange(1, 2);

    if (act == 1) {
        printf("새 시청률(0~100): ");
        v -> rate = inputRange(0, 100);                        
        printf("시청률이 %d%%로 수정되었습니다.\n", v->rate);
    } else {
        for (i = num; i < s -> videoCount - 1; i++)     
            s->videos[i] = s->videos[i + 1];  
        s -> videoCount--;                            
        printf("삭제되었습니다.\n");
    }
}

void completeOrDelete(Student *s)
{
    int type;

    sortByDeadline(s);          

    printf("\n1. 과제  2. 영상 과제\n선택: ");
    type = inputRange(1, 2);
    if (type == 1)
        completeTask(s);
    else
        manageVideo(s);
}

int dateValue(int y, int m, int d)
{
    return y * 10000 + m * 100 + d;
}

void sortByDeadline(Student *s)
{
    int i, j;
    Assignment tmpT;
    Video tmpV;

    for (i = 0; i < s->taskCount - 1; i++) {
        for (j = 0; j < s->taskCount - 1 - i; j++) {
            if (dateValue(s->tasks[j].y, s->tasks[j].m, s->tasks[j].d) >
                dateValue(s->tasks[j + 1].y, s->tasks[j + 1].m, s->tasks[j + 1].d)) {
                tmpT = s->tasks[j];
                s->tasks[j] = s->tasks[j + 1];
                s->tasks[j + 1] = tmpT;
            }
        }
    }

    for (i = 0; i < s->videoCount - 1; i++) {
        for (j = 0; j < s->videoCount - 1 - i; j++) {
            if (dateValue(s->videos[j].y, s->videos[j].m, s->videos[j].d) >
                dateValue(s->videos[j + 1].y, s->videos[j + 1].m, s->videos[j + 1].d)) {
                tmpV = s->videos[j];
                s->videos[j] = s->videos[j + 1];
                s->videos[j + 1] = tmpV;
            }
        }
    }
}

void lockDelay(int sec)
{
    int i;

    printf("비밀번호 %d회 실패! %d초 동안 잠깁니다.\n", MAX_LOGIN, sec);
    for (i = sec; i > 0; i--) {
        printf("\r남은 시간: %2d초 ", i);
        fflush(stdout);
        SLEEP_1SEC();
    }
    printf("\r잠금이 해제되었습니다.      \n");
}

void saveData(Student list[], int count)
{
    FILE *fp = fopen(DATA_FILE, "wb");            
    if (fp == NULL) {
        printf("저장 실패!\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, fp);           
    fwrite(list, sizeof(Student), count, fp);     
    fclose(fp);                                   
}

int loadData(Student list[])
{
    int count = 0;
    FILE *fp = fopen(DATA_FILE, "rb");            
    if (fp == NULL)                               
        return 0;                                 

    fread(&count, sizeof(int), 1, fp);
    fread(list, sizeof(Student), count, fp);      
    fclose(fp);
    printf("저장된 회원 %d명을 불러왔습니다.\n", count);
    return count;
}


void addSubject(Student *s)
{
    Subject *sub;

    if (s->subjCount >= MAX_SUBJECT) {
        printf("과목은 최대 %d개까지 등록할 수 있습니다.\n", MAX_SUBJECT);
        return;
    }
    sub = &s->subjects[s->subjCount];          

    printf("과목명: ");
    scanf(" %99[^\n]", sub->name);
    printf("교수명: ");
    scanf(" %29[^\n]", sub->prof);

    s->subjCount++;                           
    printf("→ [%s] 과목이 추가되었습니다.\n", sub->name);
}

int hasTask(Student *s, int idx)
{
    int i;

    for (i = 0; i < s->taskCount; i++)
        if (s->tasks[i].subj == idx)           
            return 1;
    for (i = 0; i < s->videoCount; i++)
        if (s->videos[i].subj == idx)          
            return 1;
    return 0;                                  
}

void deleteSubject(Student *s)
{
    int i, num;

    if (s->subjCount <= 1) {
        printf("과목은 최소 1개 있어야 합니다.\n");
        return;
    }
    num = selectSubject(s);                    

    if (hasTask(s, num)) {                     
        printf("이 과목에 기록된 과제·영상이 있어 삭제할 수 없습니다.\n");
        return;
    }

    for (i = num; i < s->subjCount - 1; i++)   
        s->subjects[i] = s->subjects[i + 1];  
    s->subjCount--;

    for (i = 0; i < s->taskCount; i++)         
        if (s->tasks[i].subj > num)
            s->tasks[i].subj--;                
    for (i = 0; i < s->videoCount; i++)
        if (s->videos[i].subj > num)
            s->videos[i].subj--;              

    printf("삭제되었습니다.\n");
}

void manageSubject(Student *s)
{
    int i, menu;

    printf("\n===== 과목 관리 =====\n");
    for (i = 0; i < s->subjCount; i++)
        printf(" %d. %s (%s)\n", i + 1, s->subjects[i].name, s->subjects[i].prof);
    printf("1. 과목 추가  2. 과목 삭제  0. 돌아가기\n선택: ");
    menu = inputRange(0, 2);

    if (menu == 1)
        addSubject(s);
    else if (menu == 2)
        deleteSubject(s);
}
