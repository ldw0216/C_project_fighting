/*
 * 웹 시연 전용 보조 파일 (팀 C 코드는 수정하지 않음)
 * 파이프로 연결되면 printf 출력이 버퍼에 쌓여서 화면에 바로 안 나오는 문제가 있어서,
 * main()이 시작되기 전에 출력 버퍼를 꺼 준다. (gcc / clang 전용 문법)
 */
#include <stdio.h>

__attribute__((constructor))
static void web_unbuffered(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
}
