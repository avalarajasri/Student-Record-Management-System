#include <iostream>
#include <fstream>
using namespace std;

class Student {
public:
    int roll;
    char name[50];
    float marks;

    void input() {
        cout << "Enter Roll: ";
        cin >> roll;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "Roll: " << roll << endl;
        cout << "Name: " << name << endl;
        cout << "Marks: " << marks << endl;
        cout << "-------------------" << endl;
    }
};


void addStudent() {
    Student s;
    ofstream file("student.txt", ios::app);

    s.input();
    file.write((char*)&s, sizeof(s));

    file.close();
    cout << "Student Added Successfully\n";
}


void displayStudents() {
    Student s;
    ifstream file("student.txt");

    while(file.read((char*)&s, sizeof(s))) {
        s.display();
    }

    file.close();
}


void searchStudent() {
    Student s;
    ifstream file("student.txt");

    int roll, found = 0;
    cout << "Enter Roll to Search: ";
    cin >> roll;

    while(file.read((char*)&s, sizeof(s))) {
        if(s.roll == roll) {
            s.display();
            found = 1;
        }
    }

    if(!found)
        cout << "Student Not Found\n";

    file.close();
}


void deleteStudent() {
    Student s;
    ifstream file("student.txt");
    ofstream temp("temp.txt");

    int roll, found = 0;
    cout << "Enter Roll to Delete: ";
    cin >> roll;

    while(file.read((char*)&s, sizeof(s))) {
        if(s.roll != roll) {
            temp.write((char*)&s, sizeof(s));
        } else {
            found = 1;
        }
    }

    file.close();
    temp.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    if(found)
        cout << "Student Deleted\n";
    else
        cout << "Student Not Found\n";
}


int main() {
    int choice;

    do {
        cout << "\n--- Student Record System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid Choice\n";
        }

    } while(choice != 5);

    return 0;
}
