#include "Student.h" 
#include <iostream>
#include <iomanip>
#include <Windows.h>

using namespace std;


double GetAverageGrade(Student& s)
{
    double thirdSubject = 0;
    switch (s.specializacia)
    {
    case KN:
        thirdSubject = s.program;
        break;
    case INF:
        thirdSubject = s.chusmet;
        break;
    case ME:
    case FINF:
    case TN:
        thirdSubject = s.pedagogika;
        break;
    }
    return (s.physics + s.math + thirdSubject) / 3.0;
}

void Create(Student* p, const int N)
{
    int specializacia;
    int kurs;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cin.ignore();
        cout << " прізвище: "; getline(cin, p[i].prizv);
        cout << " курс: ";
        cin >> kurs;
        p[i].kurs = (Kurs)kurs;
        cout << " спеціалізація (0 - КН, 1 - Інф, 2 - Мат.Ек, 3 - Фіз.Інф, 4 - Труд.Нав): ";
        cin >> specializacia;
        cout << " оцінка з фізики: "; cin >> p[i].physics;
        cout << " оцінка з математики: "; cin >> p[i].math;
        p[i].specializacia = (Specializacia)specializacia;

        switch (p[i].specializacia)
        {
        case KN:
            cout << " оцінка з програмування: "; cin >> p[i].program;
            break;
        case INF:
            cout << " оцінка з чисельних методів: "; cin >> p[i].chusmet;
            break;
        case ME:
        case FINF:
        case TN:
            cout << " оцинка з педагогіки: "; cin >> p[i].pedagogika;
            break;
        }
        cout << endl;
    }
}

void Print(Student* p, const int N)
{
    string strSpecializacia[] = { "КН", "Інформ.", "Мат.Ек.", "Фіз.Інф.", "Труд.Нав." };

    cout << "=========================================================================="
        << endl;
    cout << "| № |   Прізвище  | Курс |  Спеціальн. | Фіз | Мат | Прог | ЧисМ | Педаг |"
        << endl;
    cout << "--------------------------------------------------------------------------"
        << endl;

    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(1) << right << i + 1 << " ";
        cout << "| " << setw(12) << left << p[i].prizv;
        cout << "| " << setw(4) << right << p[i].kurs << " ";
        cout << "| " << setw(11) << left << strSpecializacia[p[i].specializacia] << " ";
        cout << "| " << setw(3) << right << p[i].physics << " ";
        cout << "| " << setw(3) << right << p[i].math << " ";

        switch (p[i].specializacia)
        {
        case KN:
            cout << "| " << setw(4) << right << p[i].program << " ";
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(7) << " ";
            break;

        case INF:
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(5) << right << p[i].chusmet << " ";
            cout << "|" << setw(7) << " ";
            break;

        case ME:
        case FINF:
        case TN:
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(6) << right << p[i].pedagogika << " ";
            break;
        }

        cout << "|" << endl;
    }
    cout << "=========================================================================="
        << endl;
    cout << endl;
}

void PrintAverage(Student* p, const int N)
{
    cout << "=======================================" << endl;
    cout << "|        СЕРЕДНІ БАЛИ СТУДЕНТІВ       |" << endl;
    cout << "---------------------------------------" << endl;

    for (int i = 0; i < N; i++)
    {
        double avg = GetAverageGrade(p[i]);
        cout << "| " << setw(15) << left << p[i].prizv
            << " | " << fixed << setprecision(2) << avg << "              |" << endl;
    }
    cout << "=======================================" << endl << endl;
}

int FindHighAverage(Student* p, const int N)
{
    int count = 0;
    for (int i = 0; i < N; i++)
    {
        double avg = GetAverageGrade(p[i]);
        if (avg > 4.5)
        {
            count++;
        }
    }

    if (count == 0)
        cout << "Таких студентів немає." << endl;

    return count;
}

void FindBestSubject(Student* p, const int N)
{
    double sumPhys = 0, sumMath = 0, sumProg = 0, sumChusmet = 0, sumPedag = 0;
    int countProg = 0, countChusmet = 0, countPedag = 0;

    for (int i = 0; i < N; i++)
    {
        sumPhys += p[i].physics;
        sumMath += p[i].math;

        switch (p[i].specializacia)
        {
        case KN:
            sumProg += p[i].program;
            countProg++;
            break;
        case INF:
            sumChusmet += p[i].chusmet;
            countChusmet++;
            break;
        case ME:
        case FINF:
        case TN:
            sumPedag += p[i].pedagogika;
            countPedag++;
            break;
        }
    }

    double avgPhys = sumPhys / N;
    double avgMath = sumMath / N;
    double avgProg = (countProg > 0) ? sumProg / countProg : 0;
    double avgChusmet = (countChusmet > 0) ? sumChusmet / countChusmet : 0;
    double avgPedag = (countPedag > 0) ? sumPedag / countPedag : 0;

    cout << "Статистика успішності по предметах:" << endl;
    cout << "-----------------------------------" << endl;
    cout << "Фізика:            " << fixed << setprecision(2) << avgPhys << endl;
    cout << "Математика:        " << avgMath << endl;
    if (countProg > 0) cout << "Програмування:     " << avgProg << endl;
    if (countChusmet > 0) cout << "Чисельні методи:   " << avgChusmet << endl;
    if (countPedag > 0) cout << "Педагогіка:        " << avgPedag << endl;
    cout << "-----------------------------------" << endl;

    double maxAvg = avgPhys;
    string bestSubject = "Фізика";

    if (avgMath > maxAvg) {
        maxAvg = avgMath; bestSubject = "Математика";
    }
    if (countProg > 0 && avgProg > maxAvg) {
        maxAvg = avgProg; bestSubject = "Програмування";
    }
    if (countChusmet > 0 && avgChusmet > maxAvg) {
        maxAvg = avgChusmet; bestSubject = "Чисельні методи";
    }
    if (countPedag > 0 && avgPedag > maxAvg) {
        maxAvg = avgPedag; bestSubject = "Педагогіка";
    }

    cout << "ПРЕДМЕТ(И) З НАЙВИЩОЮ УСПІШНІСТЮ (" << maxAvg << "):" << endl;

    if (avgPhys == maxAvg) cout << "- Фізика" << endl;
    if (avgMath == maxAvg) cout << "- Математика" << endl;
    if (countProg > 0 && avgProg == maxAvg) cout << "- Програмування" << endl;
    if (countChusmet > 0 && avgChusmet == maxAvg) cout << "- Чисельні методи" << endl;
    if (countPedag > 0 && avgPedag == maxAvg) cout << "- Педагогіка" << endl;

    cout << endl;
}