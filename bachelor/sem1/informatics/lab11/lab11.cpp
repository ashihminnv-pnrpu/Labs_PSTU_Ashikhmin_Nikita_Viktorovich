#include <iostream>
using namespace std;

struct oneDirNode
{
    int value{0};
    oneDirNode* nextElement = nullptr;
};

struct twoDirsNode
{
    int value{0};
    twoDirsNode* prevElement = nullptr;
    twoDirsNode* nextElement = nullptr;
};

struct oneDirList
{
    int size{0};
    oneDirNode* first = nullptr;
};

struct twoDirsList
{
    int size{0};
    twoDirsNode* first = nullptr;
    twoDirsNode* last = nullptr;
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

void pushBack(twoDirsList& list, int value)
{
    twoDirsNode* newNode = new twoDirsNode{value};
    list.size++;

    if (list.first == nullptr)
    {
        list.first = list.last = newNode;
        return;
    }

    newNode->prevElement = list.last;
    list.last->nextElement = newNode;
    list.last = newNode;
}

void pushFront(oneDirList& list, int value)
{
    list.first = new oneDirNode{value, list.first};
    list.size++;
}

void pushFront(twoDirsList& list, int value)
{
    twoDirsNode* newNode = new twoDirsNode{value, nullptr, list.first};
    if (list.first != nullptr)
    {
        list.first->prevElement = newNode;
    }
    else
    {
        list.last = newNode;
    }
    list.first = newNode;
    list.size++;
}

oneDirList create_OneDirList(int size)
{
    oneDirList list;
    if (size <= 0) return list;

    cout << "Введите значения нового однонаправленного списка: " << endl;
    for (int i = 0, val = 0; i < size; i++)
    {
        cin >> val;
        pushBack(list, val);
    }
    return list;
}

twoDirsList create_twoDirsList(int size)
{
    twoDirsList list;
    if (size <= 0) return list;

    cout << "Введите значения нового двунаправленного списка: " << endl;
    for (int i = 0, val = 0; i < size; i++)
    {
        cin >> val;
        pushBack(list, val);
    }
    return list;
}

void insertAt(oneDirList& list, int index, int value)
{
    if (index < 0) index += list.size;

    if (index < 0 || index > list.size)
    {
        cout << "Индекс отрицательный, либо превышает размерность листа, вставка отменена" << endl;
        return;
    }
    if (index == 0)
    {
        pushFront(list, value);
        return;
    }

    oneDirNode* current = list.first;
    for (int i = 0; i < index - 1; i++)
    {
        current = current->nextElement;
    }

    current->nextElement = new oneDirNode{value, current->nextElement};
    list.size++;
}

void insertAt(twoDirsList& list, int index, int value)
{
    if (index < 0) index += list.size;

    if (index < 0 || index > list.size)
    {
        cout << "Индекс превышает размерность листа, вставка отменена" << endl;
        return;
    }
    if (index == 0)
    {
        pushFront(list, value);
        return;
    }
    if (index == list.size)
    {
        pushBack(list, value);
        return;
    }

    twoDirsNode* current = list.first;
    for (int i = 0; i < index - 1; i++)
    {
        current = current->nextElement;
    }

    twoDirsNode* newNode = new twoDirsNode{value, current, current->nextElement};
    current->nextElement->prevElement = newNode;
    current->nextElement = newNode;
    list.size++;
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
        cout << "Элемент с таким значением не найден" << endl;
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

void insertBefore(twoDirsList& list, int targetValue, int newValue)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст, вставка отменена" << endl;
        return;
    }

    twoDirsNode* current = list.first;
    while (current != nullptr && current->value != targetValue)
    {
        current = current->nextElement;
    }

    if (current == nullptr)
    {
        cout << "Элемент с таким значением не найден" << endl;
        return;
    }
    if (current->prevElement == nullptr)
    {
        pushFront(list, newValue);
        return;
    }

