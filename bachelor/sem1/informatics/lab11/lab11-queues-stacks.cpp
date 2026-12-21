#include <iostream>
using namespace std;

struct Node
{
    int value{0};
    Node* nextElement = nullptr;
};

struct Stack
{
    int size{0};
    Node* top = nullptr;
};

struct Queue
{
    int size{0};
    Node* first = nullptr;
    Node* last = nullptr;
};

bool isEmpty(const Stack& st) { return st.top == nullptr; }
bool isEmpty(const Queue& q) { return q.first == nullptr; }

void push(Stack& st, int value)
{
    st.top = new Node{value, st.top};
    st.size++;
}

int pop(Stack& st)
{
    if (isEmpty(st)) return 0;
    Node* toDelete = st.top;
    int val = toDelete->value;
    st.top = st.top->nextElement;
    delete toDelete;
    st.size--;
    return val;
}

void enqueue(Queue& q, int value)
{
    Node* newNode = new Node{value, nullptr};
    if (isEmpty(q)) q.first = q.last = newNode;
    else q.last = q.last->nextElement = newNode;
    q.size++;
}

int dequeue(Queue& q)
{
    if (isEmpty(q)) return 0;
    Node* toDelete = q.first;
    int val = toDelete->value;
    q.first = q.first->nextElement;
    if (isEmpty(q)) q.last = nullptr;
    delete toDelete;
    q.size--;
    return val;
}

int normalizeIndex(int index, int size)
{
    return index < 0 ? size + index : index;
}

Stack createStack(int size)
{
    Stack st;
    if (size <= 0) return st;
    cout << "Введите элементы стека (от дна к вершине): " << endl;
    for (int i = 0; i < size; i++)
    {
        int val{0};
        cin >> val;
        push(st, val);
    }
    return st;
}

Queue createQueue(int size)
{
    Queue q;
    if (size <= 0) return q;
    cout << "Введите элементы очереди (от начала к концу): " << endl;
    for (int i = 0; i < size; i++)
    {
        int val{0};
        cin >> val;
        enqueue(q, val);
    }
    return q;
}

void insertAt(Stack& st, int index, int value)
{
    index = normalizeIndex(index, st.size);
    if (index < 0 || index > st.size)
    {
        cout << "Индекс выходит за пределы стека, вставка отменена" << endl;
        return;
    }

    Stack temp;
    for (int i = 0; i < index; i++) push(temp, pop(st));
    push(st, value);
    while (!isEmpty(temp)) push(st, pop(temp));
}

void pushFront(Stack& st, int value) { push(st, value); }
void pushBack(Stack& st, int value) { insertAt(st, st.size, value); }

void insertAt(Queue& q, int index, int value)
{
    index = normalizeIndex(index, q.size);
    if (index < 0 || index > q.size)
    {
        cout << "Индекс выходит за пределы очереди, вставка отменена" << endl;
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < index; i++) enqueue(q, dequeue(q));
    enqueue(q, value);
    for (int i = index; i < oldSize; i++) enqueue(q, dequeue(q));
}

void pushFront(Queue& q, int value) { insertAt(q, 0, value); }
void pushBack(Queue& q, int value) { enqueue(q, value); }

void insertAround(Stack& st, int targetValue, int newValue, bool after)
{
    if (isEmpty(st))
    {
        cout << "Стек пуст, вставка отменена" << endl;
        return;
    }

    Stack temp;
    bool found = false;
    while (!isEmpty(st))
    {
        if (!after && st.top->value == targetValue)
        {
            found = true;
            break;
        }
        int current = pop(st);
        push(temp, current);
        if (after && current == targetValue)
        {
            found = true;
            break;
        }
    }

    if (!found) cout << "Элемент с таким значением не найден" << endl;
    else push(st, newValue);

    while (!isEmpty(temp)) push(st, pop(temp));
}

void insertBefore(Stack& st, int targetValue, int newValue) { insertAround(st, targetValue, newValue, false); }
void insertAfter(Stack& st, int targetValue, int newValue) { insertAround(st, targetValue, newValue, true); }

void insertAround(Queue& q, int targetValue, int newValue, bool after)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста, вставка отменена" << endl;
        return;
    }

    int oldSize = q.size;
    bool found = false;
    for (int i = 0; i < oldSize; i++)
    {
        int current = dequeue(q);
        if (!after && !found && current == targetValue)
        {
            enqueue(q, newValue);
            found = true;
        }
        enqueue(q, current);
        if (after && !found && current == targetValue)
        {
            enqueue(q, newValue);
            found = true;
        }
    }

    if (!found) cout << "Элемент с таким значением не найден" << endl;
}

