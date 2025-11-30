#include <iostream>
#include <Windows.h>
#include <locale.h>
#include "Student.h" 

using namespace std;

int main()
{
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;
    Student* p = new Student[N];

    Create(p, N);
    Print(p, N);

    PrintAverage(p, N);
    int count = FindHighAverage(p, N);
    cout << "Загальна кількість відмінників (>4.5): " << count << endl << endl;

    FindBestSubject(p, N);

    delete[] p;
    return 0;
}