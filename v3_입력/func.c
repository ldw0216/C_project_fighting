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
    char id[20], pw[20];   // 입력용 임시 칸 (일부러 넉넉하게)

    if (*count >= MAX_STUDENT) {                 // 회원이 꽉 찼으면
        printf("더 이상 가입할 수 없습니다.\n");
        return 0;
    }

    printf("\n===== 회원가입 =====\n");

    // ① 학번
    while (1) {
        printf("학번(9자리): ");
        scanf("%19s", id);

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

    // ② 이름
    printf("이름: ");
    scanf("%29s", s->name);

    // ③ 비밀번호
    while (1) {
        printf("비밀번호(숫자 4자리): ");
        scanf("%19s", pw);

        if (isValidPw(pw))
            break;
        printf("비밀번호는 숫자 4자리로 입력하세요.\n");
    }
    strcpy(s->pw, pw);

        // ④ 듣는 과목
    printf("듣는 과목의 개수(1~%d): ", MAX_SUBJECT);
    s->subjCount = inputRange(1, MAX_SUBJECT);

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
            clearBuffer();      // 숫자 뒤에 남은 엔터 정리
            return num;
        }
        clearBuffer();                 // 실패했으면 찌꺼기 비우기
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

    idx = findStudent(list, count, id);      // 학번으로 학생 찾기
    if (idx == -1) {
        printf("가입되지 않은 학번입니다.\n");
        return -1;
    }

    while (1) {
        printf("비밀번호: ");
        scanf("%19s", pw);

        if (strcmp(list[idx].pw, pw) == 0) {   // 찾은 학생의 비밀번호와 비교
            printf("%s님, 환영합니다!\n", list[idx].name);
            return idx;
        }
        printf("비밀번호가 틀렸습니다.\n");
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

    return num - 1;     // 화면 번호 → 배열 번호
}

void inputDate(int *y, int *m, int *d)
{
    printf("마감 연도(2026~2030): ");
    *y = inputRange(2026, 2030);

    printf("마감 월(1~12): ");
    *m = inputRange(1, 12);

    printf("마감 일(1~31): ");
    *d = inputRange(1, 31);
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

    t->subj = selectSubject(s);                    // 과목 번호 고르기

    printf("과제명: ");
    scanf(" %99[^\n]", t->title);

    inputDate(&t->y, &t->m, &t->d);       // 마감일

    t->done = 0;                        // 처음엔 미완료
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

    v->subj = selectSubject(s);               // 과목 번호 고르기

    printf("영상명: ");
    scanf(" %99[^\n]", v->title);

    inputDate(&v->y, &v->m, &v->d);       // 마감일

    printf("현재 시청률(0~100): ");
    v->rate = inputRange(0, 100);                        // 처음엔 미완료
    s->videoCount++;

    printf("→ [%s] %s (%d-%02d-%02d) 시청률 %d%% 저장 완료!\n",
       s->subjects[v->subj].name, v->title, v->y, v->m, v->d, v->rate);
}