/*Задача 11
Створити класс Emploee.
Клас повинен містити поле типу int для збереження номеру працівника і поле типу double для збереження його заробітної плати.
Розробити класс, який дозволить ввести кількість працівників та відобразити інформацію про них.
Написати класс який продемонструє дані можливості.
*/

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

using namespace std;

struct Employee {
    int id = 0;
    double salary = 0.0;
    void read() {
        wcout << L"Номер працівника: ";
        wcin >> id;
        wcout << L"Заробітна плата: ";
        wcin >> salary;
    }
    void print() const {
        wcout << L"ID=" << id << L", Зарплата=" << fixed << setprecision(2) << salary << L" UAH";
    }
};

class Employees {
    Employee* a = nullptr;
    int n = 0;
public:
    ~Employees() { delete[] a; }
    void input() {
        wcout << L"Кількість працівників: ";
        int m;
        if (!(wcin >> m) || m < 0) { n = 0; return; }
        delete[] a; n = m; a = (n > 0) ? new Employee[n] : nullptr;
        for (int i = 0; i < n; ++i) {
            wcout << L"\nПрацівник " << i + 1 << L"\n";
            a[i].read();
        }
    }
    void show() const {
        wcout << L"\nСписок працівників:\n";
        if (n == 0) { wcout << L"(порожньо)\n"; return; }
        wcout.setf(std::ios::fixed);
        wcout << setprecision(2);
        for (int i = 0; i < n; ++i) {
            wcout << i + 1 << L") ";
            a[i].print();
            wcout << L"\n";
        }
    }
};

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
#endif
    ios::sync_with_stdio(false);
    wcin.tie(nullptr);

    Employees book;
    book.input();
    book.show();

    wcout << L"\nНатисніть Enter, щоб вийти...";
    wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
    wcin.get();
    return 0;
}
