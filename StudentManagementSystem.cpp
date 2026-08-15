/*
    Student Management System
    --------------------------
    A console-based Student Management System in C++ that uses
    file handling to persist student records and a menu-driven
    interface for Add / Update / Delete / Display operations.
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

const string FILE_NAME = "students.txt";

// Student Structure 
struct Student {
    int roll;
    string name;
    int age;
    string course;
    float marks;
};

//  Utility Functions 
// Clears invalid input from cin
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads all students from the file into a vector
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream inFile(FILE_NAME);

    if (!inFile) {
        // File doesn't exist yet -- that's fine, just return empty list
        return students;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        Student s;

        getline(ss, token, '|'); s.roll = stoi(token);
        getline(ss, token, '|'); s.name = token;
        getline(ss, token, '|'); s.age = stoi(token);
        getline(ss, token, '|'); s.course = token;
        getline(ss, token, '|'); s.marks = stof(token);

        students.push_back(s);
    }

    inFile.close();
    return students;
}

// Writes the entire vector of students back to the file (overwrite mode)
void saveStudents(const vector<Student>& students) {
    ofstream outFile(FILE_NAME, ios::trunc);
    for (const auto& s : students) {
        outFile << s.roll << "|" << s.name << "|" << s.age << "|"
                << s.course << "|" << s.marks << "\n";
    }
    outFile.close();
}

// Checks whether a roll number already exists
bool rollExists(const vector<Student>& students, int roll) {
    for (const auto& s : students)
        if (s.roll == roll) return true;
    return false;
}

//  Core Operations 

void addStudent() {
    vector<Student> students = loadStudents();
    Student s;

    cout << "\n--- Add New Student ---\n";

    cout << "Enter Roll Number: ";
    while (!(cin >> s.roll)) {
        cout << "Invalid input. Enter a numeric Roll Number: ";
        clearInputBuffer();
    }

    if (rollExists(students, s.roll)) {
        cout << "A student with Roll Number " << s.roll << " already exists!\n";
        return;
    }

    clearInputBuffer();
    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    while (!(cin >> s.age)) {
        cout << "Invalid input. Enter a numeric Age: ";
        clearInputBuffer();
    }

    clearInputBuffer();
    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    while (!(cin >> s.marks)) {
        cout << "Invalid input. Enter numeric Marks: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    students.push_back(s);
    saveStudents(students);

    cout << "Student record added successfully!\n";
}

void displayAllStudents() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n--- All Student Records ---\n";
    cout << left
         << setw(8)  << "Roll"
         << setw(20) << "Name"
         << setw(6)  << "Age"
         << setw(20) << "Course"
         << setw(8)  << "Marks" << "\n";
    cout << string(62, '-') << "\n";

    for (const auto& s : students) {
        cout << left
             << setw(8)  << s.roll
             << setw(20) << s.name
             << setw(6)  << s.age
             << setw(20) << s.course
             << setw(8)  << s.marks << "\n";
    }
}

void updateStudent() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    int roll;
    cout << "\nEnter Roll Number of student to update: ";
    while (!(cin >> roll)) {
        cout << "Invalid input. Enter a numeric Roll Number: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    bool found = false;
    for (auto& s : students) {
        if (s.roll == roll) {
            found = true;

            cout << "Enter new Name (current: " << s.name << "): ";
            getline(cin, s.name);

            cout << "Enter new Age (current: " << s.age << "): ";
            while (!(cin >> s.age)) {
                cout << "Invalid input. Enter numeric Age: ";
                clearInputBuffer();
            }
            clearInputBuffer();

            cout << "Enter new Course (current: " << s.course << "): ";
            getline(cin, s.course);

            cout << "Enter new Marks (current: " << s.marks << "): ";
            while (!(cin >> s.marks)) {
                cout << "Invalid input. Enter numeric Marks: ";
                clearInputBuffer();
            }
            clearInputBuffer();

            break;
        }
    }

    if (found) {
        saveStudents(students);
        cout << "Student record updated successfully!\n";
    } else {
        cout << "No student found with Roll Number " << roll << ".\n";
    }
}

void deleteStudent() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    int roll;
    cout << "\nEnter Roll Number of student to delete: ";
    while (!(cin >> roll)) {
        cout << "Invalid input. Enter a numeric Roll Number: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    bool found = false;
    vector<Student> updated;
    for (const auto& s : students) {
        if (s.roll == roll) {
            found = true;
            continue; // skip -- effectively deletes this record
        }
        updated.push_back(s);
    }

    if (found) {
        saveStudents(updated);
        cout << "Student record deleted successfully!\n";
    } else {
        cout << "No student found with Roll Number " << roll << ".\n";
    }
}

void searchStudent() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    int roll;
    cout << "\nEnter Roll Number to search: ";
    while (!(cin >> roll)) {
        cout << "Invalid input. Enter a numeric Roll Number: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    for (const auto& s : students) {
        if (s.roll == roll) {
            cout << "\n--- Student Found ---\n";
            cout << "Roll Number : " << s.roll << "\n";
            cout << "Name        : " << s.name << "\n";
            cout << "Age         : " << s.age << "\n";
            cout << "Course      : " << s.course << "\n";
            cout << "Marks       : " << s.marks << "\n";
            return;
        }
    }

    cout << "No student found with Roll Number " << roll << ".\n";
}

//  Menu 

void showMenu() {
    cout << "\n======\n";
    cout << "      STUDENT MANAGEMENT SYSTEM\n";
    cout << "======\n";
    cout << "1. Add Student\n";
    cout << "2. Display All Students\n";
    cout << "3. Update Student\n";
    cout << "4. Delete Student\n";
    cout << "5. Search Student by Roll Number\n";
    cout << "6. Exit\n";
    cout << "======\n";
    cout << "Enter your choice (1-6): ";
}

int main() {
    int choice;

    do {
        showMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number (1-6): ";
            clearInputBuffer();
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: searchStudent(); break;
            case 6: cout << "\nExiting... Thank you!\n"; break;
            default: cout << "\nInvalid choice! Please select 1-6.\n";
        }

    } while (choice != 6);

    return 0;
}
