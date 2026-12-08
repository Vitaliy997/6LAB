#include "MinArray.h"
#include "TextFileEditor.h"
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Невеликий клас для демонстрації шаблонної функції з класовим типом:
// достатньо перевантажити operator<
class Time {
    int hours, minutes;
public:
    Time(int h = 0, int m = 0) : hours(h), minutes(m) {}
    bool operator<(const Time& o) const {
        return hours < o.hours || (hours == o.hours && minutes < o.minutes);
    }
    friend ostream& operator<<(ostream& out, const Time& t) {
        return out << (t.hours < 10 ? "0" : "") << t.hours << ':'
            << (t.minutes < 10 ? "0" : "") << t.minutes;
    }
};

// Виведення вмісту файлу з нумерацією рядків (звичайний ifstream)
void showFile(const string& name, const string& title) {
    cout << title << endl;
    ifstream in(name.c_str());
    if (!in.is_open()) { cout << "  (файл відкрити неможливо)\n"; return; }
    string line;
    int n = 0;
    while (getline(in, line)) cout << "  " << ++n << ": " << line << endl;
}

template <typename T>
void testMin(const char* label, const T* arr, int size) {
    cout << label << ": ";
    printArray(arr, size);
    cout << "  ->  мінімум = " << minElement(arr, size)
        << " (індекс " << indexOfMin(arr, size) << ")" << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    cout << "=== ЗАВДАННЯ 1. Шаблонна функція minElement ===\n";
    cout << "\n--- Комплект 1 ---\n";
    int    a1[] = { 12, -5, 7, 0, 33, -18, 4 };
    double d1[] = { 3.14, 2.71, 1.41, 1.73 };
    testMin("int   ", a1, 7);
    testMin("double", d1, 4);

    cout << "\n--- Комплект 2 ---\n";
    int    a2[] = { 100, 250, 99, 101 };
    double d2[] = { -0.5, -0.25, -0.75 };
    char   c2[] = { 'q', 'b', 'z', 'm' };
    string s2[] = { "pear", "apple", "orange" };
    Time   t2[] = { Time(14, 30), Time(9, 5), Time(18, 45), Time(9, 0) };
    testMin("int   ", a2, 4);
    testMin("double", d2, 3);
    testMin("char  ", c2, 4);
    testMin("string", s2, 3);
    testMin("Time  ", t2, 4);

    cout << "\n--- Спеціалізація для const char* ---\n";
    const char* const words[] = { "pear", "apple", "orange", "banana" };
    testMin("const char*", words, 4);

    cout << "\n--- Некоректні дані ---\n";
    try { minElement(a1, 0); }
    catch (const invalid_argument& e) { cout << "[invalid_argument] " << e.what() << endl; }
    try { minElement<int>(nullptr, 5); }
    catch (const invalid_argument& e) { cout << "[invalid_argument] " << e.what() << endl; }

    cout << "\n=== ЗАВДАННЯ 2. Шаблонний клас TextFileEditor ===\n";

    cout << "\n--- Комплект 1: TextFileEditor<string> ---\n";
    TextFileEditor<string> ed1("text1.txt");
    ed1.create("The quick brown fox jumps over the lazy dog.\n"
        "Hello world!\n"
        "Templates are useful.\n");
    showFile(ed1.getFileName(), "Початковий файл text1.txt (рядків: 3):");
    cout << "Видалення \"quick \" з позиції 5 у файлі: "
        << (ed1.removeAt(5, "quick ") ? "виконано" : "не виконано") << endl;
    cout << "Видалення \"world\" з рядка 2, позиції 7: "
        << (ed1.removeInLine(2, 7, "world") ? "виконано" : "не виконано") << endl;
    cout << "Видалення \"Templates \" з рядка 3, позиції 1: "
        << (ed1.removeInLine(3, 1, "Templates ") ? "виконано" : "не виконано") << endl;
    cout << "Спроба видалити \"xyz\" з позиції 1: "
        << (ed1.removeAt(1, "xyz") ? "виконано" : "не виконано (там інший текст)") << endl;
    showFile(ed1.getFileName(), "Результат:");

    cout << "\n--- Комплект 2: TextFileEditor<wstring> ---\n";
    TextFileEditor<wstring> ed2("text2.txt");
    ed2.create(L"Alpha Beta Gamma\nDelta Epsilon\n");
    showFile(ed2.getFileName(), "Початковий файл text2.txt (рядків: 2):");
    cout << "Видалення \"Beta \" з позиції 7 у файлі: "
        << (ed2.removeAt(7, L"Beta ") ? "виконано" : "не виконано") << endl;
    cout << "Видалення \"Delta \" з рядка 2, позиції 1: "
        << (ed2.removeInLine(2, 1, L"Delta ") ? "виконано" : "не виконано") << endl;
    showFile(ed2.getFileName(), "Результат:");

    cout << "\n--- Статичні лічильники (окремі для кожного екземпляра шаблону) ---\n";
    cout << "TextFileEditor<string>::removalCount  = " << TextFileEditor<string>::removalCount << endl;
    cout << "TextFileEditor<wstring>::removalCount = " << TextFileEditor<wstring>::removalCount << endl;

    cout << "\n--- Виняткові ситуації ---\n";
    try { ed1.removeAt(1000, "a"); }
    catch (const out_of_range& e) { cout << "[out_of_range] " << e.what() << endl; }
    try { ed1.removeAt(0, "a"); }
    catch (const out_of_range& e) { cout << "[out_of_range] " << e.what() << endl; }
    try { ed1.removeInLine(9, 1, "a"); }
    catch (const out_of_range& e) { cout << "[out_of_range] " << e.what() << endl; }
    try { ed1.removeAt(1, ""); }
    catch (const invalid_argument& e) { cout << "[invalid_argument] " << e.what() << endl; }
    try {
        TextFileEditor<string> missing("no_such_file.txt");
        missing.removeAt(1, "a");
    }
    catch (const runtime_error& e) { cout << "[runtime_error] " << e.what() << endl; }

    return 0;
}
