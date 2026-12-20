MS4 - First Semester Study Planner
=================================

Contents
  ms4.c                C99 source
  Ms4_v3.cbp            Code::Blocks project
  *_syllabus.txt        Subject syllabuses
  Subject level files  Study topics grouped by CA
  first_year_guide.txt  First-year reference
  class_timetable.txt   Class timetable

Run in Code::Blocks
  1. Extract the entire ZIP to a folder.
  2. Open Ms4_v3.cbp from that folder.
  3. Build and run with F9 (GCC / MinGW).

Command line with GCC
  gcc -std=c99 -Wall -Wextra ms4.c -o ms4
  Windows: .\ms4.exe
  Linux/macOS: ./ms4

Run the program from the folder containing the text files.
Study plans and checklists are saved in the current folder.
The weekly timetable is stored in study_log.txt.
Command-line options: --help, --guide, --timetable

The supplied dates, syllabus details and study recommendations
should be checked against your current course materials.
