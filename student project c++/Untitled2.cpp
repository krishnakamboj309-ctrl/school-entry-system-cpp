#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

struct Student {
    int roll;
    string name;
    int marks[5];
    int attendedClasses;
    int totalClasses;
    float sgpa;
};

vector<Student> students;

// ================= 1 =================
void addStudent() {
    Student s;
    cout << "Enter Roll Number: ";
    cin >> s.roll;
    cout << "Enter Name: ";
    cin >> s.name;

    s.attendedClasses = 0;
    s.totalClasses = 0;
    s.sgpa = 0;

    for(int i=0;i<5;i++)
        s.marks[i] = 0;

    students.push_back(s);
    cout << "Student Added Successfully!\n";
}

// ================= 2 =================
void updateStudent() {
    int roll;
    cout << "Enter Roll to Update: ";
    cin >> roll;

    for(auto &s : students) {
        if(s.roll == roll) {
            cout << "Enter New Name: ";
            cin >> s.name;
            cout << "Updated Successfully!\n";
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 3 =================
void deleteStudent() {
    int roll;
    cout << "Enter Roll to Delete: ";
    cin >> roll;

    for(int i=0;i<students.size();i++) {
        if(students[i].roll == roll) {
            students.erase(students.begin()+i);
            cout << "Deleted Successfully!\n";
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 4 =================
void searchStudentByRoll() {
    int roll;
    cout << "Enter Roll to Search: ";
    cin >> roll;

    for(auto s : students) {
        if(s.roll == roll) {
            cout << "Name: " << s.name << endl;
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 5 =================
void displayAllStudents() {
    for(auto s : students) {
        cout << "Roll: " << s.roll << " Name: " << s.name << endl;
    }
}

// ================= 6 =================
void markAttendance() {
    int roll;
    cout << "Enter Roll: ";
    cin >> roll;

    for(auto &s : students) {
        if(s.roll == roll) {
            cout << "Enter Total Classes: ";
            cin >> s.totalClasses;
            cout << "Enter Attended Classes: ";
            cin >> s.attendedClasses;
            cout << "Attendance Updated!\n";
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 7 =================
void calculateAttendancePercentage() {
    int roll;
    cout << "Enter Roll: ";
    cin >> roll;

    for(auto s : students) {
        if(s.roll == roll) {
            if(s.totalClasses == 0) {
                cout << "No Attendance Data!\n";
                return;
            }
            float percent = (float)s.attendedClasses / s.totalClasses * 100;
            cout << "Attendance %: " << percent << "%\n";
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 8 =================
void addMarks() {
    int roll;
    cout << "Enter Roll: ";
    cin >> roll;

    for(auto &s : students) {
        if(s.roll == roll) {
            for(int i=0;i<5;i++) {
                cout << "Enter Marks for Subject " << i+1 << ": ";
                cin >> s.marks[i];
            }
            cout << "Marks Added!\n";
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 9 =================
void calculateTotalMarks() {
    int roll;
    cout << "Enter Roll: ";
    cin >> roll;

    for(auto s : students) {
        if(s.roll == roll) {
            int total = 0;
            for(int i=0;i<5;i++)
                total += s.marks[i];

            cout << "Total Marks: " << total << endl;
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 10 =================
void calculateSGPA() {
    int roll;
    cout << "Enter Roll: ";
    cin >> roll;

    for(auto &s : students) {
        if(s.roll == roll) {
            int total = 0;
            for(int i=0;i<5;i++)
                total += s.marks[i];

            s.sgpa = (float)total / 500 * 10;
            cout << "SGPA: " << s.sgpa << endl;
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 11 =================
void calculateCGPA() {
    if(students.size() == 0) {
        cout << "No Students!\n";
        return;
    }

    float total = 0;
    for(auto s : students)
        total += s.sgpa;

    cout << "CGPA (Average of SGPA): " << total/students.size() << endl;
}

// ================= 12 =================
void generateReportCard() {
    int roll;
    cout << "Enter Roll: ";
    cin >> roll;

    for(auto s : students) {
        if(s.roll == roll) {
            cout << "----- REPORT CARD -----\n";
            cout << "Name: " << s.name << endl;
            cout << "Roll: " << s.roll << endl;

            int total = 0;
            for(int i=0;i<5;i++) {
                cout << "Subject " << i+1 << ": " << s.marks[i] << endl;
                total += s.marks[i];
            }

            cout << "Total: " << total << endl;
            cout << "SGPA: " << s.sgpa << endl;
            return;
        }
    }
    cout << "Student Not Found!\n";
}

// ================= 13 =================
void sortStudentsByCGPA() {
    sort(students.begin(), students.end(), [](Student a, Student b){
        return a.sgpa > b.sgpa;
    });

    cout << "Students Sorted by SGPA!\n";
}

// ================= 14 =================
void saveStudentDataToFile() {
    ofstream file("students.txt");

    for(auto s : students) {
        file << s.roll << " " << s.name << " ";
        for(int i=0;i<5;i++)
            file << s.marks[i] << " ";
        file << s.attendedClasses << " "
             << s.totalClasses << " "
             << s.sgpa << endl;
    }

    file.close();
    cout << "Data Saved To File!\n";
}

// ================= 15 =================
void loadStudentDataFromFile() {
    ifstream file("students.txt");

    if(!file)
        return;

    Student s;
    while(file >> s.roll >> s.name) {
        for(int i=0;i<5;i++)
            file >> s.marks[i];
        file >> s.attendedClasses >> s.totalClasses >> s.sgpa;

        students.push_back(s);
    }

    file.close();
}

// ================= MAIN =================
int main() {

    loadStudentDataFromFile();

    int choice;

    do {
        cout << "\n===== STUDENT ACADEMIC MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Update Student\n";
        cout << "3. Delete Student\n";
        cout << "4. Search Student By Roll\n";
        cout << "5. Display All Students\n";
        cout << "6. Mark Attendance\n";
        cout << "7. Calculate Attendance Percentage\n";
        cout << "8. Add Marks\n";
        cout << "9. Calculate Total Marks\n";
        cout << "10. Calculate SGPA\n";
        cout << "11. Calculate CGPA\n";
        cout << "12. Generate Report Card\n";
        cout << "13. Sort Students By CGPA\n";
        cout << "14. Save Student Data To File\n";
        cout << "15. Load Student Data From File\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: searchStudentByRoll(); break;
            case 5: displayAllStudents(); break;
            case 6: markAttendance(); break;
            case 7: calculateAttendancePercentage(); break;
            case 8: addMarks(); break;
            case 9: calculateTotalMarks(); break;
            case 10: calculateSGPA(); break;
            case 11: calculateCGPA(); break;
            case 12: generateReportCard(); break;
            case 13: sortStudentsByCGPA(); break;
            case 14: saveStudentDataToFile(); break;
            case 15: loadStudentDataFromFile(); break;
            case 0: saveStudentDataToFile();
                    cout << "Exiting Program...\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while(choice != 0);

    return 0;
}
