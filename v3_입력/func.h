#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENT 20
#define MAX_SUBJECT 10
#define MAX_ASSIGNMENT 10
#define MAX_VIDEO 10

#define LEN_ID 9
#define LEN_NAME 30
#define LEN_PW 4
#define LEN_SUBJECT 100
#define LEN_PROFESSOR 30
#define LEN_TITLE 100

#define MAX_LOGIN 5
#define LOCK_SEC 30

typedef struct{
    char name[LEN_SUBJECT];
    char prof[LEN_PROFESSOR];
} Subject;

typedef struct {
    int  subj;                  // 과목 번호 (subjects 배열의 인덱스)
    char title[LEN_TITLE];         // 과제명
    int  y, m, d;               // 마감일
    int  done;                // 완료 여부 (0: 미완료, 1: 완료)
} Assignment;

typedef struct {
    int  subj;                  // 과목 번호
    char title[LEN_TITLE];         // 영상 제목
    int  y, m, d;               // 마감일
    int  rate;                // 시청률 (0~100)
} Video;

typedef struct{
    char id[LEN_ID + 1];
    char name[LEN_NAME];
    char pw[LEN_PW + 1];

    Subject subjects[MAX_SUBJECT];
    int subjCount;

    Assignment tasks[MAX_ASSIGNMENT];   // 과제 배열
    int taskCount;              // 기록한 과제 수

    Video videos[MAX_VIDEO];       // 영상 과제 배열
    int videoCount;             // 기록한 영상 수
} Student;


int  findStudent(Student list[], int count, const char *id);
int  isValidPw(const char *pw);
int isValidId(const char *id);
int  signUp(Student list[], int *count);
void clearBuffer(void);
int  inputRange(int min, int max);
int  login(Student list[], int count);
void mainMenu(Student *s);
int  selectSubject(Student *s);
void inputDate(int *y, int *m, int *d);
void addAssignment(Student *s);
void addVideo(Student *s);



#endif
