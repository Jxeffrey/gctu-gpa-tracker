# GCTU GPA & Transcript Tracker (C++)

A lightweight C++ console application built to compute weighted semester GPAs, validate course scores, and export formatted academic transcripts and CSV logs based on the Ghana Communication Technology University (GCTU) grading system.

## Features
-**Weighted GPA Calculation:** Computes accurate semester GPA using course credit hours and grade points.
-**Input Validation:** Prevents invalid score entries outside the 0–100 range.
-**Formatted Transcript Export (transcript.txt):** Generates a clean, printable semester summary after each session.
-**Cumulative CSV Logging (grades_history.csv):** Appends course records into a structured CSV file compatible with Excel and Google Sheets.

## GCTU Grading Scale Used

|Score Range| Letter Grade |Grade Point|
|  :---     |  :---:       |   :---:   |
| 80 – 100  |       A      |   4.00    |
| 75 – 79   |       B+     |   3.50    |
| 70 – 74   |       B      |   3.00    |
| 65 – 69   |       C+     |   2.50    |
| 60 – 64   |       C      |   2.00    |
| 55 – 59   |       D+     |   1.50    |
| 50 – 54   |       D      |   1.00    |
| Below 50  |       F      |   0.00    |

## How to Compile & Run

Using `g++` (MinGW / GCC):
 ```bash 
 g++ main.cpp -o gpa_tracker
  ./gpa_tracker
```
## What I Learned

-Structuring real-world data with C++ struct and std::vector
-Formatting tabular console and file output using <iomanip>
-Persisting data across sessions with <fstream> (ofstream and ifstream)
-Version control workflows using Git and GitHub Desktop

## Future Roadmap

- [] Add multi-semester Cumulative GPA (CGPA) tracking from `grades_history.csv`
- [] Build an interactive web version using HTML, CSS, and JavaScript


