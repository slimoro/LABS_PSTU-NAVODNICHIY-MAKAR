#include <iostream>
using namespace std;

int main() {
    const int n = 5;
    int a[n][n];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = i * n + j + 1;
            cout << a[i][j] << "\t";
        }
        cout << endl;
    }

    // обнуляем диагонали
    for (int i = 0; i < n; i++) {
        a[i][i] = 0;
        a[i][n - 1 - i] = 0;
    }

    cout << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }

    return 0;
}