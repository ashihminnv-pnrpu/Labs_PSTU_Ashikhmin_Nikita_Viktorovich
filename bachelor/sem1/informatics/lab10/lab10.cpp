#include <iostream>
using namespace std;

int main()
{
    srand(44);
    int length;
    cin >> length;
    int* arr = new (nothrow) int(length);

    for(int i{0}; i < length; i++)
    {
        arr[i] = rand() % 100;
        cout << arr[i] << " ";
    }
    cout << endl;

    int k, start, element;

    cout << "k ";
    cin >> k;
    
    cout << "start ";
    cin >> start;
    --start; // т.к. берём номер, а не индекс, по заданию

    cout << "element ";
    cin >> element;
    
    int* result = new (nothrow) int(length - k + 1);
    int m{0};

    for(int i = 0; i < length; i++)
    {
        if((i >= start) && (i < (start + k)))
        {
            continue;
        }
        result[m] = arr[i];
        m++;
    }

    result[m] = element;

    for(int i{0}; i < (length - k + 1); i++)
    {
        cout << result[i] << " ";
    }
    cout << endl;

    delete[] arr;
    delete[] result;

    return 0;
}