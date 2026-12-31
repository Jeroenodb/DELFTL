#!/usr/bin/env bash
# Checks that every header compiles when pasted below the contest template.
# Skips skip_headers: snippets, and headers that need another PT, G or mod.
# Usage: compile-all.sh [filter]
cd "$(dirname "$0")/../.." || exit 1
check() {
	printf '#include "content/contest/template.h"\n#include "%s"\n' "$1" |
		g++ -std=c++20 -I. -fsyntax-only -Wfatal-errors -x c++ - 2>&1 |
		grep -m1 'error' && { echo "FAILED $1"; exit 1; }
	exit 0
}
export -f check
find content -name '*.h' -path "*$1*" | grep -vFf doc/scripts/skip_headers | sort |
	xargs -P "${JOBS:-$((($(nproc) + 1) / 2))}" -I{} bash -c 'check "$1"' _ {} && echo "All headers compile"
