#!/bin/bash

set -e   # stop on error

FILE="controller.c"
UNWIND=8
K_MIN=0
K_MAX=50

OUTPUT_DIR="cbmc_outputs"
RESULT_FILE="results.csv"

echo "Creating output directory..."
mkdir -p "$OUTPUT_DIR"

echo "K,Result" > "$RESULT_FILE"

for ((k=$K_MIN; k<=$K_MAX; k++))
do
    echo "Running K=$k"

    OUT_FILE="$OUTPUT_DIR/out_$k.txt"

    cbmc "$FILE" -DK=$k \
        --unwind $UNWIND \
        --unwinding-assertions \
        --bounds-check \
        --pointer-check \
        --signed-overflow-check \
        > "$OUT_FILE" 2>&1 || true

    if grep -q "VERIFICATION FAILED" "$OUT_FILE"; then
        echo "$k,CRV" >> "$RESULT_FILE"
    else
        echo "$k,NOT_CRV" >> "$RESULT_FILE"
    fi
done

echo "Done. Check $RESULT_FILE"