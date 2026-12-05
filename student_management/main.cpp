#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

struct Student {
    int rollNo;
    string name;
    int age;
    string course;
    float marks;
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    ifstream check("students.txt");
    Student temp;
    while (check >> temp.rollNo) {
        check.ignore();
        getline(check, temp.name);
        check >> temp.age;
        check.ignore();
        getline(check, temp.course);
        check >> temp.marks;

        if (temp.rollNo == s.rollNo) {
            cout << "\nRoll number already exists!\n";
            check.close();
            file.close();
            return;
        }
    }
    check.close();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file << s.rollNo << '\n'
         << s.name << '\n'
         << s.age << '\n'
         << s.course << '\n'
         << s.marks << '\n';

    file.close();

    cout << "\nStudent added successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    Student s;

    if (!file || file.peek() == EOF) {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n--------------- STUDENT RECORDS ---------------\n";

    cout << left
         << setw(12) << "Roll No"
         << setw(22) << "Name"
         << setw(8) << "Age"
         << setw(20) << "Course"
         << setw(10) << "Marks" << '\n';

    cout << "---------------------------------------------------------------\n";

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.course);
        file >> s.marks;

        cout << left
             << setw(12) << s.rollNo
             << setw(22) << s.name
             << setw(8) << s.age
             << setw(20) << s.course
             << setw(10) << s.marks << '\n';
    }

    file.close();
}

void searchStudent() {
    int roll;
    Student s;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.txt");

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.course);
        file >> s.marks;

        if (s.rollNo == roll) {
            cout << "\nStudent Found!\n";
            cout << "Roll Number : " << s.rollNo << '\n';
            cout << "Name        : " << s.name << '\n';
            cout << "Age         : " << s.age << '\n';
            cout << "Course      : " << s.course << '\n';
            cout << "Marks       : " << s.marks << '\n';
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent not found!\n";
}

void updateStudent() {
    int roll;
    Student s;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.course);
        file >> s.marks;

        if (s.rollNo == roll) {
            found = true;

            cout << "\nEnter New Name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Course: ";
            getline(cin, s.course);

            cout << "Enter New Marks: ";
            cin >> s.marks;
        }

        temp << s.rollNo << '\n'
             << s.name << '\n'
             << s.age << '\n'
             << s.course << '\n'
             << s.marks << '\n';
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent updated successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

void deleteStudent() {
    int roll;
    Student s;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.course);
        file >> s.marks;

        if (s.rollNo == roll) {
            found = true;
            continue;
        }

        temp << s.rollNo << '\n'
             << s.name << '\n'
             << s.age << '\n'
             << s.course << '\n'
             << s.marks << '\n';
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent deleted successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "====================================\n";
        cout << "Enter Your Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank you for using Student Management System!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
