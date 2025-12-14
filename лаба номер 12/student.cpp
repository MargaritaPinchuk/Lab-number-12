#include "student.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <numeric>

using std::cout;
using std::cerr;
using std::string;
using std::vector;
using std::map;
using std::pair;
using std::ifstream;
using std::istringstream;
using std::getline;
using std::stoi;
using std::sort;
using std::accumulate;

// Методы структуры SStudData
double SStudData::getAverageMark() const {
    if (Marks.empty()) return 0.0;

    double sum{ 0.0 };
    for (const auto& mark : Marks) {
        sum += mark.Mark;
    }
    return sum / Marks.size();
}

bool SStudData::hasUnsatisfactory() const {
    for (const auto& mark : Marks) {
        if (mark.Mark <= 3) {
            return true;
        }
    }
    return false;
}

int SStudData::getTotalScore() const {
    int total{ 0 };
    for (const auto& mark : Marks) {
        total += mark.Mark;
    }
    return total;
}

bool SStudData::hasSubject(const string& subject) const {
    for (const auto& mark : Marks) {
        if (mark.Subject == subject) {
            return true;
        }
    }
    return false;
}

// Основные функции

// 1. Ввод данных из текстового файла
void readDataFromFile(map<int, SStudData>& students, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл! " << filename << '\n';
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        istringstream iss(line);
        SStudData student;
        string marksStr;

        // Формат: Фамилия И.О.;НомерЗачетки;Предмет1:Оценка1,Предмет2:Оценка2,...
        if (getline(iss, student.Name, ';')) {
            string numStr;
            if (getline(iss, numStr, ';')) {
                student.Number = stoi(numStr);

                if (getline(iss, marksStr)) {
                    // Разбираем оценки
                    istringstream marksStream(marksStr);
                    string markPair;

                    while (getline(marksStream, markPair, ',')) {
                        size_t colonPos = markPair.find(':');
                        if (colonPos != string::npos) {
                            string subject = markPair.substr(0, colonPos);
                            int mark = stoi(markPair.substr(colonPos + 1));
                            student.Marks.push_back(SMark(subject, mark));
                        }
                    }

                    students[student.Number] = student;
                }
            }
        }
    }

    file.close();
    cout << "Загружено " << students.size() << " студентов\n";
}

// 2. Отсортировать по номеру зачетки и вывести 
void printAllStudents(const map<int, SStudData>& students) {
    cout << "\nВСЕ СТУДЕНТЫ (отсортировано по номеру зачетки)\n";

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;
        cout << "Фамилия И.О.: " << student.Name << '\n'
            << "Номер зачетки: " << student.Number << '\n'
            << "Предметов: " << student.Marks.size() << "\n\n";
    }
}

// 3. Вычислить средний балл по каждому студенту и вывести
void calculateAndPrintAverages(const map<int, SStudData>& students) {
    cout << "\nСРЕДНИЕ БАЛЛЫ СТУДЕНТОВ\n";

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;
        double avg = student.getAverageMark();
        cout << student.Name << " (зачетка: " << student.Number << "): "
            << avg << '\n';
    }
}

// 4. Вывести список всех студентов в алфавитном порядке
void printStudentsAlphabetically(const map<int, SStudData>& students) {
    cout << "\nСПИСОК СТУДЕНТОВ В АЛФАВИТНОМ ПОРЯДКЕ\n";

    vector<pair<string, pair<int, double>>> sortedStudents;

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;
        sortedStudents.push_back({ student.Name, {student.Number, student.getAverageMark()} });
    }

    sort(sortedStudents.begin(), sortedStudents.end(),
        [](const auto& a, const auto& b) {
            if (a.first != b.first) return a.first < b.first;
            return a.second.second > b.second.second;
        });

    int counter{ 1 };
    for (const auto& student : sortedStudents) {
        cout << counter++ << ". " << student.first
            << " (зачетка: " << student.second.first
            << ", средний балл: " << student.second.second << ")\n";
    }
}

