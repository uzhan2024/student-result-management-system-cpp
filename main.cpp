#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <fstream>
using namespace std;

// ==========================
// Student structure
// ==========================
struct Student {
    int id;
    string name;
    string course;
    float assignmentMark;
    float midtermMark;
    float finalExamMark;
    float totalMark;
    char grade;
};

const string FILE_NAME = "students.txt";

// ==========================
// Check whether a string is empty or only spaces
// ==========================
bool isBlank(const string& text) {
    for (char c : text) {
        if (!isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

// ==========================
// Convert string to int safely
// ==========================
bool stringToInt(const string& input, int& value) {
    stringstream ss(input);
    char extra;

    if (ss >> value && !(ss >> extra)) {
        return true;
    }

    return false;
}

// ==========================
// Convert string to float safely
// ==========================
bool stringToFloat(const string& input, float& value) {
    stringstream ss(input);
    char extra;

    if (ss >> value && !(ss >> extra)) {
        return true;
    }

    return false;
}

// ==========================
// Check duplicate student ID
// ==========================
bool isDuplicateID(const vector<Student>& students, int id) {
    for (const Student& s : students) {
        if (s.id == id) {
            return true;
        }
    }
    return false;
}

// ==========================
// Get valid menu choice
// ==========================
int getValidMenuChoice() {
    string input;
    int choice;

    while (true) {
        cout << "Enter your choice: ";
        getline(cin, input);

        if (!stringToInt(input, choice)) {
            cout << "Invalid input. Please enter a number between 1 and 6.\n";
            continue;
        }

        if (choice < 1 || choice > 6) {
            cout << "Invalid choice. Please enter 1 to 6.\n";
            continue;
        }

        return choice;
    }
}

// ==========================
// Get valid positive integer
// ==========================
int getValidPositiveInt(const string& prompt) {
    string input;
    int value;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (!stringToInt(input, value)) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (value <= 0) {
            cout << "Invalid value. Please enter a positive number.\n";
            continue;
        }

        return value;
    }
}

// ==========================
// Get valid student ID for adding
// ==========================
int getValidStudentID(const vector<Student>& students) {
    int id;

    while (true) {
        id = getValidPositiveInt("Enter Student ID: ");

        if (isDuplicateID(students, id)) {
            cout << "Student ID already exists. Please enter a unique ID.\n";
            continue;
        }

        return id;
    }
}

// ==========================
// Get non-empty string
// ==========================
string getNonEmptyString(const string& prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (isBlank(input)) {
            cout << "Input cannot be empty. Please try again.\n";
            continue;
        }

        return input;
    }
}

// ==========================
// Get valid mark between 0 and 100
// ==========================
float getValidMark(const string& prompt) {
    string input;
    float mark;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (!stringToFloat(input, mark)) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (mark < 0 || mark > 100) {
            cout << "Invalid mark. Please enter a value between 0 and 100.\n";
            continue;
        }

        return mark;
    }
}

// ==========================
// Get confirmation Y/N
// ==========================
char getConfirmation(const string& prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (input == "Y" || input == "y") {
            return 'Y';
        }
        else if (input == "N" || input == "n") {
            return 'N';
        }
        else {
            cout << "Invalid input. Please enter Y or N.\n";
        }
    }
}

// ==========================
// Calculate total mark
// Assignment: 30%
// Midterm: 20%
// Final Exam: 50%
// ==========================
float calculateTotal(float assignment, float midterm, float finalExam) {
    return (assignment * 0.30f) + (midterm * 0.20f) + (finalExam * 0.50f);
}

// ==========================
// Calculate grade
// ==========================
char calculateGrade(float totalMark) {
    if (totalMark >= 80) {
        return 'A';
    }
    else if (totalMark >= 70) {
        return 'B';
    }
    else if (totalMark >= 60) {
        return 'C';
    }
    else if (totalMark >= 50) {
        return 'D';
    }
    else {
        return 'F';
    }
}

// ==========================
// Save data to file automatically
// ==========================
void saveDataToFile(const vector<Student>& students) {
    ofstream file(FILE_NAME);

    if (!file) {
        cout << "Error: Unable to save data to file.\n";
        return;
    }

    for (const Student& s : students) {
        file << s.id << "|"
             << s.name << "|"
             << s.course << "|"
             << s.assignmentMark << "|"
             << s.midtermMark << "|"
             << s.finalExamMark << "|"
             << s.totalMark << "|"
             << s.grade << endl;
    }

    file.close();
}

// ==========================
// Load data from file automatically
// ==========================
void loadDataFromFile(vector<Student>& students) {
    ifstream file(FILE_NAME);

    if (!file) {
        cout << "No existing data file found. Starting with empty records.\n";
        return;
    }

    students.clear();

    string line;

    while (getline(file, line)) {
        if (isBlank(line)) {
            continue;
        }

        stringstream ss(line);
        string idStr, assignmentStr, midtermStr, finalStr, totalStr, gradeStr;
        Student s;

        getline(ss, idStr, '|');
        getline(ss, s.name, '|');
        getline(ss, s.course, '|');
        getline(ss, assignmentStr, '|');
        getline(ss, midtermStr, '|');
        getline(ss, finalStr, '|');
        getline(ss, totalStr, '|');
        getline(ss, gradeStr, '|');

        try {
            s.id = stoi(idStr);
            s.assignmentMark = stof(assignmentStr);
            s.midtermMark = stof(midtermStr);
            s.finalExamMark = stof(finalStr);
            s.totalMark = stof(totalStr);
            s.grade = gradeStr.empty() ? 'F' : gradeStr[0];

            students.push_back(s);
        }
        catch (...) {
            cout << "Warning: Skipped an invalid record in file.\n";
        }
    }

    file.close();
    cout << "Data loaded successfully from " << FILE_NAME << ".\n";
}

