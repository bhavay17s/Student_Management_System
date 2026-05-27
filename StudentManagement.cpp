#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class Student {
private:
    int    rollNumber;
    string name;
    float  marks;
    string grade;

    string calculateGrade(float m) {
        if (m >= 90) return "A+";
        if (m >= 80) return "A";
        if (m >= 70) return "B";
        if (m >= 60) return "C";
        if (m >= 50) return "D";
        return "F";
    }

public:
    Student() : rollNumber(0), name(""), marks(0.0f), grade("") {}

    Student(int roll, const string& n, float m) {
        rollNumber = roll;
        name       = n;
        marks      = m;
        grade      = calculateGrade(m);
    }

    int    getRollNumber() const { return rollNumber; }
    string getName()       const { return name; }
    float  getMarks()      const { return marks; }
    string getGrade()      const { return grade; }

    void setName(const string& n) { name  = n; }
    void setMarks(float m)        { marks = m; grade = calculateGrade(m); }

    void display() const {
        cout << left
             << setw(10) << rollNumber
             << setw(25) << name
             << setw(10) << fixed << setprecision(2) << marks
             << setw(8)  << grade
             << "\n";
    }

    void writeToFile(ofstream& ofs) const {
        ofs.write(reinterpret_cast<const char*>(&rollNumber), sizeof(rollNumber));
        size_t len = name.size();
        ofs.write(reinterpret_cast<const char*>(&len), sizeof(len));
        ofs.write(name.c_str(), len);
        ofs.write(reinterpret_cast<const char*>(&marks), sizeof(marks));
    }

    bool readFromFile(ifstream& ifs) {
        if (!ifs.read(reinterpret_cast<char*>(&rollNumber), sizeof(rollNumber)))
            return false;
        size_t len = 0;
        ifs.read(reinterpret_cast<char*>(&len), sizeof(len));
        name.resize(len);
        ifs.read(&name[0], len);
        ifs.read(reinterpret_cast<char*>(&marks), sizeof(marks));
        grade = calculateGrade(marks);
        return true;
    }
};

const string FILE_NAME = "students.dat";

int loadRecords(Student records[], int maxSize) {
    ifstream ifs(FILE_NAME, ios::binary);
    if (!ifs.is_open()) return 0;
    int count = 0;
    while (count < maxSize && records[count].readFromFile(ifs))
        count++;
    ifs.close();
    return count;
}

void saveRecords(Student records[], int count) {
    ofstream ofs(FILE_NAME, ios::binary | ios::trunc);
    for (int i = 0; i < count; i++)
        records[i].writeToFile(ofs);
    ofs.close();
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) {
            clearInput();
            return value;
        }
        cout << "  [!] Invalid input. Please enter a positive integer.\n";
        clearInput();
    }
}

float getMarksInput(const string& prompt) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0.0f && value <= 100.0f) {
            clearInput();
            return value;
        }
        cout << "  [!] Marks must be between 0 and 100.\n";
        clearInput();
    }
}

string getStringInput(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty()) return value;
        cout << "  [!] Input cannot be empty.\n";
    }
}

const int MAX_STUDENTS = 200;
Student   records[MAX_STUDENTS];
int       totalRecords = 0;

void printHeader() {
    cout << "\n" << string(55, '-') << "\n";
    cout << left
         << setw(10) << "Roll No."
         << setw(25) << "Name"
         << setw(10) << "Marks"
         << setw(8)  << "Grade"
         << "\n";
    cout << string(55, '-') << "\n";
}

bool rollExists(int roll) {
    for (int i = 0; i < totalRecords; i++)
        if (records[i].getRollNumber() == roll)
            return true;
    return false;
}

void addStudent() {
    cout << "\n--- Add New Student ---\n";
    int roll = getIntInput("  Enter Roll Number : ");
    if (rollExists(roll)) {
        cout << "  [!] A student with Roll Number " << roll << " already exists.\n";
        return;
    }
    string name  = getStringInput("  Enter Name        : ");
    float  marks = getMarksInput ("  Enter Marks (0-100): ");
    if (totalRecords >= MAX_STUDENTS) {
        cout << "  [!] Maximum student limit reached.\n";
        return;
    }
    records[totalRecords++] = Student(roll, name, marks);
    saveRecords(records, totalRecords);
    cout << "  [+] Student record added successfully.\n";
}

