#!/bin/bash
set -e

FILESYSTEMS=("ext4" "xfs" "btrfs")
TESTS=("small_file_creation" "large_file_write" "metadata_ops")

RESULT_DIR="./results"
mkdir -p $RESULT_DIR

for fs in "${FILESYSTEMS[@]}"; do
    echo "Running tests for $fs..."
    mkdir -p /mnt/$fs/test
    for test in "${TESTS[@]}"; do
        echo "Running $test on $fs..."
        fio --output=$RESULT_DIR/${fs}_${test}.txt ${test}.fio --directory=/mnt/$fs/test
    done
done

echo "All tests completed. Results are in $RESULT_DIR."
