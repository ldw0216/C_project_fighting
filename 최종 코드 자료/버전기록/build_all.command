#!/bin/bash
cd "$(dirname "$0")"
for d in v*/; do
  echo "== $d"
  (cd "$d" && gcc main.c func.c -o app && echo "  app 생성 완료")
done
echo; echo "끝! 실행하려면 버전 폴더에서 ./app"
