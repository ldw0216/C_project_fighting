# 대학생 과제·영상강의 관리 프로그램 — 버전 기록 (팀 화이팅)

| 버전 | 날짜 | 추가·변경된 함수 | 기능 |
|---|---|---|---|
| v1 | 11/10 | findStudent, isValidId, isValidPw, signUp, clearBuffer, inputRange | 회원가입 (학번 9자리·비밀번호 4자리 검사, 과목·교수 입력) |
| v2 | 11/11 | login, mainMenu | 로그인, 메인 메뉴 틀 |
| v3 | 11/11 | selectSubject, inputDate, addAssignment, addVideo | 과제·영상 과제 입력 |
| v4 | 11/11 | showTasks, calcDday, printDday | 과제 확인 + D-day 출력 (중간발표 제출본) |
| v5 | 12/04 | completeOrDelete, completeTask, manageVideo / inputDate 수정 | 완료 처리·시청률 수정·삭제, 월별 마지막 날짜 검사 |
| v6 | 12/04 | dateValue, sortByDeadline, lockDelay / login 수정 | 마감 임박순 정렬(버블 정렬) + 부가 기능: 비밀번호 5회 실패 시 30초 잠금 (Windows·Mac 공용) |
| v7 | 12/04 | signUp·login·showTasks·completeOrDelete 수정 | 회원가입·로그인 중 0 입력 시 취소, 남은 과제 번호 1부터, 완료·삭제 목록도 마감순 |
| v8 | 12/04 | saveData, loadData / main·mainMenu 수정 | 외부 저장: data.dat 파일에 회원·과목·과제·영상 저장, 실행 시 불러오기 |
| v9 | 12/04 | addSubject, deleteSubject, hasTask, manageSubject / mainMenu 5번 추가 | 과목 관리: 과목 추가·삭제 (과제가 남은 과목은 삭제 불가, 삭제 후 과제의 과목 번호 자동 조정) |
| 최종본 | 12/04 | — | v9와 같은 코드 + Windows용 app.exe |

- v3, v4: 당시 저장해 둔 압축 파일(중간 발표용 프로그램.zip, 화이팅_중간발표_소스코드.zip)의 코드 그대로
- v1, v2: 따로 저장해 둔 파일이 없어서 v3 코드에서 그 이후 추가된 함수를 빼고 재구성
- v5: main.c 메뉴 4번을 completeOrDelete와 연결
- v6: 같은 날 이어서 작업해 따로 저장한 파일이 없어서, v7에서 중간 취소 기능을 빼고 재구성
- v7, v8, v9: 작업을 마친 코드 그대로

## 실행 방법 (Mac)
build_all.command 를 더블클릭하면 각 버전 폴더에 실행 파일 app 이 만들어짐.
직접 할 때: 버전 폴더에서 `gcc main.c func.c -o app` 후 `./app`
v8부터는 실행한 폴더에 data.dat(저장 파일)이 생김.
