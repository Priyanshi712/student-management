#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Student {
public:
    int id;
    char name[50];
    int age;
    char course[50];

    void input() {
        cout << "Enter ID: ";
        cin >> id;

        cout << "Enter Name: ";
        cin.ignore(); // clear buffer
        cin.getline(name, 50);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Course: ";
        cin.ignore(); // clear buffer again
        cin.getline(course, 50);
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nCourse: " << course << endl;
        cout << "----------------------\n";
    }
};

// ✅ Add Student
void addStudent() {
    Student s;
    ofstream file("students.dat", ios::binary | ios::app);

    if (!file) {
        cout << "File error!\n";
        return;
    }

    s.input();
    file.write((char*)&s, sizeof(s));

    file.close();
    cout << "\nStudent Added Successfully!\n";
}

// ✅ Display All Students
void displayAll() {
    Student s;
    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nNo records found!\n";
        return;
    }

    while (file.read((char*)&s, sizeof(s))) {
        s.display();
    }

    file.close();
}

// ✅ Search Student
void searchStudent() {
    int searchId;
    Student s;
    bool found = false;

    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nNo records found!\n";
        return;
    }

    cout << "Enter ID to search: ";
    cin >> searchId;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == searchId) {
            s.display();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nStudent not found!\n";

    file.close();
}

// ✅ Delete Student
void deleteStudent() {
    int deleteId;
    Student s;
    bool found = false;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    if (!file || !temp) {
        cout << "File error!\n";
        return;
    }

    cout << "Enter ID to delete: ";
    cin >> deleteId;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == deleteId) {
            found = true;
        } else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

// ✅ Update Student
void updateStudent() {
    int updateId;
    Student s;
    bool found = false;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "File error!\n";
        return;
    }

    cout << "Enter ID to update: ";
    cin >> updateId;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == updateId) {
            cout << "\nEnter new details:\n";
            s.input();

            file.seekp(-sizeof(s), ios::cur); // FIXED (cleaner)
            file.write((char*)&s, sizeof(s));

            found = true;
            break;
        }
    }

    file.close();

    if (found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

// ✅ Main Menu
int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        // Input safety
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}