// ==========================
// Display one student details
// ==========================
void displayStudentDetails(const Student& s) {
    cout << "\nStudent Details:\n";
    cout << "ID: " << s.id << endl;
    cout << "Name: " << s.name << endl;
    cout << "Course: " << s.course << endl;
    cout << "Assignment Mark: " << fixed << setprecision(2) << s.assignmentMark << endl;
    cout << "Midterm Mark: " << fixed << setprecision(2) << s.midtermMark << endl;
    cout << "Final Exam Mark: " << fixed << setprecision(2) << s.finalExamMark << endl;
    cout << "Total Mark: " << fixed << setprecision(2) << s.totalMark << endl;
    cout << "Grade: " << s.grade << endl;
}

// ==========================
// Add student
// ==========================
void addStudent(vector<Student>& students) {
    Student s;

    cout << "\n========== ADD STUDENT ==========\n";

    s.id = getValidStudentID(students);
    s.name = getNonEmptyString("Enter Student Name: ");
    s.course = getNonEmptyString("Enter Course: ");

    s.assignmentMark = getValidMark("Enter Assignment Mark: ");
    s.midtermMark = getValidMark("Enter Midterm Mark: ");
    s.finalExamMark = getValidMark("Enter Final Exam Mark: ");

    s.totalMark = calculateTotal(s.assignmentMark, s.midtermMark, s.finalExamMark);
    s.grade = calculateGrade(s.totalMark);

    students.push_back(s);
    saveDataToFile(students);

    cout << "\nStudent added successfully! Data saved automatically.\n";
}

// ==========================
// View all students
// ==========================
void viewStudents(const vector<Student>& students) {
    cout << "\n========== STUDENT LIST ==========\n";

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    cout << left
         << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(20) << "Course"
         << setw(10) << "Total"
         << setw(10) << "Grade"
         << endl;

    cout << "--------------------------------------------------------------------\n";

    for (const Student& s : students) {
        cout << left
             << setw(10) << s.id
             << setw(20) << s.name
             << setw(20) << s.course
             << setw(10) << fixed << setprecision(2) << s.totalMark
             << setw(10) << s.grade
             << endl;
    }
}

// ==========================
// Search student
// ==========================
void searchStudent(const vector<Student>& students) {
    cout << "\n========== SEARCH STUDENT ==========\n";

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    int searchId = getValidPositiveInt("Enter Student ID to search: ");
    bool found = false;

    for (const Student& s : students) {
        if (s.id == searchId) {
            displayStudentDetails(s);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found.\n";
    }
}

// ==========================
// Update student result
// ==========================
void updateStudentResult(vector<Student>& students) {
    cout << "\n========== UPDATE STUDENT RESULT ==========\n";

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    int updateId = getValidPositiveInt("Enter Student ID to update: ");
    bool found = false;

    for (Student& s : students) {
        if (s.id == updateId) {
            cout << "\nStudent found.\n";
            displayStudentDetails(s);

            cout << "\nEnter new marks:\n";
            s.assignmentMark = getValidMark("Enter New Assignment Mark: ");
            s.midtermMark = getValidMark("Enter New Midterm Mark: ");
            s.finalExamMark = getValidMark("Enter New Final Exam Mark: ");

            s.totalMark = calculateTotal(s.assignmentMark, s.midtermMark, s.finalExamMark);
            s.grade = calculateGrade(s.totalMark);

            saveDataToFile(students);

            cout << "\nStudent result updated successfully! Data saved automatically.\n";
            displayStudentDetails(s);

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found.\n";
    }
}

// ==========================
// Delete student
// ==========================
void deleteStudent(vector<Student>& students) {
    cout << "\n========== DELETE STUDENT ==========\n";

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    int deleteId = getValidPositiveInt("Enter Student ID to delete: ");
    bool found = false;

    for (int i = 0; i < static_cast<int>(students.size()); i++) {
        if (students[i].id == deleteId) {
            cout << "\nStudent found.\n";
            displayStudentDetails(students[i]);

            char confirm = getConfirmation("\nAre you sure you want to delete this student? (Y/N): ");

            if (confirm == 'Y') {
                students.erase(students.begin() + i);
                saveDataToFile(students);
                cout << "\nStudent deleted successfully! Data saved automatically.\n";
            }
            else {
                cout << "\nDelete cancelled.\n";
            }

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found.\n";
    }
}

// ==========================
// Show main menu
// ==========================
void showMenu() {
    cout << "\n========================================\n";
    cout << "   STUDENT RESULT MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1. Add Student\n";
    cout << "2. View All Students\n";
    cout << "3. Search Student\n";
    cout << "4. Update Student Result\n";
    cout << "5. Delete Student\n";
    cout << "6. Exit\n";
}

// ==========================
// Main function
// ==========================
int main() {
    vector<Student> students;
    int choice;
    bool running = true;

    loadDataFromFile(students);

    while (running) {
        showMenu();
        choice = getValidMenuChoice();

        switch (choice) {
            case 1:
                addStudent(students);
                break;

            case 2:
                viewStudents(students);
                break;

            case 3:
                searchStudent(students);
                break;

            case 4:
                updateStudentResult(students);
                break;

            case 5:
                deleteStudent(students);
                break;

            case 6:
                saveDataToFile(students);
                cout << "\nData saved. Exiting program. Goodbye!\n";
                running = false;
                break;
        }
    }

    return 0;
}