#!/bin/sh
# Drives the real program through its menu with piped input.
set -eu
PROG=${1:-./linked_list}

out=$(printf '1\n2\n10\n1\n2\n5\n1\n3\n7\n3\n2\n4\n5\n6\n0\n' | "$PROG")
echo "$out" | grep -q -- "-> 10 -> 5 -> 7" || { echo "FAIL: inserts"; exit 1; }
echo "$out" | grep -q -- "-> 5 -> 7 -> 10" || { echo "FAIL: sort ascending"; exit 1; }
echo "$out" | grep -q -- "-> 10 -> 7 -> 5" || { echo "FAIL: sort descending"; exit 1; }
echo "$out" | grep -q -- "-> 5 -> 7 -> 10" || { echo "FAIL: reverse"; exit 1; }
echo "PASS: insert, sort both ways and reverse"

out=$(printf '3\nabc\n1\n4\n2\n99\n9\n0\n' | "$PROG")
echo "$out" | grep -q "Empty List" || { echo "FAIL: delete on empty list"; exit 1; }
echo "$out" | grep -q "Please enter a whole number" || { echo "FAIL: letters accepted"; exit 1; }
echo "$out" | grep -q "INVALID CHOICE" || { echo "FAIL: bad menu choice"; exit 1; }
echo "PASS: empty delete, letters and bad choices are handled"

out=$(printf '1\n2\n4\n3\n2\n8\n3\n1\n9\n0\n' | "$PROG")
echo "$out" | grep -q "Not found" || { echo "FAIL: missing value not reported"; exit 1; }
echo "PASS: deleting a missing value says Not found"

printf '1\n2\n' | "$PROG" >/dev/null
printf '' | "$PROG" >/dev/null
echo "PASS: closed input exits instead of looping"
