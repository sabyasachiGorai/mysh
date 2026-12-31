#!/bin/bash
# Task 3.9: runs the same commands in mysh and in Bash, and compares the output
# Usage: ./tests/run_tests.sh

# go to the project folder, so the script works from any folder
# $0 is the path of this script, and dirname gives the folder it is in
cd "$(dirname "$0")/.." || exit 1

# build first, so we never test an old version
make || exit 1

failed=0

for file in tests/stage*.txt; do
    # Delete the test folder before each run, so both shells start the same.
    # 2> /dev/null hides the errors, because Bash words them differently.
    # timeout stops a shell that is stuck, for example on a pipe left open.
    rm -rf /tmp/mysh-test
    timeout 20 ./mysh < "$file" > /tmp/mysh-out.txt 2> /dev/null

    rm -rf /tmp/mysh-test
    timeout 20 bash < "$file" > /tmp/bash-out.txt 2> /dev/null

    # diff prints the lines that are different. It succeeds if there are none.
    if diff /tmp/mysh-out.txt /tmp/bash-out.txt; then
        echo "PASS $file"
    else
        echo "FAIL $file"
        failed=1
    fi
done

# 0 means every test passed, 1 means at least one failed
exit $failed