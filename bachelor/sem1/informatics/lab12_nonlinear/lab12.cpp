#include <cmath>
#include <print>
using namespace std;

// Вариант 25: x - 2 + sin(1/x) = 0


// y(x)
double y(double x)
{
    return x - 2.0 + sin(1.0 / x);
}


// y'(x)
double yDerivative(double x)
{
    return 1.0 - cos(1.0 / x) / (x * x);
}


// y''(x)
double ySecondDerivative(double x)
{
    return (2.0 * x * cos(1.0 / x) - sin(1.0 / x)) / (x * x * x * x);
}


// Если заданная точность достигнута, возвращает 1, иначе 0
int checkEpsilon(double a, double b, double epsilon)
{
    double delta = abs(a - b);
    return epsilon >= delta;
}


void halfDiv(double a, double b, double epsilon)
{
    println("1. Метод половинного деления");
    while (!checkEpsilon(a, b, epsilon))
    {
        double c = (a + b) / 2.0;
        if(y(a)*y(c) < 0)
        {
            b = c;
            print("Берём левый отрезок  | ");
        }
        else
        {
            a = c;
            print("Берём правый отрезок | ");
        }
        println("a = {0:.20f}, b = {1:.20f}", a, b);
    }

    return;
}


void methodNewton(double a, double b, double epsilon)
{
    println("\n 2. Метод Ньютона");
    double xCurrent, xPrevious;
    
    // 
    if (y(a) * ySecondDerivative(a) > 0)
    {
        xCurrent = a;
    }
    else
    {
        xCurrent = b;
    }
    
    do
    {
        xPrevious = xCurrent;
        xCurrent = xPrevious - (y(xPrevious) / yDerivative(xPrevious));
        println("x = {:.20f}", xCurrent);
    } while(!checkEpsilon(xCurrent, xPrevious, epsilon));

    return;
}


// Преобразованная функция phi(x) = (x + 2)^(1/3)
double phi(double x) {
    return 2.0 - sin(1/x);
}


void iterationMethod(double a, double b, double epsilon)
{
    println("\n 3. Метод Итераций");
    double xPrevious = 0.0;
    double xCurrent = (a + b) / 2.0;

    do
    {
        xPrevious = xCurrent;
        xCurrent = phi(xPrevious);
        println("x = {:.20f}", xCurrent);
    } while (!checkEpsilon(xCurrent, xPrevious, epsilon));

    return;
}


int main()
{
    double a{1}; // начало заданного отрезка
    double b{2}; // конец заданного отрезка
    double epsilon{0.000001}; // 10^-6
    double checkValue{1.3077}; // Точное значение


    halfDiv(a, b, epsilon);
    println("Check value = {}", checkValue);

    methodNewton(a, b, epsilon);
    println("Check value = {}", checkValue);

    iterationMethod(a, b, epsilon);
    println("Check value = {}", checkValue);

    return 0;
}