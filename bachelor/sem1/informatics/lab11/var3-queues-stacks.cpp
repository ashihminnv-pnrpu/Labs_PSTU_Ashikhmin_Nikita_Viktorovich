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

Stack createStack(int size)
{
    Stack st;
    if (size <= 0) return st;
    cout << "Введите ключи элементов стека (от дна к вершине): " << endl;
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
    cout << "Введите ключи элементов очереди (от начала к концу): " << endl;
    for (int i = 0; i < size; i++)
    {
        int val{0};
        cin >> val;
        enqueue(q, val);
    }
    return q;
}

void removeRange(Stack& st, int index, int k)
{
    if (k <= 0 || index < 0 || index + k > st.size)
    {
        cout << "Некорректный номер или количество элементов для удаления" << endl;
        return;
    }

    Stack temp;
    for (int i = 0; i < index; i++) push(temp, pop(st));
    for (int i = 0; i < k; i++) pop(st);
    while (!isEmpty(temp)) push(st, pop(temp));
}

void removeRange(Queue& q, int index, int k)
{
    if (k <= 0 || index < 0 || index + k > q.size)
    {
        cout << "Некорректный номер или количество элементов для удаления" << endl;
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++)
    {
        int current = dequeue(q);
        if (i < index || i >= index + k) enqueue(q, current);
    }
}

void insertBefore(Stack& st, int targetValue, int newValue)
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
        if (st.top->value == targetValue)
        {
            found = true;
            break;
        }
        push(temp, pop(st));
    }

    if (!found) cout << "Элемент с таким ключом не найден" << endl;
    else push(st, newValue);

    while (!isEmpty(temp)) push(st, pop(temp));
}

void insertBefore(Queue& q, int targetValue, int newValue)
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
        if (!found && current == targetValue)
        {
            enqueue(q, newValue);
            found = true;
        }
        enqueue(q, current);
    }

    if (!found) cout << "Элемент с таким ключом не найден" << endl;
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

void clearStructure(Stack& st) { while (!isEmpty(st)) pop(st); }
void clearStructure(Queue& q) { while (!isEmpty(q)) dequeue(q); }

int main()
{
    int size{0}, number{0}, k{0}, target{0}, val{0};

    cout << "=== Стек (Вариант 3) ===" << endl;
    cout << "Введите размер стека: ";
    cin >> size;
    Stack st = createStack(size);
    cout << "Исходный стек: ";
    printStructure(st);

    cout << "\nВведите номер начального элемента (с 1 от вершины) и количество K для удаления: ";
    cin >> number >> k;
    removeRange(st, number - 1, k);
    printStructure(st);

    cout << "\nВведите ключ элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(st, target, val);
    printStructure(st);

    cout << "\n\n=== Очередь (Вариант 3) ===" << endl;
    cout << "Введите размер очереди: ";
    cin >> size;
    Queue q = createQueue(size);
    cout << "Исходная очередь: ";
    printStructure(q);

    cout << "\nВведите номер начального элемента (с 1 от начала) и количество K для удаления: ";
    cin >> number >> k;
    removeRange(q, number - 1, k);
    printStructure(q);

    cout << "\nВведите ключ элемента, перед которым вставить, и новое значение: ";
    cin >> target >> val;
    insertBefore(q, target, val);
    printStructure(q);

    clearStructure(st);
    clearStructure(q);

    return 0;
}
