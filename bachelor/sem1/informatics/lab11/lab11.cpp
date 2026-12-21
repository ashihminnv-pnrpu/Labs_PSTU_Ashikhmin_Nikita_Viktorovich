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



void pushBack(oneDirList& list, int value);
void pushBack(twoDirsList& list, int value);



oneDirList create_OneDirList(int size)
{
    oneDirList list;

    if (size <= 0)
    {
        return list;
    }

    list.size = 0;

    cout << "Введите значения нового однонаправленного списка: " << endl;

    int currentValue{0};
    for(int i = 1; i <= size; i++)
    {
        cin >> currentValue;
        pushBack(list, currentValue);
    }

    return list;
}


twoDirsList create_twoDirsList(int size)
{
    twoDirsList list;

    if (size <= 0)
    {
        return list;
    }

    list.size = 0;

    cout << "Введите значения нового двунаправленного списка: " << endl;

    int currentValue{0};
    for(int i = 1; i <= size; i++)
    {
        cin >> currentValue;
        pushBack(list, currentValue);
    }

    return list;
}



void pushBack(oneDirList& list, int value)
{
    oneDirNode* newNode = new oneDirNode{value};
    
    if(list.first == nullptr)
    {
        list.first = newNode;
        list.size++;
        return;
    }

    oneDirNode* current = list.first;
    while(current->nextElement != nullptr)
    {
        current = current->nextElement;
    }

    current->nextElement = newNode;
    list.size++;

    return;
}


void pushBack(twoDirsList& list, int value)
{
    twoDirsNode* newNode = new twoDirsNode{value};

    if(list.first == nullptr)
    {
        list.first = newNode;
        list.last = newNode;
        list.size++;
        return;
    }

    newNode->prevElement = list.last;
    list.last->nextElement = newNode;

    list.last = newNode;
    list.size++;

    return;
}



void pushFront(oneDirList& list, int value)
{
    oneDirNode* newNode = new oneDirNode{value};

    if(list.first == nullptr)
    {
        list.first = newNode;
        list.size++;
        return;
    }

    newNode->nextElement = list.first;
    list.first = newNode;
    list.size++;

    return;
}


void pushFront(twoDirsList& list, int value)
{
    twoDirsNode* newNode = new twoDirsNode{value};

    if(list.first == nullptr)
    {
        list.first = newNode;
        list.last = list.first;
        list.size++;
        return;
    }

    list.first->prevElement = newNode;

    newNode->nextElement = list.first;
    list.first = newNode;
    list.size++;

    return;
}



void insertAt(oneDirList& list, int index, int value)
{
    if(index < 0 || index > list.size)
    {
        cout << "Индекс отрицательный, либо превышает размерность листа, вставка отменена" << endl;
        return;
    }
    else if(list.first == nullptr || index == 0)
    {
        pushFront(list, value);
        return;
    }

    oneDirNode* current = list.first;
    for(int i = 0; i < (index - 1); i++)
    {
        if(current->nextElement == nullptr)
        {
            cout << "Места с таким индексом нет, вставка отменена" << endl;
            return;
        }
        current = current->nextElement;
    }

    oneDirNode* newNode = new oneDirNode{value};

    oneDirNode* temp = current->nextElement;

    current->nextElement = newNode;
    newNode->nextElement = temp;

    list.size++;
    return;
}


void insertAt(twoDirsList& list, int index, int value)
{
    if(index < 0)
    {
        index = list.size + index;
    }

    if(abs(index) > list.size || index < 0)
    {
        cout << "Индекс превышает размерность листа, вставка отменена" << endl;
        return;
    }
    else if(list.first == nullptr || index == 0)
    {
        pushFront(list, value);
        return;
    }
    else if(index == list.size)
    {
        pushBack(list, value);
        return;
    }

    
    twoDirsNode* current = list.first;
    for(int i = 0; i < (index - 1); i++)
    {
        if(current->nextElement == nullptr)
        {
            cout << "Места с таким индексом нет, вставка отменена" << endl;
            return;
        }
        current = current->nextElement;
    }

    twoDirsNode* newNode = new twoDirsNode{value};
    twoDirsNode* temp = current->nextElement;

    current->nextElement = newNode;
    newNode->prevElement = current;

    newNode->nextElement = temp;
    temp->prevElement = newNode;

    list.size++;
    return;
}



void insertBefore(oneDirList& list, int targetValue, int newValue)
{
    if(list.first == nullptr)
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
    else if (prev == nullptr)
    {
        pushFront(list, newValue);
        return;
    }

    oneDirNode* newNode = new oneDirNode{newValue};

    prev->nextElement = newNode;
    newNode->nextElement = current;

    list.size++;
    return;
}


