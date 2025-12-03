// Впорядкування та бінарний пошук у бінарному файлі
//Умова завдання:
//Рівень А). Сформувати файл структур, що містять інформацію про: прізвище студента, курс, спеціальність (для представлення спеціальності використовувати переліки, а для представлення курсу – цілі числа) та оцінки з фізики, математики, інформатики.
//Сформований файл вивести на екран у вигляді таблиці, кожний рядок якої містить: 
// Рівень А) – сім клітинок: (1) – порядковий номер студента у групі, (2) – прізвище, (3) – курс, (4) – спеціальність, оцінки з (5) – фізики, (6) – математики, (7) – інформатики;
//Варіант 16. 
//1. Програма має дати користувачеві можливість фізично впорядкувати файл в першу чергу – за значенням середнього балу, в другу чергу (для однакових середніх балів) – за значенням оцінки з третього предмету, в останню чергу (для однакових середніх балів і оцінок з третього предмету) – за прізвищем за спаданням – в зворотному до алфавітного порядку. 
//2. Програма має будувати індексний файл, який забезпечує таке індексне впорядкування: в першу чергу – за значенням середнього балу, в другу чергу (для однакових середніх балів) – за значенням оцінки з третього предмету, в останню чергу (для однакових середніх балів і оцінок з третього предмету) – за прізвищем. 
//3. За допомогою бінарного пошуку визначити, чи навчається студент із вказаним користувачем прізвищем та з вказаним середнім балом і вказаною оцінкою з третього предмету.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <Windows.h>
using namespace std;

enum Spec { KN, ME, FI };
string specStr[] = { "Physics", "Mathematics", "Informatics" };

struct Student
{
    char prizv[20];
    int kurs;
    Spec spec;
    int fiz;
    int math;
    int inf;

    double avg() const {
        return (fiz + math + inf) / 3.0;
    }

    int third() const {
        return inf;   // третій предмет — інформатика
    }
};

// ==== ПРОТОТИПИ ====
void CreateBIN(const char* fname);
void PrintBIN(const char* fname);
void SortBIN(const char* fname);
void CreateIndexBIN(const char* fname, const char* idxname);
void PrintIndexBIN(const char* fname, const char* idxname);
int BinSearchBIN(const char* fname, const char* idxname, string prizv, double avg, int third);

// ==== ГОЛОВНА ПРОГРАМА ====
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* fname = "students.dat";
    const char* idxname = "index.dat";

    int menuItem;
    do {
        cout << "\nМеню:\n";
        cout << "1 -Create binar file\n";
        cout << "2 - Put out file\n";
        cout << "3 -Physical order of file\n";
        cout << "4 - Create index file\n";
        cout << "5 - Put out index file\n";
        cout << "6 - Binar search\n";
        cout << "0 - Exit\nYour choice: ";
        cin >> menuItem;

        switch (menuItem)
        {
        case 1:
            CreateBIN(fname);
            break;

        case 2:
            PrintBIN(fname);
            break;

        case 3:
            SortBIN(fname);
            cout << "File sorted.\n";
            break;

        case 4:
            CreateIndexBIN(fname, idxname);
            cout << "Index created.\n";
            break;

        case 5:
            PrintIndexBIN(fname, idxname);
            break;

        case 6:
        {
            string prizv;
            double avg;
            int third;

            cin.get();
            cin.sync();
            cout << "Put prizv: ";
            getline(cin, prizv);

            cout << "Average score: ";
            cin >> avg;

            cout << "Score from physics: ";
            cin >> third;

            int pos = BinSearchBIN(fname, idxname, prizv, avg, third);
            if (pos >= 0)
                cout << "Student found at position " << pos + 1 << endl;
            else
                cout << "Not found.\n";

            break;
        }
        case 0: break;

        default:
            cout << "Wrong choice!\n";
        }

    } while (menuItem != 0);

    return 0;
}


// ====================== CREATE =========================
void CreateBIN(const char* fname)
{
    ofstream f(fname, ios::binary);
    int N;
    cout << "Amount of students: ";
    cin >> N;

    Student s;
    int spec;

    for (int i = 0; i < N; i++)
    {
        cin.get();
        cin.sync();

        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Surname: ";
        string pr;
        getline(cin, pr);
        strcpy_s(s.prizv, pr.c_str());

        cout << "Curse: ";
        cin >> s.kurs;

        cout << "Specialty (0-KN, 1-ME, 2-FI): ";
        cin >> spec;
        s.spec = (Spec)spec;

        cout << "Score from physics: ";
        cin >> s.fiz;

        cout << "Score from mathematics: ";
        cin >> s.math;

        cout << "Score from informatics: ";
        cin >> s.inf;

        f.write((char*)&s, sizeof(Student));
    }

    f.close();
}


