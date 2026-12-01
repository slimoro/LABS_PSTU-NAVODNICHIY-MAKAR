#include <iostream>
#include <climits>
using namespace std;

bool check(int** a, int n) {
    int prev = INT_MIN;

    for (int j = n - 1; j >= 0; j--) {
        int best = INT_MAX;

        for (int i = 0; i < n; i++)
            if (a[i][j] > prev && a[i][j] < best)
                best = a[i][j];

        if (best == INT_MAX)
            return false;

        prev = best;
    }
    return true;
}

int main() {
    int n;
    cout<<"Введите кол-во столбцов: ";
    cin >> n;

    int** a = new int*[n];
    for (int i = 0; i < n; i++) {
        a[i] = new int[n];
        for (int j = 0; j < n; j++)
            cin >> a[i][j];
    }

    if (check(a, n)) cout << "МОЖНО";
    else cout << "НЕЛЬЗЯ";

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}