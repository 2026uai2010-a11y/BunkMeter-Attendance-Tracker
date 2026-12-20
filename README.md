# BunkMeter – Attendance Tracker and Next Lecture Predictor

BunkMeter is a menu-driven student attendance management program written in C. It was developed as a first-semester Data Structures using C team project at Malaviya National Institute of Technology (MNIT), Jaipur.

It reads attendance records from a CSV file, calculates attendance percentages, identifies students below the 75% threshold, displays rankings and date-wise attendance, and provides a basic rule-based estimate for the next lecture.

## Features

- Display attendance information for all students.
- Search for a student using their roll number.
- Display an individual student's attendance percentage and the most recent five lecture records.
- Calculate how many consecutive lectures a student needs to attend to reach 75%, or how many they can miss while remaining at or above the threshold.
- List students below 75% attendance.
- Display the top five and lowest five students by attendance percentage.
- Show class attendance for each lecture date.
- Estimate whether an individual student, and how many students in the class, may attend the next lecture.
- Test the prediction rule against the last five lecture records in the input file.

## Data Structures and C Concepts

- `struct Student` to group each student's information.
- Singly linked list to store student records.
- Array to store lecture attendance values and dates.
- Stack (array-based) to display the latest five lectures in reverse order.
- Queue (array-based) to process students below the attendance threshold.
- Pointers and dynamic memory allocation (`malloc`).
- Linear search by roll number.
- Bubble sort over an array of student pointers.
- CSV file input using standard C file-handling functions.

## Files

- `bunkmeter.c` – program source code.
- `sample_attendance.csv` – fictional sample data for testing. It does not contain real student records.

## CSV Format

The first row must contain two column headings followed by lecture dates:

```csv
Roll,Name,01-12,03-12,05-12,08-12,10-12,12-12,15-12,17-12
```

Each following row contains a roll identifier, a name, and one attendance value for each lecture:
- `1` means Present.
- `0` means Absent.

Keep the CSV simple: do not use commas inside names. The program expects at least five students and at least five lecture columns. The current implementation also has fixed-size arrays, so do not exceed 40 lecture columns or 100 students.

## Requirements

- A C compiler such as GCC.
- A terminal or command prompt.

## Compile and Run

### Linux / macOS

```bash
gcc bunkmeter.c -o bunkmeter
./bunkmeter sample_attendance.csv
```

### Windows (MinGW GCC)

```bash
gcc bunkmeter.c -o bunkmeter.exe
bunkmeter.exe sample_attendance.csv
```

The CSV file should be in the same folder as the executable, or provide its correct file path as the command-line argument.

## Prediction Method and Evaluation

The program uses a simple weighted score based on:
- Attendance in the last three lectures.
- Overall attendance up to the prediction point.
- Attendance in the immediately previous lecture.

The score is compared with a threshold of 0.5 to classify the next lecture as Present or Absent. This is a basic rule-based classroom project, not an AI system or a reliable attendance guarantee.

In the project's presentation, the tested formula achieved 80.8% accuracy across 260 test cases, while the simple “everyone comes” baseline achieved 85.0%. The presentation also reports that the formula caught 7 of 39 absences. These are results from the particular dataset and test setup used in the project; they should not be treated as a guarantee of future performance.

## Known Limitations

- The program uses fixed-size arrays (40 lecture columns and 100 student records) and does not validate all input sizes.
- It assumes the CSV has a valid header, non-empty fields, and numeric attendance values.
- The individual attendance display and prediction test rely on having at least five lectures.
- The ranking display expects at least five students.
- The current source does not free the dynamically allocated student nodes before exiting.
- The prediction rule uses limited historical information and is not suitable for making important real-world attendance decisions.

## Project Team

- Mohammed Shariff
- Modit Pachori
- Kenz Mohammed Shayaan
- Prem Aryan

Please verify team-member name spellings before publishing.

## Future Improvements

- Add input validation and safer memory management.
- Support larger datasets without fixed-size limits.
- Use more historical data and additional attendance patterns.
- Improve prediction evaluation, including false alarms and missed absences.
- Add automatic CSV updates and exportable reports.
- Develop a graphical or web-based interface.

## Academic Context

Developed as a collaborative first-semester Data Structures using C project at MNIT Jaipur.
