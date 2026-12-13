#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct Owner {
    char fam[40], name[40], otch[40], car[16], phone[16], pass[16];
};

Owner a[100];
int n;

Owner input() {
    Owner x;
    cout << "ФИО, номер авто, телефон, техпаспорт: ";
    cin >> x.fam >> x.name >> x.otch >> x.car >> x.phone >> x.pass;
    return x;
}

void save() {
    ofstream f("data.bin", ios::binary);
    if (!f) cout << "Ошибка открытия файла" << endl;
    for (int i = 0; i < n; i++)
        f.write((char*)&a[i], sizeof(Owner));
}

void print() {
    ifstream f("data.bin", ios::binary);
    if (!f) cout << "Ошибка открытия файла" << endl;
    Owner x;
    int i = 1;
    while (f.read((char*)&x, sizeof(Owner))) {
        cout << i << ". " << x.fam << " " << x.name << " " << x.otch << " ";
        cout << x.car << " " << x.phone << " " << x.pass << endl;
        i++;
    }
}

int find(char fam[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].fam, fam) == 0)
            return i;
    return -1;
}

void del(int num) {
    if (num < 1 || num > n) {
        cout << "Нет такого номера" << endl;
        return;
    }
    for (int i = num - 1; i < n - 1; i++)
        a[i] = a[i + 1];
    n--;
}

void insert(int k) {
    for (int i = n - 1; i >= k; i--)
        a[i + 2] = a[i];
    a[k] = input();
    a[k + 1] = input();
    n = n + 2;
}

int main() {
    int num;
    char fam[40];

    cout << "Количество записей: ";
    cin >> n;
    for (int i = 0; i < n; i++)
        a[i] = input();
    save();
    print();

    cout << "Номер для удаления: ";
    cin >> num;
    del(num);
    save();
    print();

    cout << "Фамилия, перед которой добавить: ";
    cin >> fam;
    int k = find(fam);
    if (k == -1)
        cout << "Фамилия не найдена" << endl;
    else
        insert(k);
    save();
    print();
}