void insertBefore(Queue& q, int targetValue, int newValue) { insertAround(q, targetValue, newValue, false); }
void insertAfter(Queue& q, int targetValue, int newValue) { insertAround(q, targetValue, newValue, true); }

void removeRange(Stack& st, int index, int k)
{
    index = normalizeIndex(index, st.size);
    if (k <= 0 || index < 0 || index + k > st.size)
    {
        cout << "Некорректный индекс или количество элементов для удаления" << endl;
        return;
    }

    Stack temp;
    for (int i = 0; i < index; i++) push(temp, pop(st));
    for (int i = 0; i < k; i++) pop(st);
    while (!isEmpty(temp)) push(st, pop(temp));
}

void insertRange(Stack& st, int index, int k)
{
    index = normalizeIndex(index, st.size);
    if (k <= 0 || index < 0 || index > st.size)
    {
        cout << "Некорректный индекс или количество элементов для вставки" << endl;
        return;
    }

    Stack temp;
    for (int i = 0; i < index; i++) push(temp, pop(st));
    for (int i = 0; i < k; i++)
    {
        int value{0};
        cout << "Введите значение " << i + 1 << "-го элемента: ";
        cin >> value;
        push(temp, value);
    }
    while (!isEmpty(temp)) push(st, pop(temp));
}

void removeRange(Queue& q, int index, int k)
{
    index = normalizeIndex(index, q.size);
    if (k <= 0 || index < 0 || index + k > q.size)
    {
        cout << "Некорректный индекс или количество элементов для удаления" << endl;
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++)
    {
        int current = dequeue(q);
        if (i < index || i >= index + k) enqueue(q, current);
    }
}

void insertRange(Queue& q, int index, int k)
{
    index = normalizeIndex(index, q.size);
    if (k <= 0 || index < 0 || index > q.size)
    {
        cout << "Некорректный индекс или количество элементов для вставки" << endl;
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < index; i++) enqueue(q, dequeue(q));
    for (int i = 0; i < k; i++)
    {
        int value{0};
        cout << "Введите значение " << i + 1 << "-го элемента: ";
        cin >> value;
        enqueue(q, value);
    }
    for (int i = index; i < oldSize; i++) enqueue(q, dequeue(q));
}

void printStructure(Stack& st)
{
    if (isEmpty(st))
    {
        cout << "Стек пуст." << endl;
        return;
    }

    Stack temp;
    while (!isEmpty(st))
    {
        int val = pop(st);
        cout << val << " ";
        push(temp, val);
    }
    while (!isEmpty(temp)) push(st, pop(temp));
    cout << "(вершина слева, размер: " << st.size << ")" << endl;
}

void printStructure(Queue& q)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста." << endl;
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++)
    {
        int val = dequeue(q);
        cout << val << " ";
        enqueue(q, val);
    }
    cout << "(начало слева, размер: " << q.size << ")" << endl;
}


void printSortStep(int step, Stack& sorted, Stack& unsorted)
{
    cout << "Шаг " << step << ": [ ";

    Stack temp;
    while (!isEmpty(sorted))
    {
        int val = pop(sorted);
        cout << val << " ";
        push(temp, val);
    }
    while (!isEmpty(temp)) push(sorted, pop(temp));

    cout << "| ";

    while (!isEmpty(unsorted))
    {
        int val = pop(unsorted);
        cout << val << " ";
        push(temp, val);
    }
    while (!isEmpty(temp)) push(unsorted, pop(temp));

    cout << "]" << endl;
}


void insertionSort(Stack& st)
{
    if (st.size <= 1) return;

    Stack sorted;
    push(sorted, pop(st));
    int step = 1;
    printSortStep(step++, sorted, st);

    while (!isEmpty(st))
    {
        int current = pop(st);
        int moved = 0;

        while (!isEmpty(sorted) && sorted.top->value < current)
        {
            push(st, pop(sorted));
            moved++;
        }
        push(sorted, current);
        for (int i = 0; i < moved; i++) push(sorted, pop(st));

        printSortStep(step++, sorted, st);
    }

    while (!isEmpty(sorted)) push(st, pop(sorted));
}

void printQueueSortStep(int step, Queue& q, int sortedCount)
{
    cout << "Шаг " << step << ": [ ";
    int n = q.size;
    for (int j = 0; j < n; j++)
    {
        if (j == sortedCount) cout << "| ";
        int val = dequeue(q);
        cout << val << " ";
        enqueue(q, val);
    }
    if (sortedCount == n) cout << "| ";
    cout << "]" << endl;
}


