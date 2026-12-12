# Student Grade Predictor (C)

A console-based Student Grade Predictor written in C that estimates final exam scores and assigns grades based on attendance percentage, daily study hours, and internal marks.

## Features
- Weighted linear prediction model for final exam scores (out of 100)
- Automatic letter grade assignment (`O`, `A`, `B`, `C`, `D`, `F`)
- Saves prediction history to `grades.txt` using C file handling

## How to Compile and Run
```bash
gcc main.c -o predictor
./predictor
