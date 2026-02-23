/*
Unit Project 1 — Mini Student Gradebook Project (STUDENT STARTER with TODOs)
File: gradebook_starter.cpp

You will build a console-based gradebook that supports TWO entry modes:
1) Counter-controlled mode (fixed number of students)
2) Sentinel-controlled mode (enter until name == "STOP")

REQUIREMENTS (what your completed program must do):
- Store student name + grade using a struct Student and vector<Student>
- Validate grades (0–100). Re-prompt until valid.
- Compute and display:
  • Class average
  • Highest grade + student name
  • Lowest grade + student name
- Display Pass/Fail for each student using if/else (default pass threshold: 60)
- Use compound assignment operators: += and ++
- Handle "no data" cases (e.g., user enters STOP immediately in sentinel mode)

RULES:
- Complete ONLY the TODO sections.
- Do NOT remove existing function signatures.
- Keep your code readable and well-commented.

Compile (example):
  g++ gradebook_starter.cpp -o gradebook

Run:
  ./gradebook
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// -----------------------------
// Data Model
// -----------------------------
struct Student {
    string name;
    int grade;
};

// -----------------------------
// Helper Functions
// -----------------------------
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readIntInRange(const string &prompt, int minVal, int maxVal) {
    // TODO:
    // 1) Print prompt
    // 2) Read an int
    // 3) If input fails, clearInput and re-prompt
    // 4) If out of range, re-prompt
    // 5) Return valid int in [minVal, maxVal]
    int value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            clearInput();
            cout << "Invalid input. Please enter a whole number.\n";
            continue;
        }
        clearInput(); // consume leftover newline

        if (value < minVal || value > maxVal) {
            cout << "Out of range. Enter a value between " << minVal << " and " << maxVal << ".\n";
            continue;
        }
        return value;
    }
}

string readNonEmptyLine(const string &prompt) {
    // TODO:
    // Use getline to read a non-empty line (trim not required).
    // Re-prompt if the user enters an empty string.
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "Name cannot be empty. Try again.\n";
    }
}

// -----------------------------
// Core Gradebook Functions
// -----------------------------
void showMenu() {
    cout << "\n=====================================\n";
    cout << " Mini Student Gradebook (Unit Project 1)\n";
    cout << "=====================================\n";
    cout << "1) Counter-controlled entry (fixed # of students)\n";
    cout << "2) Sentinel-controlled entry (type STOP to finish)\n";
    cout << "3) Display results (average, high/low, pass/fail)\n";
    cout << "4) Clear all student data\n";
    cout << "0) Exit\n";
    cout << "-------------------------------------\n";
}

void counterControlledEntry(vector<Student> &students) {
    cout << "\n--- Counter-Controlled Entry ---\n";

    // TODO:
    // 1) Ask for number of students n (1..50 is fine)
    // 2) Loop exactly n times (for loop)
    // 3) Each iteration:
    //    - Read student name (non-empty)
    //    - Read grade (0..100)
    //    - Push into students vector
    int n = readIntInRange("How many students will you enter? (1-50): ", 1, 50);

    for (int i = 1; i <= n; i++) {
        cout << "\nStudent #" << i << "\n";
        string name = readNonEmptyLine("  Name: ");
        int grade = readIntInRange("  Grade (0-100): ", 0, 100);
        students.push_back({name, grade});
    }
}

void sentinelControlledEntry(vector<Student> &students) {
    cout << "\n--- Sentinel-Controlled Entry ---\n";
    cout << "Enter student records. Type STOP as the name to finish.\n";

    // TODO:
    // 1) Use a while(true) loop
    // 2) Prompt for name using getline
    //    - If name == "STOP" (case-sensitive), break
    //    - If name empty, re-prompt
    // 3) Prompt for grade 0..100 (validate)
    // 4) Add Student to vector
    while (true) {
        string name = readNonEmptyLine("  Name (or STOP to finish): ");
        if (name == "STOP") break;

        int grade = readIntInRange("  Grade (0-100): ", 0, 100);
        students.push_back({name, grade});
        cout << "\n";
    }
}

bool computeStats(const vector<Student> &students,
                  double &avg,
                  Student &highest,
                  Student &lowest) {
    // TODO:
    // Return false if students is empty.
    // Otherwise:
    // - Compute total using double total and compound assignment (+=)
    // - Track highest and lowest (initialize to first student)
    // - Compute avg = total / students.size()
    // - Return true
    if (students.empty()) return false;

    double total = 0.0;
    highest = students[0];
    lowest = students[0];

    for (const auto &st : students) {
        total += st.grade; // compound assignment (+=)

        if (st.grade > highest.grade) highest = st;
        if (st.grade < lowest.grade) lowest = st;
    }

    avg = total / students.size();
    return true;
}

void displayResults(const vector<Student> &students) {
    cout << "\n--- Gradebook Results ---\n";

    // TODO:
    // 1) If no students, print a message and return
    // 2) Call computeStats(...)
    // 3) Print:
    //    - count
    //    - average (1 decimal)
    //    - highest name/grade
    //    - lowest name/grade
    // 4) Print a table listing each student and Pass/Fail
    //    - Pass if grade >= 60 else Fail
    // Use iomanip for alignment (setw, left)
    if (students.empty()) {
        cout << "No students entered yet. Use option 1 or 2 first.\n";
        return;
    }

    double avg = 0.0;
    Student highest, lowest;
    if (!computeStats(students, avg, highest, lowest)) {
        cout << "No data to compute.\n";
        return;
    }

    cout << fixed << setprecision(1);
    cout << "Students: " << students.size() << "\n";
    cout << "Average : " << avg << "\n";
    cout << "Highest : " << highest.name << " (" << highest.grade << ")\n";
    cout << "Lowest  : " << lowest.name << " (" << lowest.grade << ")\n";

    cout << "\n";
    cout << left << setw(20) << "Name"
         << right << setw(8) << "Grade"
         << setw(12) << "Status" << "\n";
    cout << string(40, '-') << "\n";

    for (const auto &st : students) {
        string status;
        if (st.grade >= 60) status = "PASS";
        else status = "FAIL";

        cout << left << setw(20) << st.name
             << right << setw(8) << st.grade
             << setw(12) << status << "\n";
    }
}

// -----------------------------
// Main Program
// -----------------------------
int main() {
    vector<Student> students;

    int choice = -1;
    while (choice != 0) {
        showMenu();
        cout << "Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Enter a number 0–4.\n";
            continue;
        }
        clearInput(); // consume newline for getline usage later

        switch (choice) {
            case 1:
                counterControlledEntry(students);
                break;
            case 2:
                sentinelControlledEntry(students);
                break;
            case 3:
                displayResults(students);
                break;
            case 4:
                students.clear();
                cout << "All student data cleared.\n";
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Enter 0–4.\n";
                break;
        }
    }

    return 0;
}
