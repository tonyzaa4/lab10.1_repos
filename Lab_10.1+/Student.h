#pragma once

#include <string>
#include <iostream>

using namespace std;

enum Specializacia { KN, INF, ME, FINF, TN };
enum Kurs { I = 1, II, III, IV, V, VI };

struct Student
{
    string prizv;
    Kurs kurs;
    Specializacia specializacia;
    unsigned physics;
    unsigned math;
    union
    {
        int program;
        int chusmet;
        int pedagogika;
    };
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
void PrintAverage(Student* p, const int N);
int FindHighAverage(Student* p, const int N);
void FindBestSubject(Student* p, const int N);
double GetAverageGrade(Student& s);