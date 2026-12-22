#include <iostream>
using namespace std;


void deleteByKey(int*& arr, int& n, int key) {
    int pos = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        cout << "Элемент " << key << " не найден." << endl;
        return;
    }
    int* temp = new int[n - 1];
    for (int i = 0, j = 0; i < n; i++) {
        if (i != pos) temp[j++] = arr[i];
    }
    delete[] arr;
    arr = temp;
    n--;
}

void deleteByKey(double*& arr, int& n, double key) {
    int pos = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        cout << "Элемент " << key << " не найден." << endl;
        return;
    }
    double* temp = new double[n - 1];
    for (int i = 0, j = 0; i < n; i++) {
        if (i != pos) temp[j++] = arr[i];
    }
    delete[] arr;
    arr = temp;
    n--;
}

void deleteByKey(char*& arr, int& n, char key) {
    int pos = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        cout << "Элемент '" << key << "' не найден." << endl;
        return;
    }
    char* temp = new char[n - 1];
    for (int i = 0, j = 0; i < n; i++) {
        if (i != pos) temp[j++] = arr[i];
    }
    delete[] arr;
    arr = temp;
    n--;
}


template <class T>
void deleteByKeyTemplate(T*& arr, int& n, T key) {
    int pos = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        cout << "Элемент '" << key << "' не найден." << endl;
        return;
    }
    T* temp = new T[n - 1];
    for (int i = 0, j = 0; i < n; i++) {
        if (i != pos) temp[j++] = arr[i];
    }
    delete[] arr;
    arr = temp;
    n--;
}

template <class T>
void printArray(T* arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    cout << "=== Перегруженные функции ===" << endl;

    int n1 = 5;
    int* arrInt = new int[n1]{10, 20, 30, 40, 50};
    cout << "int до удаления (ключ 30): "; printArray(arrInt, n1);
    deleteByKey(arrInt, n1, 30);
    cout << "int после удаления:        "; printArray(arrInt, n1);

    int n2 = 4;
    double* arrDouble = new double[n2]{1.1, 2.2, 3.3, 4.4};
    cout << "\ndouble до удаления (ключ 2.2): "; printArray(arrDouble, n2);
    deleteByKey(arrDouble, n2, 2.2);
    cout << "double после удаления:         "; printArray(arrDouble, n2);

    int n3 = 5;
    char* arrChar = new char[n3]{'a', 'b', 'c', 'd', 'e'};
    cout << "\nchar до удаления (ключ 'd'): "; printArray(arrChar, n3);
    deleteByKey(arrChar, n3, 'd');
    cout << "char после удаления:         "; printArray(arrChar, n3);

    // --- Демонстрация шаблона функций ---
    cout << "\n=== ШАБЛОН ФУНКЦИИ ===" << endl;

    cout << "int (удаляем 10):    ";
    deleteByKeyTemplate(arrInt, n1, 10);
    printArray(arrInt, n1);

    cout << "double (удаляем 4.4): ";
    deleteByKeyTemplate(arrDouble, n2, 4.4);
    printArray(arrDouble, n2);

    cout << "char (удаляем 'a'):   ";
    deleteByKeyTemplate(arrChar, n3, 'a');
    printArray(arrChar, n3);

    delete[] arrInt;
    delete[] arrDouble;
    delete[] arrChar;

    return 0;
}
