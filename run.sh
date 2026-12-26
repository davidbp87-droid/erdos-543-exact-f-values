#!/bin/sh
# Clean-copy reproduction for Erdős #543 exact f(N), N=2..50.
set -eu
cd "$(dirname "$0")"
mkdir -p logs
CC="${CC:-cc}"
"$CC" -O2 -std=c11 -Wall -Wextra -o /tmp/census543 src/census543.c
nice -n 10 /tmp/census543 /tmp/counts_threshold.csv \
    > /tmp/f_values.csv 2>/tmp/census543.stderr.log
diff -u data/f_values.csv /tmp/f_values.csv
diff -u data/counts_threshold.csv /tmp/counts_threshold.csv
echo "primary census reproduces data/ OK"
nice -n 10 python3 src/verify543.py
nice -n 10 python3 src/negative_controls.py
echo "RUN543 PASS"
