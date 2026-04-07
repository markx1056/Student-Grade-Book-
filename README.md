This is a console-based Student Record Management System written in C++. It allows users to manage student academic data through a simple menu-driven interface.
The program is built around three classes: Node stores a single subject-grade pair, Student holds a student's ID, name, and a list of their grades, and StudentManager handles all core operations.
Key features include:

Adding new students with a unique ID and name
Recording subject grades (A/B/C/D/F) for any registered student
Displaying all student records along with a calculated GPA and corresponding letter grade
Saving and loading data to/from a text file (Data.txt), so records persist between sessions

The GPA is computed on a standard 4.0 scale and summarized into a final letter grade. Data is automatically loaded on startup and saved on exit, making the system straightforward to use across multiple sessions.
