#!/bin/bash
# fullcode 파일의 문제 헤더를 파싱해 문제 디렉토리에 복사 및 커밋
# usage: ./auto_commit.sh [file]   (기본값: 스크립트 위치의 fullcode.cpp)

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC="${1:-$SCRIPT_DIR/fullcode.cpp}"

if [ ! -f "$SRC" ]; then
    echo "파일 없음: $SRC" >&2
    exit 1
fi

# "Easy | ", "Medium | ", "Hard | " 로 시작하는 첫 줄만 사용 (아래쪽 번역 헤더 제외)
HEADER="$(grep -m1 -E '^[[:space:]]*(Easy|Medium|Hard) \| [0-9]+\. ' "$SRC" | tr -d '\r' || true)"
if [ -z "$HEADER" ]; then
    echo "문제 헤더(Easy|Medium|Hard | N. Title)를 찾을 수 없음: $SRC" >&2
    exit 1
fi

NUM="$(echo "$HEADER" | sed -E 's/^[[:space:]]*[A-Za-z]+ \| ([0-9]+)\. .*/\1/')"
NUM="$((10#$NUM))"
TITLE="$(echo "$HEADER" | sed -E 's/^[[:space:]]*[A-Za-z]+ \| [0-9]+\. //')"

# 제목 -> slug 변환 (소문자화, 영숫자/공백/하이픈 외 문자 제거, 공백 -> 하이픈)
SLUG="$(echo "$TITLE" | tr '[:upper:]' '[:lower:]' \
    | LC_ALL=C sed -E 's/[^a-z0-9 -]//g; s/ +/-/g; s/-+/-/g; s/^-+//; s/-+$//')"

ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"
DEST_DIR="$ROOT/$(printf '%04d' "$NUM")-$SLUG"

NAME="$(basename "$SRC")"
STEM="${NAME%.*}"
EXT="${NAME##*.}"

# 같은 내용의 파일이 이미 있으면 중복 커밋 방지
if [ -d "$DEST_DIR" ]; then
    for f in "$DEST_DIR/$STEM"*".$EXT"; do
        if [ -f "$f" ] && cmp -s "$SRC" "$f"; then
            echo "동일한 내용의 파일이 이미 존재함: $f" >&2
            exit 1
        fi
    done
    echo "기존 디렉토리 사용: $DEST_DIR"
else
    mkdir "$DEST_DIR"
    echo "디렉토리 생성: $DEST_DIR"
fi

# 파일명 중복 시 fullcode1.cpp, fullcode2.cpp ... 순으로 변경
DEST="$DEST_DIR/$STEM.$EXT"
i=1
while [ -e "$DEST" ]; do
    DEST="$DEST_DIR/$STEM$i.$EXT"
    i=$((i + 1))
done

cp "$SRC" "$DEST"
echo "파일 복사: $SRC -> $DEST"

REL="${DEST#"$ROOT"/}"
git -C "$ROOT" add -- "$REL"
# pathspec 지정으로 해당 파일만 커밋 (다른 staged 변경 제외)
git -C "$ROOT" commit -m "leetcode $NUM - fullcode" -- "$REL"