// 5. Вывести список студентов, средний балл которых принадлежит заданному диапазону
void printStudentsByAverageRange(const map<int, SStudData>& students, double minAvg, double maxAvg) {
    cout << "\nСТУДЕНТЫ С БАЛЛОМ ОТ " << minAvg << " ДО " << maxAvg << '\n';

    vector<pair<double, pair<string, int>>> filteredStudents;

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;
        double avg = student.getAverageMark();

        if (avg >= minAvg && avg <= maxAvg) {
            filteredStudents.push_back({ avg, {student.Name, student.Number} });
        }
    }

    sort(filteredStudents.rbegin(), filteredStudents.rend());

    for (const auto& student : filteredStudents) {
        cout << student.second.first << " (зачетка: " << student.second.second
            << ", балл: " << student.first << ")\n";
    }
}

// 6. Вывести список студентов, которые сдавали заданный предмет
void printStudentsBySubject(const map<int, SStudData>& students, const string& subject) {
    cout << "\nСТУДЕНТЫ, СДАВАВШИЕ " << subject << '\n';

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;

        for (const auto& mark : student.Marks) {
            if (mark.Subject == subject) {
                cout << student.Name << " (зачетка: " << student.Number
                    << ", оценка: " << mark.Mark << ")\n";
                break;
            }
        }
    }
}

// 7. Определить, сколько студентов сдавало каждый предмет
void countStudentsPerSubject(const map<int, SStudData>& students) {
    cout << "\nКОЛИЧЕСТВО СТУДЕНТОВ ПО КАЖДОМУ ПРЕДМЕТУ\n";

    map<string, int> subjectCount;

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;

        for (const auto& mark : student.Marks) {
            subjectCount[mark.Subject]++;
        }
    }

    for (const auto& subject : subjectCount) {
        cout << subject.first << ": " << subject.second << " студентов\n";
    }
}

// 8. Для каждого предмета определить средний балл, и вывести предметы и баллы в порядке убывания баллов
void calculateAveragePerSubject(const map<int, SStudData>& students) {
    cout << "\nСРЕДНИЙ БАЛЛ ПО ПРЕДМЕТАМ (в порядке убывания)\n";

    map<string, pair<int, double>> subjectData;

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;

        for (const auto& mark : student.Marks) {
            subjectData[mark.Subject].first += mark.Mark;
            subjectData[mark.Subject].second++;
        }
    }

    vector<pair<double, string>> subjectAverages;

    for (const auto& subject : subjectData) {
        double avg = subject.second.first / subject.second.second;
        subjectAverages.push_back({ avg, subject.first });
    }

    sort(subjectAverages.rbegin(), subjectAverages.rend());

    for (const auto& subject : subjectAverages) {
        cout << subject.second << ": " << subject.first << '\n';
    }
}

// 9. Найти всех студентов с максимальной суммой баллов
void findStudentsWithMaxTotalScore(const map<int, SStudData>& students) {
    cout << "\nСТУДЕНТЫ С МАКСИМАЛЬНОЙ СУММОЙ БАЛЛОВ\n";

    int maxTotal{ 0 };

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;
        int total = student.getTotalScore();
        if (total > maxTotal) {
            maxTotal = total;
        }
    }

    cout << "Максимальная сумма баллов: " << maxTotal << '\n';

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;
        int total = student.getTotalScore();

        if (total == maxTotal) {
            cout << student.Name << " (зачетка: " << student.Number
                << ", сумма баллов: " << total << ")\n";
        }
    }
}

// 10. Найти всех студентов с неудовлетворительными оценками (1,2,3)
void findStudentsWithUnsatisfactory(const map<int, SStudData>& students) {
    cout << "\nСТУДЕНТЫ С НЕУДОВЛЕТВОРИТЕЛЬНЫМИ ОЦЕНКАМИ (1,2,3)\n";

    for (const auto& studentPair : students) {
        const SStudData& student = studentPair.second;

        if (student.hasUnsatisfactory()) {
            cout << student.Name << " (зачетка: " << student.Number << ") - ";

            bool first = true;
            for (const auto& mark : student.Marks) {
                if (mark.Mark <= 3) {
                    if (!first) cout << ", ";
                    cout << mark.Subject << ": " << mark.Mark;
                    first = false;
                }
            }
            cout << '\n';
        }
    }
}