void insertBefore(twoDirsList& list, int targetValue, int newValue)
{
    if(list.first == nullptr)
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
    else if (current->prevElement == nullptr)
    {
        pushFront(list, newValue);
        return;
    }

    twoDirsNode* newNode = new twoDirsNode{newValue};

    twoDirsNode* prev = current->prevElement;

    prev->nextElement = newNode;
    newNode->prevElement = prev;

    newNode->nextElement = current;
    current->prevElement = newNode;

    list.size++;
    return;

}



void insertAfter(oneDirList& list, int targetValue, int newValue)
{
    if(list.first == nullptr)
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
    else if (current->nextElement == nullptr)
    {
        pushBack(list, newValue);
        return;
    }

    oneDirNode* newNode = new oneDirNode{newValue};

    newNode->nextElement = current->nextElement;
    current->nextElement = newNode;

    list.size++;
    return;
}


void insertAfter(twoDirsList& list, int targetValue, int newValue)
{
    if(list.first == nullptr)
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
    else if (current->nextElement == nullptr)
    {
        pushBack(list, newValue);
        return;
    }

    twoDirsNode* newNode = new twoDirsNode{newValue};
    
    newNode->nextElement = current->nextElement;
    newNode->prevElement = current;

    current->nextElement = newNode;

    newNode->nextElement->prevElement = newNode;

    list.size++;
    return;
}



void removeAt(oneDirList& list, int index)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст, удаление отменено" << endl;
        return;
    }

    if (index < 0)
    {
        index = list.size + index;
    }

    if (index < 0 || index >= list.size)
    {
        cout << "Индекс выходит за пределы списка" << endl;
        return;
    }

    if (index == 0)
    {
        oneDirNode* toDelete = list.first;
        list.first = list.first->nextElement;
        delete toDelete;
        list.size--;
        return;
    }

    oneDirNode* current = list.first;
    for (int i = 0; i < index - 1; i++)
    {
        current = current->nextElement;
    }

    oneDirNode* toDelete = current->nextElement;
    current->nextElement = toDelete->nextElement;
    delete toDelete;
    list.size--;
}



void removeAt(twoDirsList& list, int index)
{
    if (list.first == nullptr)
    {
        cout << "Список пуст, удаление отменено" << endl;
        return;
    }

    if (index < 0)
    {
        index = list.size + index;
    }

    if (index < 0 || index >= list.size)
    {
        cout << "Индекс выходит за пределы списка" << endl;
        return;
    }

    if (index == 0)
    {
        twoDirsNode* toDelete = list.first;
        list.first = list.first->nextElement;
        if (list.first != nullptr)
        {
            list.first->prevElement = nullptr;
        }
        else
        {
            list.last = nullptr;
        }
        delete toDelete;
        list.size--;
        return;
    }

    if (index == list.size - 1)
    {
        twoDirsNode* toDelete = list.last;
        list.last = list.last->prevElement;
        list.last->nextElement = nullptr;
        delete toDelete;
        list.size--;
        return;
    }

    twoDirsNode* current = list.first;
    for (int i = 0; i < index; i++)
    {
        current = current->nextElement;
    }

    current->prevElement->nextElement = current->nextElement;
    current->nextElement->prevElement = current->prevElement;
    delete current;
    list.size--;
}



void removeRange(oneDirList& list, int index, int k)
{
    if (index < 0)
    {
        index = list.size + index;
    }

    if (k <= 0 || index < 0 || index + k > list.size)
    {
        cout << "Некорректный индекс или количество элементов для удаления" << endl;
        return;
    }

    for (int i = 0; i < k; i++)
    {
        removeAt(list, index);
    }
}

void insertRange(oneDirList& list, int index, int k)
{
    if (index < 0)
    {
        index = list.size + index;
    }

    if (k <= 0 || index < 0 || index > list.size)
    {
        cout << "Некорректный индекс или количество элементов для вставки" << endl;
        return;
    }

    for (int i = 0; i < k; i++)
    {
        int value{0};
        cout << "Введите значение " << i + 1 << "-го элемента: ";
        cin >> value;
        insertAt(list, index + i, value);
    }
}



void removeRange(twoDirsList& list, int index, int k)
{
    if (index < 0)
    {
        index = list.size + index;
    }

    if (k <= 0 || index < 0 || index + k > list.size)
    {
        cout << "Некорректный индекс или количество элементов для удаления" << endl;
        return;
    }

    for (int i = 0; i < k; i++)
    {
        removeAt(list, index);
    }
}

void insertRange(twoDirsList& list, int index, int k)
{
    if (index < 0)
    {
        index = list.size + index;
    }

    if (k <= 0 || index < 0 || index > list.size)
    {
        cout << "Некорректный индекс или количество элементов для вставки" << endl;
        return;
    }

    for (int i = 0; i < k; i++)
    {
        int value{0};
        cout << "Введите значение " << i + 1 << "-го элемента: ";
        cin >> value;
        insertAt(list, index + i, value);
    }
}



