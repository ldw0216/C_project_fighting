#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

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

#define DATA_FILE "data.dat"


#ifdef _WIN32
    #include <windows.h>
    #define SLEEP_1SEC() Sleep(1000)  
#else 
    #include <unistd.h>
    #define SLEEP_1SEC() sleep(1)     
#endif

typedef struct{
    char name[LEN_SUBJECT];
    char prof[LEN_PROFESSOR];
} Subject;

typedef struct {
    int  subj;                  
    char title[LEN_TITLE];         
    int  y, m, d;               
    int  done;                
} Assignment;

typedef struct {
    int  subj;                  
    char title[LEN_TITLE];         
    int  y, m, d;               
    int  rate;                
} Video;

typedef struct{
    char id[LEN_ID + 1];
    char name[LEN_NAME];
    char pw[LEN_PW + 1];

    Subject subjects[MAX_SUBJECT];
    int subjCount;

    Assignment tasks[MAX_ASSIGNMENT];   
    int taskCount;              

    Video videos[MAX_VIDEO];       
    int videoCount;             
} Student;


int  findStudent(Student list[], int count, const char *id);
int  isValidPw(const char *pw);
int isValidId(const char *id);
int  signUp(Student list[], int *count);
void clearBuffer(void);
int  inputRange(int min, int max);
int  login(Student list[], int count);
void mainMenu(Student *s, Student list[], int count);
int  selectSubject(Student *s);
void inputDate(int *y, int *m, int *d);
void addAssignment(Student *s);
void addVideo(Student *s);
void showTasks(Student *s);
int calcDday(int y, int m, int d);
void printDday(int y, int m, int d);
void completeOrDelete(Student *s);
void completeTask(Student *s);
void manageVideo(Student *s);
int dateValue(int y, int m, int d);
void sortByDeadline(Student *s);
void lockDelay(int sec);
void saveData(Student list[], int count);
int  loadData(Student list[]);
void addSubject(Student *s);
int  hasTask(Student *s, int idx);
void deleteSubject(Student *s);
void manageSubject(Student *s);



#endif
