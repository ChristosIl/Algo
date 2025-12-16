#!/bin/bash

set -u  # προειδοποιεί αν χρησιμοποιήσεις μη ορισμένη μεταβλητή

EXE="./linemarket"

# Έλεγχος ότι υπάρχει το εκτελέσιμο
if [[ ! -x "$EXE" ]]; then
  echo "Το εκτελέσιμο '$EXE' δεν βρέθηκε ή δεν είναι εκτελέσιμο."
  echo "Κάνε compile με κάτι σαν:"
  echo "  g++ -O2 -std=c++17 linemarket.cpp -o linemarket"
  exit 1
fi

echo "=== Running tests ==="

# Loop σε όλα τα inputs
for infile in inputs/input*.txt; do
  # π.χ. infile="inputs/input5.txt"
  base=$(basename "$infile")    # "input5.txt"
  id=${base#input}              # "5.txt"
  id=${id%.txt}                 # "5"

  expected="outputs/output${id}.txt"
  tmp="tmp_output${id}.txt"

  if [[ ! -f "$expected" ]]; then
    echo "[SKIP] Test $id: λείπει το $expected"
    continue
  fi

  # Χρονόμετρο (σε νανοδευτερόλεπτα)
  start=$(date +%s%N)
  "$EXE" < "$infile" > "$tmp"
  end=$(date +%s%N)

  elapsed_ns=$((end - start))
  elapsed_ms=$((elapsed_ns / 1000000))  # σε milliseconds

  if diff -q "$tmp" "$expected" > /dev/null; then
    echo "[OK]   Test $id  (${elapsed_ms} ms)"
    rm -f "$tmp"   # αν θες να ΜΗΝ σβήνονται, σχολίασε αυτή τη γραμμή
  else
    echo "[FAIL] Test $id  (${elapsed_ms} ms)"
    echo "       Διαφορές:"
    diff "$tmp" "$expected"
    # άσε το tmp_outputX.txt για να το δεις μετά
  fi
done

echo "=== Done ==="
