#!/usr/bin/env python

import subprocess
import sys

# Simple test script to run logisim with timeout
proc = subprocess.Popen(
    [
        "java",
        "-jar",
        "../tools/logisim-evolution.jar",
        "-tty",
        "table,binary,tabs",
        "tests/ex4-test.circ",
    ],
    stdout=subprocess.PIPE,
    stderr=subprocess.PIPE,
)

try:
    # Wait for up to 5 seconds
    stdout, stderr = proc.communicate(timeout=5)
    print("STDOUT:")
    print(stdout.decode('ascii', errors='ignore'))
    print("\nSTDERR:")
    print(stderr.decode('ascii', errors='ignore'))
except subprocess.TimeoutExpired:
    proc.kill()
    print("Process timed out after 5 seconds")
    stdout, stderr = proc.communicate()
    print("Partial STDOUT:")
    print(stdout.decode('ascii', errors='ignore'))
    print("\nPartial STDERR:")
    print(stderr.decode('ascii', errors='ignore'))