#!/bin/bash

# Compile the C++11 program
g++ -std=c++11 -Wall -Wextra main.cpp -o genetic_analyzer

# Stop if compilation failed
if [ $? -ne 0 ]; then
    echo "Compilation failed."
    exit 1
fi

# Run with inputs from test_inputs.txt and save output to sample_run.txt
./genetic_analyzer < test_inputs.txt | tee sample_run.txt