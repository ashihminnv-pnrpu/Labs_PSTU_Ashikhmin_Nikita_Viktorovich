#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
using namespace std;


struct State
{
    char name[50];
    char capital[50];
    long population;
    double area;
};


State createState()
{
    State st;
    cout << "name: ";
    cin.getline(st.name, 50);
    
    cout << "capital: ";
    cin.getline(st.capital, 50);
    
    cout << "population: ";
    cin >> st.population;
    
    cout << "area: ";
    cin >> st.area;
    cin.ignore();
    
    return st;
}


void formFile(const char* filename, int count)
{
    FILE* f = fopen(filename, "wb");
    if(f == NULL)
    {
        perror("Ошибка открытия файла для записи");
        exit(1);
    }

    for(int i{0}; i < count; i++)
    {
        cout << "\n--- Государство " << (i + 1) << " ---" << endl;
        State st = createState();
        if(fwrite(&st, sizeof(State), 1, f) != 1)
        {
            perror("Ошибка записи в файл");
            fclose(f);
            exit(2);
        }
    }
    fclose(f);
}


void printFile(const char* filename)
{
    FILE* f = fopen(filename, "rb");
    if(f == NULL)
    {
        perror("Ошибка открытия файла для чтения");
        exit(3);
    }

    State st;
    int index{1};
    cout << "\nСодержимое файла:" << endl;
    while(fread(&st, sizeof(State), 1, f) == 1)
    {
        cout << index << ". " << st.name 
             << " | Столица: " << st.capital 
             << " | Население: " << st.population 
             << " | Площадь: " << st.area << endl;
        index++;
    }
    fclose(f);
}


bool isPopulationLess(State st, long minPop)
{
    return (st.population < minPop);
}


void deleteByPopulation(const char* filename, long minPop)
{
    FILE* f = fopen(filename, "rb");
    FILE* temp = fopen("temp.dat", "wb");
    if((f == NULL) || (temp == NULL))
    {
        perror("Ошибка открытия файлов при удалении");
        exit(4);
    }

    State st;
    int deletedCount{0};

    while(fread(&st, sizeof(State), 1, f) == 1)
    {
        if(isPopulationLess(st, minPop))
        {
            deletedCount++;
            continue;
        }
        if(fwrite(&st, sizeof(State), 1, temp) != 1)
        {
            perror("Ошибка записи во временный файл");
            fclose(f);
            fclose(temp);
            exit(5);
        }
    }

    fclose(f);
    fclose(temp);

    if(deletedCount == 0)
    {
        cout << "Государств с населением меньше " << minPop << " не найдено." << endl;
    }

    remove(filename);
    rename("temp.dat", filename);
}


void addAfterNumber(const char* filename, int targetNum)
{
    FILE* f = fopen(filename, "rb");
    FILE* temp = fopen("temp.dat", "wb");
    if((f == NULL) || (temp == NULL))
    {
        perror("Ошибка открытия файлов при добавлении");
        exit(6);
    }

    State st;
    int currentNum{1};
    bool added = false;

    while(fread(&st, sizeof(State), 1, f) == 1)
    {
        fwrite(&st, sizeof(State), 1, temp);
        
        if(currentNum == targetNum)
        {
            cout << "\nВведите данные нового государства для вставки:" << endl;
            State newSt = createState();
            if(fwrite(&newSt, sizeof(State), 1, temp) != 1)
            {
                perror("Ошибка записи нового элемента");
                fclose(f);
                fclose(temp);
                exit(7);
            }
            added = true;
        }
        currentNum++;
    }

    fclose(f);
    fclose(temp);

    if(!added)
    {
        cout << "Элемент с номером " << targetNum << " не найден." << endl;
    }

    remove(filename);
    rename("temp.dat", filename);
}


int main()
{
    setlocale(LC_ALL, "Russian");
    const char* filename = "states.dat";
    int n;

    cout << "Количество записей (не менее 5): ";
    cin >> n;
    cin.ignore();

    formFile(filename, n);
    printFile(filename);

    long minPop;
    cout << "\nМинимальная численность населения (удалить все, что меньше): ";
    cin >> minPop;
    cin.ignore();

    deleteByPopulation(filename, minPop);
    printFile(filename);

    int targetNum;
    cout << "\nНомер элемента, после которого добавить новое государство: ";
    cin >> targetNum;
    cin.ignore();

    addAfterNumber(filename, targetNum);
    printFile(filename);

    return 0;
}