    twoDirsNode* newNode = new twoDirsNode{newValue, current->prevElement, current};
    current->prevElement->nextElement = newNode;
    current->prevElement = newNode;
    list.size++;
}

void insertAfter(oneDirList& list, int targetValue, int newValue)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст, вставка отменена" << endl;
        return;
    }

    oneDirNode* current = list.first;
    while (current != nullptr && current->value != targetValue)
    {
        current = current->nextElement;
    }

    if (current == nullptr)
    {
        cout << "Элемент с таким значением не найден" << endl;
        return;
    }

    current->nextElement = new oneDirNode{newValue, current->nextElement};
    list.size++;
}

void insertAfter(twoDirsList& list, int targetValue, int newValue)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст, вставка отменена" << endl;
        return;
    }

    twoDirsNode* current = list.first;
    while (current != nullptr && current->value != targetValue)
    {
        current = current->nextElement;
    }

    if (current == nullptr)
    {
        cout << "Элемент с таким значением не найден" << endl;
        return;
    }
    if (current->nextElement == nullptr)
    {
        pushBack(list, newValue);
        return;
    }

    twoDirsNode* newNode = new twoDirsNode{newValue, current, current->nextElement};
    current->nextElement->prevElement = newNode;
    current->nextElement = newNode;
    list.size++;
}