void searchStudent() {
    cout << "\n--- Search Student ---\n";
    int roll = getIntInput("  Enter Roll Number to search: ");
    for (int i = 0; i < totalRecords; i++) {
        if (records[i].getRollNumber() == roll) {
            printHeader();
            records[i].display();
            cout << string(55, '-') << "\n";
            return;
        }
    }
    cout << "  [!] No student found with Roll Number " << roll << ".\n";
}

void displayAll() {
    if (totalRecords == 0) {
        cout << "\n  [!] No student records found.\n";
        return;
    }
    cout << "\n--- All Student Records (" << totalRecords << ") ---";
    printHeader();
    for (int i = 0; i < totalRecords; i++)
        records[i].display();
    cout << string(55, '-') << "\n";
}

void updateStudent() {
    cout << "\n--- Update Student Record ---\n";
    int roll = getIntInput("  Enter Roll Number to update: ");
    for (int i = 0; i < totalRecords; i++) {
        if (records[i].getRollNumber() == roll) {
            cout << "  Current record:\n";
            printHeader();
            records[i].display();
            cout << string(55, '-') << "\n";
            cout << "\n  What would you like to update?\n";
            cout << "  1. Name\n";
            cout << "  2. Marks\n";
            cout << "  3. Both\n";
            int choice = getIntInput("  Enter choice: ");
            if (choice == 1 || choice == 3) {
                string newName = getStringInput("  Enter new Name: ");
                records[i].setName(newName);
            }
            if (choice == 2 || choice == 3) {
                float newMarks = getMarksInput("  Enter new Marks (0-100): ");
                records[i].setMarks(newMarks);
            }
            saveRecords(records, totalRecords);
            cout << "  [+] Record updated successfully.\n";
            return;
        }
    }
    cout << "  [!] No student found with Roll Number " << roll << ".\n";
}

void deleteStudent() {
    cout << "\n--- Delete Student Record ---\n";
    int roll = getIntInput("  Enter Roll Number to delete: ");
    for (int i = 0; i < totalRecords; i++) {
        if (records[i].getRollNumber() == roll) {
            cout << "  Record to delete:\n";
            printHeader();
            records[i].display();
            cout << string(55, '-') << "\n";
            cout << "  Are you sure you want to delete this record? (y/n): ";
            char confirm;
            cin >> confirm;
            clearInput();
            if (confirm == 'y' || confirm == 'Y') {
                for (int j = i; j < totalRecords - 1; j++)
                    records[j] = records[j + 1];
                totalRecords--;
                saveRecords(records, totalRecords);
                cout << "  [+] Record deleted successfully.\n";
            } else {
                cout << "  [-] Deletion cancelled.\n";
            }
            return;
        }
    }
    cout << "  [!] No student found with Roll Number " << roll << ".\n";
}

void printMenu() {
    cout << "\n";
    cout << "  ==========================================\n";
    cout << "        STUDENT MANAGEMENT SYSTEM          \n";
    cout << "  ==========================================\n";
    cout << "   1. Add Student Record                   \n";
    cout << "   2. Search Student by Roll Number        \n";
    cout << "   3. Display All Records                  \n";
    cout << "   4. Update Student Record                \n";
    cout << "   5. Delete Student Record                \n";
    cout << "   6. Exit                                 \n";
    cout << "  ==========================================\n";
    cout << "  Enter your choice: ";
}

int main() {
    totalRecords = loadRecords(records, MAX_STUDENTS);
    int choice;
    do {
        printMenu();
        if (!(cin >> choice)) {
            clearInput();
            choice = 0;
        } else {
            clearInput();
        }
        switch (choice) {
            case 1: addStudent();    break;
            case 2: searchStudent(); break;
            case 3: displayAll();    break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "\n  [!] Invalid choice. Please enter 1-6.\n";
        }
    } while (choice != 6);
    return 0;
}