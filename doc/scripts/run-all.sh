#!/usr/bin/env bash
# Compiles and runs stress tests in parallel, from the repository root.
# Usage: run-all.sh [filter]   e.g. run-all.sh geometry, run-all.sh graph/HLD
# Environment: TIMEOUT (seconds per test, default 20), JOBS (default half the cores),
#              CXXFLAGS (extra flags, e.g. "-fsanitize=address,undefined")
cd "$(dirname "$0")/../.." || exit 1
export LC_ALL=C
export TIMEOUT=${TIMEOUT:-20} CXXFLAGS OUT=build/tests
rm -rf $OUT; mkdir -p $OUT
python3 stress-tests/utilities/variants.py || exit 1 # changed listings for some tests
ulimit -s 524288 2>/dev/null # deep recursion, e.g. the 2sat test

run_one() {
	local name=${1#stress-tests/}; name=${name%.cpp}
	local base=$OUT/${name//\//_} start=$(date +%s.%N) status=ok
	if ! g++ -std=c++20 -O2 -Wfatal-errors $CXXFLAGS "$1" -o "$base" 2>"$base.log"; then
		status=COMPILE-ERROR
	else
		timeout "$TIMEOUT" "$base" >"$base.log" 2>&1 </dev/null
		local code=$?
		if ((code == 124)); then status=TIMEOUT
		elif ((code != 0)); then status="FAILED($code)"; fi
	fi
	printf '%-16s %5.1fs  %s\n' "$status" "$(echo "$(date +%s.%N) - $start" | bc)" "$name"
	[[ $status == ok ]] || { tail -n 8 "$base.log" | cut -c-300 | sed 's/^/    /'; touch "$base.failed"; }
}
export -f run_one

mapfile -t tests < <(find stress-tests -name '*.cpp' -path "*$1*" | sort)
((${#tests[@]})) || { echo "No tests match '$1'"; exit 1; }
printf '%s\0' "${tests[@]}" | xargs -0 -P "${JOBS:-$((($(nproc) + 1) / 2))}" -I{} bash -c 'run_one "$1"' _ {}
failed=$(find $OUT -name '*.failed' | wc -l)
echo "$((${#tests[@]} - failed))/${#tests[@]} tests passed (logs in $OUT/)"
((failed == 0))
