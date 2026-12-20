
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;
 
#include <windows.h>

void create() {
    SetConsoleCP(CP_UTF8);       // Устанавливаем кодировку ввода
    SetConsoleOutputCP(CP_UTF8); // Устанавливаем кодировку вывода
    setlocale(LC_ALL, "Russian"); // Эта строка теперь не обязательна, но можно оставить
    ofstream f("F1.txt");
    f << "Алексей сел в автобус" << endl;
    f << "Антон купил свежий ананас" << endl;
    f << "Борис пошел в лес" << endl;
    f << "Анна читает книгу" << endl;
    f << "Андрей открыл новый класс" << endl;
    f << "Вечером был сильный мороз" << endl;
    f << "Артем учит английский" << endl;
    f << "Алиса нарисовала компас" << endl;
    f << "Сегодня хорошая погода" << endl;
    f << "Аня выиграла приз" << endl;
}
 
bool check(string s) {
    string first = "А";
    string last = "с";
    return s.find(first) == 0 && s.rfind(last) == s.size() - last.size();
}
 
void copyLines(int n1, int n2) {
    ifstream f1("F1.txt");
    ofstream f2("F2.txt");
    string s;
    int i = 1;
    while (getline(f1, s)) {
        if (i > n1 && i < n2 && check(s))
            f2 << s << endl;
        i++;
    }
}
 
void print(string name) {
    ifstream f(name);
    if (!f)
        cout << "Ошибка открытия файла" << endl;
    string s;
    cout << name << ":" << endl;
    while (getline(f, s))
        cout << s << endl;
}
 
int countWords() {
    ifstream f("F2.txt");
    string s, word;
    getline(f, s);
    stringstream line(s);
    int k = 0;
    while (line >> word)
        k++;
    return k;
}
 
int main() {
    int n1, n2;
    create();
    print("F1.txt");
    cout << "Введите N1 и N2: ";
    cin >> n1 >> n2;
    copyLines(n1, n2);
    print("F2.txt");
    cout << "Слов в первой строке F2: " << countWords() << endl;
}
 