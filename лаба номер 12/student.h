#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>
#include <map>

using std::string;
using std::vector;
using std::map;

struct SMark {
    string Subject; 
    int Mark{};

    SMark() : Mark(0) {}
    SMark(const string& subj, int mark) : Subject(subj), Mark(mark) {}
};

struct SStudData {
    string Name;           
    int Number{};          
    vector<SMark> Marks;   

    double getAverageMark() const;
    bool hasUnsatisfactory() const;
    int getTotalScore() const;
    bool hasSubject(const string& subject) const;
};

// Основные функции
void readDataFromFile(map<int, SStudData>& students, const string& filename);
void printAllStudents(const map<int, SStudData>& students);
void calculateAndPrintAverages(const map<int, SStudData>& students);
void printStudentsAlphabetically(const map<int, SStudData>& students);
void printStudentsByAverageRange(const map<int, SStudData>& students, double minAvg, double maxAvg);
void printStudentsBySubject(const map<int, SStudData>& students, const string& subject);
void countStudentsPerSubject(const map<int, SStudData>& students);
void calculateAveragePerSubject(const map<int, SStudData>& students);
void findStudentsWithMaxTotalScore(const map<int, SStudData>& students);
void findStudentsWithUnsatisfactory(const map<int, SStudData>& students);

#endif // STUDENT_H