void removeRange(oneDirList& list, int index, int k)
{
    if (index < 0) index += list.size;

    if (k <= 0 || index < 0 || index + k > list.size)
    {
        cout << "Некорректный индекс или количество элементов для удаления" << endl;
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

void removeRange(twoDirsList& list, int index, int k)
{
    if (index < 0) index += list.size;

    if (k <= 0 || index < 0 || index + k > list.size)
    {
        cout << "Некорректный индекс или количество элементов для удаления" << endl;
        return;
    }

    twoDirsNode* current = list.first;
    for (int i = 0; i < index; i++)
    {
        current = current->nextElement;
    }

    twoDirsNode* before = current->prevElement;
    for (int i = 0; i < k; i++)
    {
        twoDirsNode* toDelete = current;
        current = current->nextElement;
        delete toDelete;
    }

    if (before != nullptr) before->nextElement = current;
    else list.first = current;

    if (current != nullptr) current->prevElement = before;
    else list.last = before;

    list.size -= k;
}

void insertRange(oneDirList& list, int index, int k)
{
    if (index < 0) index += list.size;

    if (k <= 0 || index < 0 || index > list.size)
    {
        cout << "Некорректный индекс или количество элементов для вставки" << endl;
        return;
    }

    oneDirNode* prev = nullptr;
    oneDirNode* after = list.first;
    for (int i = 0; i < index; i++)
    {
        prev = after;
        after = after->nextElement;
    }

    for (int i = 0; i < k; i++)
    {
        int value{0};
        cout << "Введите значение " << i + 1 << "-го элемента: ";
        cin >> value;

        oneDirNode* newNode = new oneDirNode{value, after};
        if (prev == nullptr) list.first = newNode;
        else prev->nextElement = newNode;
        prev = newNode;
    }
    list.size += k;
}

void insertRange(twoDirsList& list, int index, int k)
{
    if (index < 0) index += list.size;

    if (k <= 0 || index < 0 || index > list.size)
    {
        cout << "Некорректный индекс или количество элементов для вставки" << endl;
        return;
    }

    twoDirsNode* after = (index == list.size) ? nullptr : list.first;
    if (index < list.size)
    {
        for (int i = 0; i < index; i++) after = after->nextElement;
    }
    twoDirsNode* prev = (after != nullptr) ? after->prevElement : list.last;

    for (int i = 0; i < k; i++)
    {
        int value{0};
        cout << "Введите значение " << i + 1 << "-го элемента: ";
        cin >> value;

        twoDirsNode* newNode = new twoDirsNode{value, prev, after};
        if (prev != nullptr) prev->nextElement = newNode;
        else list.first = newNode;
        prev = newNode;
    }

    if (after != nullptr) after->prevElement = prev;
    else list.last = prev;

    list.size += k;
}

void printList(const oneDirList& list)
{
    if (list.first == nullptr)
    {
        cout << "Однонаправленный список пуст." << endl;
        return;
    }

    for (oneDirNode* cur = list.first; cur != nullptr; cur = cur->nextElement)
    {
        cout << cur->value << " ";
    }
    cout << "(размер: " << list.size << ")" << endl;
}

void printList(const twoDirsList& list)
{
    if (list.first == nullptr)
    {
        cout << "Двунаправленный список пуст." << endl;
        return;
    }

    for (twoDirsNode* cur = list.first; cur != nullptr; cur = cur->nextElement)
    {
        cout << cur->value << " ";
    }
    cout << "(размер: " << list.size << ")" << endl;
}

void insertionSort(oneDirList& list)
{
    if (list.first == nullptr || list.first->nextElement == nullptr)
    {
        return;
    }

    oneDirNode* sorted = nullptr;
    oneDirNode* current = list.first;
    int step = 1;

    while (current != nullptr)
    {
        oneDirNode* next = current->nextElement;
        int insertedValue = current->value;

        if (sorted == nullptr || sorted->value >= current->value)
        {
            current->nextElement = sorted;
            sorted = current;
        }
        else
        {
            oneDirNode* search = sorted;
            while (search->nextElement != nullptr && search->nextElement->value < current->value)
            {
                search = search->nextElement;
            }
            current->nextElement = search->nextElement;
            search->nextElement = current;
        }

        cout << "Шаг " << step++ << " (элемент " << insertedValue << "): [ ";
        for (oneDirNode* p = sorted; p != nullptr; p = p->nextElement)
        {
            cout << p->value << " ";
        }
        cout << "| ";
        for (oneDirNode* p = next; p != nullptr; p = p->nextElement)
        {
            cout << p->value << " ";
        }
        cout << "]" << endl;

        current = next;
    }
    list.first = sorted;
}

void insertionSort(twoDirsList& list)
{
    if (list.first == nullptr || list.first->nextElement == nullptr)
    {
        return;
    }


    cout << "Шаг 1 (элемент " << list.first->value << "): [ " << list.first->value << " | ";
    for (twoDirsNode* p = list.first->nextElement; p != nullptr; p = p->nextElement)
    {
        cout << p->value << " ";
    }
    cout << "]" << endl;

    twoDirsNode* current = list.first->nextElement;
    int step = 2;

    while (current != nullptr)
    {
        twoDirsNode* next = current->nextElement;
        twoDirsNode* search = current->prevElement;
        int insertedValue = current->value;

        if (search->value > current->value)
        {
            current->prevElement->nextElement = current->nextElement;
            if (current->nextElement != nullptr)
            {
                current->nextElement->prevElement = current->prevElement;
            }
            else
            {
                list.last = current->prevElement;
            }

            while (search != nullptr && search->value > current->value)
            {
                search = search->prevElement;
            }

            if (search == nullptr)
            {
                current->prevElement = nullptr;
                current->nextElement = list.first;
                list.first->prevElement = current;
                list.first = current;
            }
            else
            {
                current->nextElement = search->nextElement;
                current->prevElement = search;
                search->nextElement->prevElement = current;
                search->nextElement = current;
            }
        }

        cout << "Шаг " << step++ << " (элемент " << insertedValue << "): [ ";
        for (twoDirsNode* p = list.first; p != nullptr; p = p->nextElement)
        {
            if (p == next)
            {
                cout << "| ";
            }
            cout << p->value << " ";
        }
        if (next == nullptr)
        {
            cout << "| ";
        }
        cout << "]" << endl;

        current = next;
    }
}


void doubleList(oneDirList& list)
{
    int originalSize = list.size;
    oneDirNode* current = list.first;
    for (int i = 0; i < originalSize; i++, current = current->nextElement)
    {
        pushBack(list, current->value);
    }
}

void doubleList(twoDirsList& list)
{
    int originalSize = list.size;
    twoDirsNode* current = list.first;
    for (int i = 0; i < originalSize; i++, current = current->nextElement)
    {
        pushBack(list, current->value);
    }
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

void clearList(twoDirsList& list)
{
    while (list.first != nullptr)
    {
        twoDirsNode* temp = list.first;
        list.first = list.first->nextElement;
        delete temp;
    }
    list.last = nullptr;
    list.size = 0;
}

int main()
{
    int size{0}, val{0}, index{0}, target{0}, k{0};

    // 1. Однонаправленный список
    cout << "=== Однонаправленный список ===" << endl;
    cout << "Введите начальный размер однонаправленного списка: ";
    cin >> size;
    oneDirList list1 = create_OneDirList(size);
    cout << "Исходный список: ";
    printList(list1);

    cout << "\n[Пункт 2] Введите значение для добавления в начало: ";
    cin >> val;
    pushFront(list1, val);
    printList(list1);

    cout << "Введите значение для добавления в конец: ";
    cin >> val;
    pushBack(list1, val);
    printList(list1);

    cout << "Введите индекс и значение для вставки: ";
    cin >> index >> val;
    insertAt(list1, index, val);
    printList(list1);

    cout << "\n[Пункт 3] Введите значение элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(list1, target, val);
    printList(list1);

    cout << "Введите значение элемента, после которого вставить, и новое значение: ";
    cin >> target >> val;
    insertAfter(list1, target, val);
    printList(list1);

    cout << "\n[Пункт 4] Введите индекс и количество k элементов для удаления: ";
    cin >> index >> k;
    removeRange(list1, index, k);
    printList(list1);

    cout << "Введите индекс и количество k элементов для добавления: ";
    cin >> index >> k;
    insertRange(list1, index, k);
    printList(list1);

    cout << "\n[Пункт 6] Сортировка методом вставки:" << endl;
    insertionSort(list1);
    printList(list1);

    cout << "\n[Пункт 7] Удвоение списка:" << endl;
    doubleList(list1);
    printList(list1);

    // 2. Двунаправленный список
    cout << "\n\n=== Двунаправленный список ===" << endl;
    cout << "Введите начальный размер двунаправленного списка: ";
    cin >> size;
    twoDirsList list2 = create_twoDirsList(size);
    cout << "Исходный список: ";
    printList(list2);

    cout << "\n[Пункт 2] Введите значение для добавления в начало: ";
    cin >> val;
    pushFront(list2, val);
    printList(list2);

    cout << "Введите значение для добавления в конец: ";
    cin >> val;
    pushBack(list2, val);
    printList(list2);

    cout << "Введите индекс и значение для вставки: ";
    cin >> index >> val;
    insertAt(list2, index, val);
    printList(list2);

    cout << "\n[Пункт 3] Введите значение элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(list2, target, val);
    printList(list2);

    cout << "Введите значение элемента, после которого вставить, и новое значение: ";
    cin >> target >> val;
    insertAfter(list2, target, val);
    printList(list2);

    cout << "\n[Пункт 4] Введите индекс и количество k элементов для удаления: ";
    cin >> index >> k;
    removeRange(list2, index, k);
    printList(list2);

    cout << "Введите индекс и количество k элементов для добавления: ";
    cin >> index >> k;
    insertRange(list2, index, k);
    printList(list2);

    cout << "\n[Пункт 6] Сортировка методом вставки:" << endl;
    insertionSort(list2);
    printList(list2);

    cout << "\n[Пункт 7] Удвоение списка:" << endl;
    doubleList(list2);
    printList(list2);

    clearList(list1);
    clearList(list2);

    return 0;
}
