#include <iostream> 

#include <cmath> 

using namespace std; 

 

// Уравнение f(x) = 0 

double f(double x) { 

    return acos(x) - sqrt(1 - 0.3 * x * x * x); 

} 

 

// Производная f'(x) (для метода Ньютона) 

double df(double x) { 

    return -1 / sqrt(1 - x * x) + 0.45 * x * x / sqrt(1 - 0.3 * x * x * x); 

} 

 

// Уравнение (для метода итераций) 

double phi(double x) { 

    return cos(sqrt(1 - 0.3 * x * x * x)); 

} 

 

int main() { 

    setlocale(LC_ALL, "Russian"); 

    cout.setf(ios::fixed); 

    cout.precision(6); 

 

    // 2. Максимальный элемент на нечетных местах 

    int n; 

    double a[100]; 

 

    cout << "Введите количество элементов: "; 

    cin >> n; 

 

    if (n <= 0 || n > 100) { 

        cout << "Ошибка размера массива!"; 

    } 

    else { 

        cout << "Введите элементы массива:\n"; 

        for (int i = 0; i < n; i++) 

            cin >> a[i]; 

 

        double max = a[0]; 

        for (int i = 2; i < n; i += 2) 

            if (a[i] > max) max = a[i]; 

 

        cout << "Максимальный элемент: " << max << endl; 

 

        // 3. Количество отрицательных элементов 

        int count = 0; 

        for (int i = 0; i < n; i++) 

            if (a[i] < 0) count++; 

 

        cout << "Отрицательных элементов: " << count << endl; 

 

        double eps = 0.0001; 

        int k; 

 

        // 4. Метод итераций 

        cout << "\nМетод итераций:\n"; 

        double x0 = 0, x1; 

        k = 0; 

        while (true) { 

            x1 = phi(x0); 

            k++; 

            cout << "Шаг " << k << ": x0 = " << x0 << ", x1 = " << x1 

                 << ", |x1 - x0| = " << fabs(x1 - x0) << endl; 

 

            if (fabs(x1 - x0) < eps) break; 

            x0 = x1; 

        } 

        cout << "Корень уравнения: " << x1 << endl; 

 

        // 5. Метод Ньютона 

        cout << "\nМетод Ньютона:\n"; 

        x0 = 0.7; 

        k = 0; 

        while (true) { 

            x1 = x0 - f(x0) / df(x0); 

            k++; 

            cout << "Шаг " << k << ": x0 = " << x0 << ", f(x0) = " << f(x0) 

                 << ", f'(x0) = " << df(x0) << ", x1 = " << x1 << endl; 

 

            if (fabs(x1 - x0) < eps) break; 

            x0 = x1; 

        } 

        cout << "Корень уравнения: " << x1 << endl; 

 

        // 6. Метод половинного деления 

        cout << "\nМетод половинного деления:\n"; 

        double left = 0, right = 1, mid; 

        k = 0; 

        while (right - left > eps) { 

            mid = (left + right) / 2; 

            k++; 

            cout << "Шаг " << k << ": [" << left << "; " << right << "], mid = " << mid 

                 << ", f(mid) = " << f(mid) << endl; 

 

            if (f(left) * f(mid) <= 0) 

                right = mid; 

            else 

                left = mid; 

        } 

        mid = (left + right) / 2; 

        cout << "Корень уравнения: " << mid << endl; 

 

        cout << "\nТочное значение: 0.5629" << endl; 

    } 
    return 0; 
} 