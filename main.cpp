#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;

struct Student {
    string id, name, program;
    int year;
    float marks[5];
    double gpa;
    string standing;

    void setDefault() {
        gpa = 0.0;
        standing = "Not Calculated";
        for (int i = 0; i < 5; i++)
            marks[i] = 0;
    }
};


void login(string, string);
void menu(Student[], int&);
void studentRegistration(Student[], int&);
void Studentlist(Student[], int);
void examinationmark(Student[], int);
void GPAcalculation(Student[], int);
void searchStudent(Student[], int);
void deleteStudent(Student[], int&);
void updateStudent(Student[], int&);
int findStudentIndex(Student[], int, string);


int main()
{
    Student students[100];
    int studentcount = 0;
    string username, password;

    cout << "====================================" << endl;
    cout << "  STUDENT MANAGEMENT SYSTEM LOGIN" << endl;
    cout << "====================================" << endl;

    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    login(username, password);

    return 0;
}


void login(string usrNme, string psswrd)
{
    string username = "janith_21", password = "@1234*";

    if (usrNme == username && psswrd == password)
    {
        cout << "Login Success!" << endl;

        Student students[100];
        int studentcount = 0;

        menu(students, studentcount);
    }
    else
    {
        cout << "Invalid login" << endl;
    }
}

void menu(Student students[], int& studentcount)
{
    int choice;

    do {
        cout << "=========== MAIN MENU ===========" << endl;

        cout << "1. Register Student" << endl;
        cout << "2. View Student List" << endl;
        cout << "3. Enter Marks" << endl;
        cout << "4. Calculate GPA" << endl;
        cout << "5. Update Student" << endl;
        cout << "6. Search Student" << endl;
        cout << "7. Delete Student" << endl;
        cout << "8. Logout" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: studentRegistration(students, studentcount); break;
        case 2: Studentlist(students, studentcount); break;
        case 3: examinationmark(students, studentcount); break;
        case 4: GPAcalculation(students, studentcount); break;
        case 5: updateStudent(students, studentcount); break;
        case 6: searchStudent(students, studentcount); break;
        case 7: deleteStudent(students, studentcount); break;
        case 8: cout << "Logging out..." << endl;
            return;
        case 9: cout << "Program terminated" << endl;
            exit(0);
        default: cout << "Invalid choice, agine try!!!" << endl;
        }

    } while (true);
}


void studentRegistration(Student students[], int& studentcount)
{
    if (studentcount >= 100) {
        cout << "Student limit reached!" << endl;
        return;
    }

    cout << "====== Student Registration ======" << endl;

    cout << "Enter ID:";
    cin >> students[studentcount].id;

    cin.ignore();

    cout << "Enter Full Name: ";
    getline(cin, students[studentcount].name);

    cout << "Enter Program: ";
    getline(cin, students[studentcount].program);

    cout << "Enter Year: ";
    cin >> students[studentcount].year;

    students[studentcount].setDefault();

    studentcount++;

    cout << "Student registered successfully!" << endl;
}


void Studentlist(Student students[], int studentcount)
{
    if (studentcount == 0) {
        cout << "No students available." << endl;
        return;
    }

    cout << "====== STUDENT LIST ======" << endl;

    for (int i = 0; i < studentcount; i++)
    {
        cout << "Student" << i + 1 << endl;
        cout << "ID        : " << students[i].id << endl;
        cout << "Name      : " << students[i].name << endl;
        cout << "Program   : " << students[i].program << endl;
        cout << "Year      : " << students[i].year << endl;
        cout << "GPA       : " << fixed << setprecision(2) << students[i].gpa << endl;
        cout << "Standing  : " << students[i].standing << endl;
    }
}

int findStudentIndex(Student students[], int studentcount, string id)
{
    for (int i = 0; i < studentcount; i++)
    {
        if (students[i].id == id)
            return i;
    }
    return -1;
}


void examinationmark(Student students[], int studentcount)
{
    string id;
    cout << "Enter Student ID: ";
    cin >> id;

    int index = findStudentIndex(students, studentcount, id);

    if (index == -1) {
        cout << "Student not found" << endl;
        return;
    }

    cout << "Enter marks for 5 subjects:" << endl;


    for (int i = 0; i < 5; i++)
    {
        do {
            cout << "Subject " << i + 1 << ": ";
            cin >> students[index].marks[i];

            if (students[index].marks[i] < 0 || students[index].marks[i] > 100)
                cout << "Invalid mark! Enter between 0-100" << endl;

        } while (students[index].marks[i] < 0 || students[index].marks[i] > 100);
    }

    cout << "Marks saved successfully" << endl;
}


void GPAcalculation(Student students[], int studentcount)
{
    for (int i = 0; i < studentcount; i++)
    {
        float total = 0;

        for (int j = 0; j < 5; j++)
            total += students[i].marks[j];

        float avg = total / 5;

        if (avg >= 75) {
            students[i].gpa = 4.0;
            students[i].standing = "Distinction";
        }
        else if (avg >= 65) {
            students[i].gpa = 3.0;
            students[i].standing = "Merit";
        }
        else if (avg >= 50) {
            students[i].gpa = 2.0;
            students[i].standing = "Pass";
        }
        else {
            students[i].gpa = 0.0;
            students[i].standing = "Fail";
        }
    }

    cout << "GPA calculation completed" << endl;
}

void searchStudent(Student students[], int studentcount)
{
    string id;
    cout << "Enter Student ID: ";
    cin >> id;

    int index = findStudentIndex(students, studentcount, id);

    if (index == -1) {
        cout << "Student not found" << endl;
        return;
    }

    cout << "====== Student Found =====" << endl;
    cout << "Name: " << students[index].name << endl;
    cout << "Program: " << students[index].program << endl;
    cout << "Year: " << students[index].year << endl;
    cout << "GPA: " << students[index].gpa << endl;
    cout << "Standing: " << students[index].standing << endl;
}

void deleteStudent(Student students[], int& studentcount)
{
    string id;
    cout << "Enter ID to delete: ";
    cin >> id;

    int index = findStudentIndex(students, studentcount, id);

    if (index == -1) {
        cout << "Student not found" << endl;
        return;
    }

    for (int i = index; i < studentcount - 1; i++)
        students[i] = students[i + 1];

    studentcount--;

    cout << "Student deleted successfully" << endl;
}

void updateStudent(Student students[], int& studentcount)
{
    string id;
    cout << "Enter Student ID: ";
    cin >> id;

    int index = findStudentIndex(students, studentcount, id);

    if (index == -1) {
        cout << "Student not found" << endl;
        return;
    }

    cin.ignore();

    cout << "Enter new program: ";
    getline(cin, students[index].program);

    cout << "Enter new year: ";
    cin >> students[index].year;

    cout << "Student updated successfully" << endl;
}