// ====================== PRINT =========================
void PrintBIN(const char* fname)
{
    ifstream f(fname, ios::binary);
    Student s;
    int i = 0;

    cout << "\n========================================================================\n";
    cout << "| № | Surname                  | Curse | Spec.            | Phys | Math | Inf | Avg.s |\n";
    cout << "------------------------------------------------------------------------\n";

    while (f.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(2) << ++i << " "
            << "| " << setw(16) << left << s.prizv
            << "| " << setw(4) << s.kurs << " "
            << "| " << setw(17) << left << specStr[s.spec]
            << "| " << setw(4) << s.fiz
            << "| " << setw(4) << s.math
            << "| " << setw(4) << s.inf
            << " | " << setw(5) << fixed << setprecision(2) << s.avg() << endl;
    }

    cout << "========================================================================\n";
}


// ====================== SORT FILE =========================
void SortBIN(const char* fname)
{
    ifstream f(fname, ios::binary);
    f.seekg(0, ios::end);
    int N = f.tellg() / sizeof(Student);
    f.seekg(0);

    Student* a = new Student[N];
    for (int i = 0; i < N; i++)
        f.read((char*)&a[i], sizeof(Student));
    f.close();

    // --- bubble sort (як у твоєму прикладі)
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (
                (a[j].avg() < a[j + 1].avg()) ||
                (a[j].avg() == a[j + 1].avg() && a[j].third() < a[j + 1].third()) ||
                (a[j].avg() == a[j + 1].avg() && a[j].third() == a[j + 1].third() &&
                    strcmp(a[j].prizv, a[j + 1].prizv) < 0)
                )
                swap(a[j], a[j + 1]);

    ofstream g(fname, ios::binary);
    for (int i = 0; i < N; i++)
        g.write((char*)&a[i], sizeof(Student));

    g.close();
    delete[] a;
}


// ====================== INDEX STRUCT =========================
struct IndexRec {
    int pos;
    Student s;
};


// ====================== CREATE INDEX =========================
void CreateIndexBIN(const char* fname, const char* idxname)
{
    ifstream f(fname, ios::binary);
    f.seekg(0, ios::end);
    int N = f.tellg() / sizeof(Student);
    f.seekg(0);

    IndexRec* idx = new IndexRec[N];

    for (int i = 0; i < N; i++)
    {
        idx[i].pos = i;
        f.read((char*)&idx[i].s, sizeof(Student));
    }
    f.close();

    // insertion sort (аналог як у тебе)
    for (int i = 1; i < N; i++)
    {
        IndexRec x = idx[i];
        int j = i - 1;

        while (j >= 0 &&
            (
                (idx[j].s.avg() < x.s.avg()) ||
                (idx[j].s.avg() == x.s.avg() && idx[j].s.third() < x.s.third()) ||
                (idx[j].s.avg() == x.s.avg() && idx[j].s.third() == x.s.third()
                    && strcmp(idx[j].s.prizv, x.s.prizv) < 0)
                )
            )
        {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = x;
    }

    ofstream g(idxname, ios::binary);
    for (int i = 0; i < N; i++)
        g.write((char*)&idx[i], sizeof(IndexRec));

    g.close();
    delete[] idx;
}


// ====================== PRINT INDEX SORTED =========================
void PrintIndexBIN(const char* fname, const char* idxname)
{
    ifstream f(idxname, ios::binary);
    IndexRec x;

    cout << "\n=== Вивід у ІНДЕКСНОМУ порядку ===\n";

    int k = 1;
    while (f.read((char*)&x, sizeof(IndexRec)))
    {
        cout << k++ << ") "
            << x.s.prizv << "  сер.б = " << x.s.avg()
            << " інф = " << x.s.inf << endl;
    }
}


// ====================== BINARY SEARCH =========================
int BinSearchBIN(const char* fname, const char* idxname,
    string prizv, double avg, int third)
{
    ifstream fidx(idxname, ios::binary);

    fidx.seekg(0, ios::end);
    int N = fidx.tellg() / sizeof(IndexRec);
    fidx.seekg(0);

    int L = 0, R = N - 1;

    while (L <= R)
    {
        int m = (L + R) / 2;

        fidx.seekg(m * sizeof(IndexRec));
        IndexRec x;
        fidx.read((char*)&x, sizeof(IndexRec));

        double a = x.s.avg();
        int t = x.s.third();
        string pr = x.s.prizv;

        if (pr == prizv && abs(a - avg) < 1e-9 && t == third)
            return x.pos;

        if ((a < avg) ||
            (a == avg && t < third) ||
            (a == avg && t == third && pr < prizv))
            L = m + 1;
        else
            R = m - 1;
    }

    return -1;
}
