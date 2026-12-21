#include <iostream>
using namespace std;

struct oneDirNode
{
    int value{0};
    oneDirNode* nextElement = nullptr;
};

struct oneDirList
{
    int size{0};
    oneDirNode* first = nullptr;
};

void pushBack(oneDirList& list, int value)
{
    oneDirNode* newNode = new oneDirNode{value};
    list.size++;

    if (list.first == nullptr)
    {
        list.first = newNode;
        return;
    }

    oneDirNode* current = list.first;
    while (current->nextElement != nullptr)
    {
        current = current->nextElement;
    }
    current->nextElement = newNode;
}

void pushFront(oneDirList& list, int value)
{
    list.first = new oneDirNode{value, list.first};
    list.size++;
}

oneDirList create_OneDirList(int size)
{
    oneDirList list;
    if (size <= 0) return list;

    cout << "Введите ключи элементов списка: " << endl;
    for (int i = 0, val = 0; i < size; i++)
    {
        cin >> val;
        pushBack(list, val);
    }
    return list;
}

void removeRange(oneDirList& list, int index, int k)
{
    if (k <= 0 || index < 0 || index + k > list.size)
    {
        cout << "Некорректный номер или количество элементов для удаления" << endl;
        return;
    }

    oneDirNode* prev = nullptr;
    oneDirNode* current = list.first;
    for (int i = 0; i < index; i++)
    {
        prev = current;
        current = current->nextElement;
    }

    for (int i = 0; i < k; i++)
    {
        oneDirNode* toDelete = current;
        current = current->nextElement;
        delete toDelete;
    }

    if (prev == nullptr) list.first = current;
    else prev->nextElement = current;

    list.size -= k;
}

void insertBefore(oneDirList& list, int targetValue, int newValue)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст, вставка отменена" << endl;
        return;
    }

    oneDirNode* current = list.first;
    oneDirNode* prev = nullptr;
    while (current != nullptr && current->value != targetValue)
    {
        prev = current;
        current = current->nextElement;
    }

    if (current == nullptr)
    {
        cout << "Элемент с таким ключом не найден" << endl;
        return;
    }
    if (prev == nullptr)
    {
        pushFront(list, newValue);
        return;
    }

    prev->nextElement = new oneDirNode{newValue, current};
    list.size++;
}

void printList(const oneDirList& list)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст." << endl;
        return;
    }

    for (oneDirNode* cur = list.first; cur != nullptr; cur = cur->nextElement)
    {
        cout << cur->value << " ";
    }
    cout << "(размер: " << list.size << ")" << endl;
}

void clearList(oneDirList& list)
{
    while (list.first != nullptr)
    {
        oneDirNode* temp = list.first;
        list.first = list.first->nextElement;
        delete temp;
    }
    list.size = 0;
}

int main()
{
    int size{0}, number{0}, k{0}, target{0}, val{0};

    cout << "Введите размер однонаправленного списка: ";
    cin >> size;
    oneDirList list = create_OneDirList(size);
    cout << "Исходный список: ";
    printList(list);

    cout << "\nВведите номер начального элемента (начиная с 1) и количество K для удаления: ";
    cin >> number >> k;
    removeRange(list, number - 1, k);
    printList(list);

    cout << "\nВведите ключ элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(list, target, val);
    printList(list);

    clearList(list);
    return 0;
}