void insertionSort(Queue& q)
{
    if (q.size <= 1) return;

    int n = q.size;
    printQueueSortStep(1, q, 1);

    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < i; j++) enqueue(q, dequeue(q));

        int key = dequeue(q);

        for (int j = 0; j < n - 1 - i; j++) enqueue(q, dequeue(q));

        bool inserted = false;
        for (int j = 0; j < i; j++)
        {
            int val = dequeue(q);
            if (!inserted && val > key)
            {
                enqueue(q, key);
                inserted = true;
            }
            enqueue(q, val);
        }
        if (!inserted) enqueue(q, key);

        for (int j = 0; j < n - 1 - i; j++) enqueue(q, dequeue(q));

        printQueueSortStep(i + 1, q, i + 1);
    }
}


void doubleStructure(Stack& st)
{
    if (isEmpty(st)) return;

    Stack temp, copy;
    while (!isEmpty(st))
    {
        int val = pop(st);
        push(temp, val);
        push(copy, val);
    }
    while (!isEmpty(copy)) push(st, pop(copy));
    while (!isEmpty(temp)) push(st, pop(temp));
}

void doubleStructure(Queue& q)
{
    if (isEmpty(q)) return;

    Queue copy;
    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++)
    {
        int val = dequeue(q);
        enqueue(q, val);
        enqueue(copy, val);
    }
    while (!isEmpty(copy)) enqueue(q, dequeue(copy));
}

void clearStructure(Stack& st) { while (!isEmpty(st)) pop(st); }
void clearStructure(Queue& q) { while (!isEmpty(q)) dequeue(q); }

int main()
{
    int size{0}, val{0}, index{0}, target{0}, k{0};

    cout << "=== Стек ===" << endl;
    cout << "Введите начальный размер стека: ";
    cin >> size;
    Stack st = createStack(size);
    cout << "Исходный стек: ";
    printStructure(st);

    cout << "\n[Пункт 2] Введите значение для добавления в начало: ";
    cin >> val;
    pushFront(st, val);
    printStructure(st);

    cout << "Введите значение для добавления в конец: ";
    cin >> val;
    pushBack(st, val);
    printStructure(st);

    cout << "Введите индекс и значение для вставки: ";
    cin >> index >> val;
    insertAt(st, index, val);
    printStructure(st);

    cout << "\n[Пункт 3] Введите значение элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(st, target, val);
    printStructure(st);

    cout << "Введите значение элемента, после которого вставить, и новое значение: ";
    cin >> target >> val;
    insertAfter(st, target, val);
    printStructure(st);

    cout << "\n[Пункт 4] Введите индекс и количество k элементов для удаления: ";
    cin >> index >> k;
    removeRange(st, index, k);
    printStructure(st);

    cout << "Введите индекс и количество k элементов для добавления: ";
    cin >> index >> k;
    insertRange(st, index, k);
    printStructure(st);

    cout << "\n[Пункт 6] Сортировка методом вставки:" << endl;
    insertionSort(st);
    printStructure(st);

    cout << "\n[Пункт 7] Удвоение стека:" << endl;
    doubleStructure(st);
    printStructure(st);

    cout << "\n\n=== Очередь ===" << endl;
    cout << "Введите начальный размер очереди: ";
    cin >> size;
    Queue q = createQueue(size);
    cout << "Исходная очередь: ";
    printStructure(q);

    cout << "\n[Пункт 2] Введите значение для добавления в начало очереди: ";
    cin >> val;
    pushFront(q, val);
    printStructure(q);

    cout << "Введите значение для добавления в конец очереди: ";
    cin >> val;
    pushBack(q, val);
    printStructure(q);

    cout << "Введите индекс и значение для вставки: ";
    cin >> index >> val;
    insertAt(q, index, val);
    printStructure(q);

    cout << "\n[Пункт 3] Введите значение элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(q, target, val);
    printStructure(q);

    cout << "Введите значение элемента, после которого вставить, и новое значение: ";
    cin >> target >> val;
    insertAfter(q, target, val);
    printStructure(q);

    cout << "\n[Пункт 4] Введите индекс и количество k элементов для удаления: ";
    cin >> index >> k;
    removeRange(q, index, k);
    printStructure(q);

    cout << "Введите индекс и количество k элементов для добавления: ";
    cin >> index >> k;
    insertRange(q, index, k);
    printStructure(q);

    cout << "\n[Пункт 6] Сортировка методом вставки:" << endl;
    insertionSort(q);
    printStructure(q);

    cout << "\n[Пункт 7] Удвоение очереди:" << endl;
    doubleStructure(q);
    printStructure(q);

    clearStructure(st);
    clearStructure(q);

    return 0;
}
