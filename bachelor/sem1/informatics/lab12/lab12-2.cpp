#include <iostream>
#include <cstdarg>

using namespace std;

int maxEvenPosition(int k, ...) {
    if (k < 2) {
        cout << "Ошибка: недостаточно параметров на четных местах!" << endl;
        return 0;
    }

    va_list args;
    va_start(args, k);

    int maxVal = 0;
    bool firstEvenFound = false;

    for (int i = 1; i <= k; i++) {
        int val = va_arg(args, int);
        if (i % 2 == 0) {
            if (!firstEvenFound || val > maxVal) {
                maxVal = val;
                firstEvenFound = true;
            }
        }
    }

    va_end(args);
    return maxVal;
}

int main()
{
    cout << "Вызов 1 (4 элемента: 10, 25, 5, 18). Макс. на четных местах = "
         << maxEvenPosition(4, 10, 25, 5, 18) << endl;

    cout << "Вызов 2 (6 элементов: -5, -10, 100, -2, 50, -7). Макс. на четных местах = "
         << maxEvenPosition(6, -5, -10, 100, -2, 50, -7) << endl;

    cout << "Вызов 3 (3 элемента: 99, 42, 88). Макс. на четных местах = "
         << maxEvenPosition(3, 99, 42, 88) << endl;

    return 0;
}
