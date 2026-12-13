#include <iostream>
using namespace std;

// а) часы и минуты -> минуты
int convert(int h, int m) {
    return h * 60 + m;
}

// б) минуты -> часы и минуты
void convert(int total) {
    cout << total << " мин = " << total / 60 << " ч "
         << total % 60 << " мин" << endl;
}

int main() {
    int h, m, t;

    cout << "Введите часы и минуты: ";
    cin >> h >> m;
    cout << h << " ч " << m << " мин = " << convert(h, m) << " мин" << endl;

    cout << "Введите минуты: ";
    cin >> t;
    convert(t);

    return 0;
}