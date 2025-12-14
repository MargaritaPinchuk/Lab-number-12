#include "student.h"
#include <iostream>
#include <map>
#include <string>
#include <clocale>

using std::cout;
using std::string;
using std::map;

int main() {
    setlocale(LC_ALL, "RUS");

    map<int, SStudData> students;

    cout << "ОБРАБОТКА ДАННЫХ СТУДЕНТОВ\n";

    // 1. Ввод данных из текстового файла
    cout << "\n1. Ввод данных из файла 'students.txt'...\n";
    readDataFromFile(students, "students.txt");

    if (students.empty()) {
        cout << "Файл пуст или не найден. Программа завершена!\n";
        return 0;
    }

    // 2. Отсортировать по номеру зачетки и вывести
    cout << "\n2. Список студентов (отсортировано по номеру зачетки):\n";
    printAllStudents(students);

    // 3. Вычислить средний балл по каждому студенту
    cout << "\n3. Средний балл по каждому студенту:\n";
    calculateAndPrintAverages(students);

    // 4. Вывести список всех студентов в алфавитном порядке
    cout << "\n4. Список студентов в алфавитном порядке:\n";
    printStudentsAlphabetically(students);

    // 5. Вывести список студентов, средний балл которых принадлежит заданному диапазону
    cout << "\n5. Студенты со средним баллом от 4.0 до 5.0:\n";
    printStudentsByAverageRange(students, 4.0, 5.0);

    // 6. Вывести список студентов, которые сдавали заданный предмет
    cout << "\n6. Студенты, сдававшие 'Математика':\n";
    printStudentsBySubject(students, "Математика");

    // 7. Определить, сколько студентов сдавало каждый предмет
    cout << "\n7. Количество студентов по каждому предмету:\n";
    countStudentsPerSubject(students);

    // 8. Для каждого предмета определить средний балл, и вывести предметы и баллы в порядке убывания баллов
    cout << "\n8. Средний балл по предметам (в порядке убывания):\n";
    calculateAveragePerSubject(students);

    // 9. Найти всех студентов с максимальной суммой баллов
    cout << "\n9. Студенты с максимальной суммой баллов:\n";
    findStudentsWithMaxTotalScore(students);

    // 10. Найти всех студентов с неудовлетворительными оценками
    cout << "\n10. Студенты с неудовлетворительными оценками (1,2,3):\n";
    findStudentsWithUnsatisfactory(students);

    cout << "ВСЕ ЗАДАНИЯ ВЫПОЛНЕНЫ!" << '\n';

    return 0;
}