# Event Registration & Check-In List (C)

Name: Rishitha
Roll No: 26011CSEDS0011

## What the project does
A menu-driven C program that registers participants (name and
college/department), checks them in by name or registration number,
and shows a summary of total registered, checked in, remaining
seats and who has not checked in yet. It uses parallel arrays and
strings, with a maximum capacity of 60.

## How to compile and run
gcc main.c -o main
./main

## Sample input and output
Enter maximum capacity (1-60): 2
Choice: 1
Name: Asha
College/Department: CSE
Registered. Registration number: 1
Choice: 1
Name: Ravi
College/Department: ECE
Registered. Registration number: 2
Choice: 1
Event is full. Cannot register.
Choice: 2
Enter name: Asha
Asha checked in.
Choice: 4
Total registered : 2
Total checked in : 1
Remaining seats  : 0
Not checked in yet:
  2. Ravi (ECE)
