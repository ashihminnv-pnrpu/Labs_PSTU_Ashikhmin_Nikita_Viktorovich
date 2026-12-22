#include <iostream>
#include <cstring>
using namespace std;


struct Student
{
    char surname[50];
    int course;
    char group[20];
};


void printStudent(const char* surname = "Иванов", int course = 1, const char* group = "ИКС-26-1б")
{
    Student s;
    strcpy(s.surname, surname);
    s.course = course;
    strcpy(s.group, group);

    cout << "Фамилия: " << s.surname
         << " | Курс: " << s.course
         << " | Группа: " << s.group << endl;
}

int main()
{
    cout << "1. Все параметры заданы явно:" << endl;
    printStudent("Петров", 2, "РИС-24-2б");

    cout << "\n2. Часть параметров задана явно, часть опущена:" << endl;
    printStudent("Сидоров", 3);
    printStudent("Смирнова");

    cout << "\n3. Все параметры опущены (используются значения по умолчанию):" << endl;
    printStudent();

    return 0;
}
