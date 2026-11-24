#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Размер массива: ";
    cin >> n;

    int* a = new int[n];
    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Уменьшение
    int m;
    cout << "Новый размер (меньше): ";
    cin >> m;

    int* b = new int[m];
    for (int i = 0; i < m; i++)
        b[i] = a[i];
    delete[] a;
    a = b;
    n = m;

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;

    // Увеличение
    cout << "Новый размер (больше): ";
    cin >> m;

    b = new int[m];
    for (int i = 0; i < n; i++)
        b[i] = a[i];
    for (int i = n; i < m; i++)
        cin >> b[i];
    delete[] a;
    a = b;
    n = m;

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;

    delete[] a;
    return 0;
}