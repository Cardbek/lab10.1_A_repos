#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>
using namespace std;

enum Specialty {
    KN,     // Комп'ютерні науки
    IPZ,    // Інженерія ПЗ
    KI,     // Комп'ютерна інженерія
    KIB,    // Кібербезпека
    UNKNOWN
};

struct Student {
    string surname;
    int course;
    Specialty specialty;
    int gradePhysics;
    int gradeMath;
    int gradeCS;
};

string specialtyToString(Specialty s);
Specialty intToSpecialty(int i);
void inputStudent(Student& s, int index);
void fillArray(Student* students, int count);
void printHeader();
void printStudentRow(const Student& s, int index);
void printTable(const Student* students, int count);
double calculatePercentageNoThrees(const Student* students, int count);
void printStudentsGoodPhysics(const Student* students, int count);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int studentCount;
    cout << "Введiть кiлькiсть студентiв: ";
    cin >> studentCount;

    if (studentCount <= 0) {
        cout << "Кiлькiсть студентiв має бути додатною." << endl;
        return 1;
    }

    // Виділення динамічної пам'яті
    Student* students = new Student[studentCount];

    fillArray(students, studentCount);

    printTable(students, studentCount);

    //Обчислити процент студентів без трійок
    double percentage = calculatePercentageNoThrees(students, studentCount);
    cout << fixed << setprecision(2);
    cout << "\nПроцент студентiв, якi вчаться без трiйок: " << percentage << "%" << endl;

    // Вивести прізвища тих, хто має 4 або 5 з фізики
    printStudentsGoodPhysics(students, studentCount);

    delete[] students;

    return 0;
}


// Допоміжна функція для перетворення Enum у рядок
string specialtyToString(Specialty s) {
    switch (s) {
    case KN: return "КН";
    case IPZ: return "IПЗ";
    case KI: return "КI";
    case KIB: return "Кiбер.";
    default: return "Н/Д";
    }
}

// Допоміжна функція для перетворення числа у Enum
Specialty intToSpecialty(int i) {
    switch (i) {
    case 0: return KN;
    case 1: return IPZ;
    case 2: return KI;
    case 3: return KIB;
    default: return UNKNOWN;
    }
}

void inputStudent(Student& s, int index) {
    cout << "\nСтудент №" << index + 1 << ":" << endl;
    cout << "  Прiзвище: ";
    cin >> s.surname;
    cout << "  Курс: ";
    cin >> s.course;

    int specIndex;
    cout << "  Спецiальнiсть (0-КН, 1-IПЗ, 2-КI, 3-Кiбер.): ";
    cin >> specIndex;
    s.specialty = intToSpecialty(specIndex);

    cout << "  Оцiнка з фiзики: ";
    cin >> s.gradePhysics;
    cout << "  Оцiнка з математики: ";
    cin >> s.gradeMath;
    cout << "  Оцiнка з iнформатики: ";
    cin >> s.gradeCS;
}

void fillArray(Student* students, int count) {
    for (int i = 0; i < count; i++) {
        inputStudent(students[i], i);
    }
}

void printHeader() {
    cout << endl;
    cout << "==================================================================" << endl;
    cout << "| № | "
        << left << setw(15) << "Прiзвище"
        << "| " << setw(5) << "Курс"
        << "| " << setw(10) << "Спец."
        << "| " << setw(6) << "Фiз."
        << "| " << setw(6) << "Мат."
        << "| " << setw(6) << "Iнф." << " |" << endl;
    cout << "==================================================================" << endl;
}

// Вивід рядка одного студента
void printStudentRow(const Student& s, int index) {
    cout << "| " << setw(2) << index + 1 << "| "
        << left << setw(15) << s.surname
        << "| " << setw(5) << s.course
        << "| " << setw(10) << specialtyToString(s.specialty)
        << "| " << setw(6) << s.gradePhysics
        << "| " << setw(6) << s.gradeMath
        << "| " << setw(6) << s.gradeCS << " |" << endl;
}

// Функція виводу всієї таблиці
void printTable(const Student* students, int count) {
    printHeader();
    for (int i = 0; i < count; i++) {
        printStudentRow(students[i], i);
    }
    cout << "==================================================================" << endl;
}

//  Функція, яка обчислює процент студентів без трійок (оцінки > 3)
double calculatePercentageNoThrees(const Student* students, int count) {
    if (count == 0) return 0.0;

    int goodStudentCount = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].gradePhysics > 3 &&
            students[i].gradeMath > 3 &&
            students[i].gradeCS > 3) {
            goodStudentCount++;
        }
    }

    return (static_cast<double>(goodStudentCount) / count) * 100.0;
}

// Функція виводу студентів з оцінкою 4 або 5 з фізики
void printStudentsGoodPhysics(const Student* students, int count) {
    cout << "\nСтуденти, якi отримали з фiзики оцiнки \"5\" або \"4\":" << endl;
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (students[i].gradePhysics >= 4) {
            cout << "- " << students[i].surname << " (Фiзика: " << students[i].gradePhysics << ")" << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "Таких студентiв немає." << endl;
    }
}