void printList(const oneDirList& list)
{
    if (list.first == nullptr)
    {
        cout << "Однонаправленный список пуст." << endl;
        return;
    }

    oneDirNode* current = list.first;
    while (current != nullptr)
    {
        cout << current->value << " ";
        current = current->nextElement;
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

    twoDirsNode* current = list.first;
    while (current != nullptr)
    {
        cout << current->value << " ";
        current = current->nextElement;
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

    while (current != nullptr)
    {
        oneDirNode* next = current->nextElement;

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

    twoDirsNode* current = list.first->nextElement;

    while (current != nullptr)
    {
        twoDirsNode* next = current->nextElement;
        twoDirsNode* search = current->prevElement;

        if (search->value <= current->value)
        {
            current = next;
            continue;
        }

        // Вырезаем current из текущей позиции
        current->prevElement->nextElement = current->nextElement;
        if (current->nextElement != nullptr)
        {
            current->nextElement->prevElement = current->prevElement;
        }
        else
        {
            list.last = current->prevElement;
        }

        // Ищем место для вставки левее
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

        current = next;
    }
}



void doubleList(oneDirList& list)
{
    if (list.first == nullptr)
    {
        return;
    }

    int originalSize = list.size;
    oneDirNode* current = list.first;

    for (int i = 0; i < originalSize; i++)
    {
        pushBack(list, current->value);
        current = current->nextElement;
    }
}


void doubleList(twoDirsList& list)
{
    if (list.first == nullptr)
    {
        return;
    }

    int originalSize = list.size;
    twoDirsNode* current = list.first;

    for (int i = 0; i < originalSize; i++)
    {
        pushBack(list, current->value);
        current = current->nextElement;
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

    int size{0};
    int val{0}, index{0}, target{0}, k{0};

    // 1. Однонаправленный список
    cout << "=== Однонаправленный список ===" << endl;
    cout << "Введите начальный размер однонаправленного списка: ";
    cin >> size;
    oneDirList list1 = create_OneDirList(size);
    cout << "Исходный список: ";
    printList(list1);

    // Пункт 2: Добавление в начало, конец, по индексу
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

    // Пункт 3: Добавление до и после заданного элемента
    cout << "\n[Пункт 3] Введите значение элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(list1, target, val);
    printList(list1);

    cout << "Введите значение элемента, после которого вставить, и новое значение: ";
    cin >> target >> val;
    insertAfter(list1, target, val);
    printList(list1);

    // Пункт 4: Удаление и добавление k элементов с заданного индекса
    cout << "\n[Пункт 4] Введите индекс и количество k элементов для удаления: ";
    cin >> index >> k;
    removeRange(list1, index, k);
    printList(list1);

    cout << "Введите индекс и количество k элементов для добавления: ";
    cin >> index >> k;
    insertRange(list1, index, k);
    printList(list1);

    // Пункт 6: Сортировка вставками
    cout << "\n[Пункт 6] Сортировка методом вставки:" << endl;
    insertionSort(list1);
    printList(list1);

    // Пункт 7: Удвоение списка
    cout << "\n[Пункт 7] Удвоение списка:" << endl;
    doubleList(list1);
    printList(list1);


    // 2. Двунаправленнй список
    cout << "\n\n=== Двунаправленный список ===" << endl;
    cout << "Введите начальный размер двунаправленного списка: ";
    cin >> size;
    twoDirsList list2 = create_twoDirsList(size);
    cout << "Исходный список: ";
    printList(list2);

    // Пункт 2: Добавление в начало, конец, по индексу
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

    // Пункт 3: Добавление до и после заданного элемента
    cout << "\n[Пункт 3] Введите значение элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(list2, target, val);
    printList(list2);

    cout << "Введите значение элемента, после которого вставить, и новое значение: ";
    cin >> target >> val;
    insertAfter(list2, target, val);
    printList(list2);

    // Пункт 4: Удаление и добавление k элементов с заданного индекса
    cout << "\n[Пункт 4] Введите индекс и количество k элементов для удаления: ";
    cin >> index >> k;
    removeRange(list2, index, k);
    printList(list2);

    cout << "Введите индекс и количество k элементов для добавления: ";
    cin >> index >> k;
    insertRange(list2, index, k);
    printList(list2);

    // Пункт 6: Сортировка вставками
    cout << "\n[Пункт 6] Сортировка методом вставки:" << endl;
    insertionSort(list2);
    printList(list2);

    // Пункт 7: Удвоение списка
    cout << "\n[Пункт 7] Удвоение списка:" << endl;
    doubleList(list2);
    printList(list2);

    // Очистка динамической памяти
    clearList(list1);
    clearList(list2);

    return 0;
}
