#include "func.h"

int main(void)
{
    int idx;
    Student students[MAX_STUDENT];   
    int studentCount = loadData(students);  
    int menu;

    while (1) {
        printf("\n===== 과제·영상강의 관리 =====\n");
        printf("1. 회원가입\n");
        printf("2. 로그인\n");
        printf("0. 종료\n");
        printf("선택: ");
        menu = inputRange(0, 2);

        switch (menu) {
        case 1:
            if (signUp(students, &studentCount))
                saveData(students, studentCount);
            break;
        case 2:
            idx = login(students, studentCount);
            if (idx != -1)
                mainMenu(&students[idx], students, studentCount);      
            break;
        case 0:
            printf("프로그램을 종료합니다.\n");
            return 0;
        default:
            printf("잘못된 번호입니다.\n");
        }
    }
}

void mainMenu(Student *s, Student list[], int count)
{
    int menu;

    while (1) {
        printf("\n===== 메인 메뉴 (%s님) =====\n", s->name);
        printf("1. 과제 기록\n");
        printf("2. 영상 과제 기록\n");
        printf("3. 과제 확인\n");
        printf("4. 과제 완료 처리 및 삭제\n");
        printf("5. 과목 관리\n");
        printf("0. 로그아웃\n");
        printf("선택: ");
        menu = inputRange(0, 5);

        switch (menu) {
        case 1:
            addAssignment(s);
            saveData(list, count);      
            break;
        case 2:
            addVideo(s);
            saveData(list, count);      
            break;
        case 3:
            showTasks(s);               
            break;
        case 4:
            completeOrDelete(s);
            saveData(list, count);
            break;
        case 5:                                
            manageSubject(s);                  
            saveData(list, count);             
            break;
        case 0:                                 
            printf("로그아웃되었습니다.\n");
            return;
        }
    }
}

