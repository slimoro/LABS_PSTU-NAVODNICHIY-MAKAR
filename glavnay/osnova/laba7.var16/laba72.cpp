#include <iostream>
#include <cstdarg>
#include <cstdlib>
#include <ctime>
using namespace std;

int toDays(const char* s) {
    tm t = {};
    t.tm_mday = atoi(s);
    t.tm_mon = atoi(s + 3) - 1;
    t.tm_year = atoi(s + 6) + 100;
    t.tm_hour = 12;
    return mktime(&t) / 86400;
}

void days(int n, ...) {
    va_list p;
    va_start(p, n);
    int prev = toDays(va_arg(p, const char*));

    for (int i = 1; i < n; i++) {
        int next = toDays(va_arg(p, const char*));
        cout << abs(next - prev) << " дн." << endl;
        prev = next;
    }
    cout << endl;
    va_end(p);
}

int main() {
    days(3, "01.01.26", "01.03.26", "14.12.26");
    days(5, "28.02.24", "01.03.24", "31.12.24", "01.01.25", "01.01.26");
    days(8, "01.09.26", "01.10.26", "04.11.26", "31.12.26",
            "01.01.27", "23.02.27", "08.03.27", "01.05.27");
    return 0;
}
