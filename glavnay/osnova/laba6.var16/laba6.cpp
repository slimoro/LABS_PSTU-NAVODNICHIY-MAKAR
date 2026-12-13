#include <iostream>
#include <cstring>
using namespace std;

int main() {
    char s[256];
    char* words[128];
    int n = 0;

    cout << "Введите строку с точкой в конце:" << endl;
    cin.getline(s, 256);

    for (char* p = strtok(s, " ."); p != NULL; p = strtok(NULL, " ."))
        words[n++] = p;

    int best = 0, num = 0;
    for (int i = 0; i < n; i++) {
        int k = 0;
        for (int j = 0; j < n; j++)
            if (strcmp(words[i], words[j]) == 0)
                k++;
        if (k > best) {
            best = k;
            num = i;
        }
    }

    if (n == 0)
        cout << "В строке нет слов";
    else
        cout << "Чаще всего: " << words[num] << " (раз: " << best << ")";

    return 0;
}