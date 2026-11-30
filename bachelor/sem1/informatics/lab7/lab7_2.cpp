#include <iostream>
#include <cstdarg>
using namespace std;

int sum(int kolvo, ...)
{
    va_list args;
    va_start(args, kolvo);

    int S{0};
    int x1;
    int x2;
    
    x2 = va_arg(args, int);
    for(int i = 1; i < kolvo; i++)
    {
        x1 = x2;
        x2 = va_arg(args, int);
        S += x1*x2;

    }

    va_end(args);
    return S;
}

int main()
{
    cout << "With 1, 1, 1, 1, 1: " << sum(5, 1, 1, 1, 1, 1) << endl;
    cout << "With 1, 2, 3, 4, 5, 6, 7, 8, 9, 10: " << sum(10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10) << endl;
    cout << "With 1, 11, 111, 2, 22, 222, 3, 33, 333, 4, 44, 444: " << sum(12, 1, 11, 111, 2, 22, 222, 3, 33, 333, 4, 44, 444) << endl;
}