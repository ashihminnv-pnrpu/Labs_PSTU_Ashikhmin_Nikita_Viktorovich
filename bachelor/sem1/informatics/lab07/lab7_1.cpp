#include <iostream>
#include <complex>
using namespace std;

int multiply(int a, int b)
{
    return a*b;
}

complex<int> multiply(complex<int> a, complex<int> b)
{
    return a * b;
}

int main()
{
    int int_a = 5;
    int int_b = 10;
    complex<int> complex_a(3, 1);
    complex<int> complex_b(0, -1);
    cout << "5 * 5 = " << multiply(int_a, int_b) << endl;
    complex<int> result_complex = multiply(complex_a, complex_b);
    cout <<  "(3 + i) * (-i) = " << result_complex.real() << " " << result_complex.imag() << "i" << endl;
}