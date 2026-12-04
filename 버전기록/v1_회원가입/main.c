#include "func.h"

int main(void)
{
    Student students[MAX_STUDENT];
    int studentCount = 0;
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
            signUp(students, &studentCount);
            break;
        case 2:
            printf("아직 준비 중인 기능입니다.\n");
            break;
        case 0:
            printf("프로그램을 종료합니다.\n");
            return 0;
        }
    }
}
