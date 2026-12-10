#!/bin/bash
# Compile MODEL with RUNS concurrent mmoc processes and check that every
# generated file matches the ground truth.

MODEL=$1
RUNS=${2:-8}

TEST_DIR="../.."
SRC_DIR="../../../.."
MMOC=$SRC_DIR"/mmoc/build/mmoc"
GT_MODEL=$TEST_DIR"/system/gt_data/"${MODEL}/${MODEL}
TEST_MODEL_DIR=$TEST_DIR"/system/test_data/concurrent_"${MODEL}
RESULT_FILE=$TEST_DIR"/system/test_data/concurrent_"${MODEL}.passed

rm -rf "$TEST_MODEL_DIR" "$RESULT_FILE"
for i in $(seq 1 "$RUNS"); do
    mkdir -p "$TEST_MODEL_DIR/$i"
    $MMOC -o "$TEST_MODEL_DIR/$i/$MODEL" -t -i $TEST_DIR/system/gt_data/packages "$GT_MODEL.mo" > "$TEST_MODEL_DIR/$i/$MODEL.log" 2>&1 &
done
wait

FAILED=0
for i in $(seq 1 "$RUNS"); do
    for ext in .c .h .ini; do
        if ! diff -q "$GT_MODEL$ext" "$TEST_MODEL_DIR/$i/$MODEL$ext" > /dev/null 2>&1; then
            echo "Concurrent compilation " $i " of model " $MODEL " failed for " $MODEL$ext
            FAILED=1
        fi
    done
done

[ "$FAILED" = "0" ] && echo "Test passed" > "$RESULT_FILE"
