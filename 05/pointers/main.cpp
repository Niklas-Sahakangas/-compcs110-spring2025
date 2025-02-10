#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

struct Student
{
    string name_;
    string birth_day_;
};

// Prints the given student and preceding text if such is given.
void print(Student* student, const string& pre_text = "")
{
    cout << pre_text;
    if(student)
    {
        cout << student->name_ << " --- " << student->birth_day_ << endl;
    }
    else
    {
        cout << "None" << endl;
    }
}

// TODO: Write the new functions here


void find_same(vector <Student*>course1, vector <Student*> course2){
    for (auto student1 : course1) {
        if (student1==nullptr){
            continue;
        }
        for (auto student2 : course2) {
            if (student1 == student2) {
                cout << "* Same student in two courses: " << student1->name_ << " --- " << student1->birth_day_ << std::endl;
            }
        }
    }
}


void find_identical(vector <Student *> Prog){

    map<string, int> student_count;
    bool found = false;

    // Lasketaan kuinka monta kertaa kukin opiskelija esiintyy
    for (Student* student : Prog) {
        if (student != nullptr) {
            string key = student->name_ + " --- " + student->birth_day_;
            student_count[key]++;
        }
    }

    // Tulostetaan vain ne, jotka esiintyvät useammin kuin kerran
    for (const auto& entry : student_count) {
        if (entry.second > 1) {
            cout << "* Identical students in a course: " << entry.first << endl;
            found = true;
        }
    }
}

Student* find_first_occurrence(string name, string day, vector<Student*>& prog){


    for (Student* student: prog){
        if (student==nullptr){
            continue;
        }
        if (student->name_ == name and student->birth_day_ == day){
            return student;
        }
    }
    return nullptr;
}


// Don't remove! Needed for tests.
#ifndef POINTERS_TEST
#define POINTERS_TEST
// Don't remove! Needed for tests.

// Main function (an example test case)
int main()
{
    // Students
    Student stud1{"Mortti", "2001-01-01"};
    Student stud2{"Vertti", "2002-02-02"};
    Student stud3{"Mortti", "2001-01-01"};

    // Assigning students to courses
    vector<Student*> prog1 = {nullptr, &stud1, &stud2};
    vector<Student*> prog2 = {&stud1, &stud2, nullptr, &stud3};
    vector<Student*> prog3 = {&stud1, &stud3};

    // Different seaches
    cout << "Seaching for same students from two different courses" << endl;
    find_same(prog1, prog2);

    cout << endl << "Searching for identical students from a course" << endl;
    find_identical(prog3);

    cout << endl << "Searching for a certain student from a course" << endl;
    Student* wanted = find_first_occurrence("Mortti", "2001-01-01", prog1);
    print(wanted, "* ");
    wanted = find_first_occurrence("Mortti", "2002-02-02", prog1);
    print(wanted, "* ");

    return 0;
}

// Don't remove! Needed for tests.
#endif //POINTERS_TEST
// Don't remove! Needed for tests.
