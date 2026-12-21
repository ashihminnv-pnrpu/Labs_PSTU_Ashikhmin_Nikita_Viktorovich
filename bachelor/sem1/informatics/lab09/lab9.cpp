#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;


void create_file(const string& filename)
{
    ofstream f(filename);
    if(!f.is_open())
    {
        cout << "Ошибка открытия файла для записи!" << endl;
        exit(1);
    }

    int count;
    cout << "Количество строк (не менее 10): ";
    cin >> count;
    cin.ignore();

    string line;
    for(int i{0}; i < count; i++)
    {
        cout << "Строка " << (i + 1) << ": ";
        getline(cin, line);
        f << line << "\n";
    }

    f.close();
}


void print_file(const string& filename)
{
    ifstream f(filename);
    if(!f.is_open())
    {
        cout << "Ошибка открытия файла для чтения!" << endl;
        exit(2);
    }

    string line;
    int index{1};
    cout << "\nСодержимое файла " << filename << ":" << endl;
    while(getline(f, line))
    {
        cout << index << ". " << line << endl;
        index++;
    }

    f.close();
}


bool check_letter(const string& str)
{
    if(str.empty())
    {
        return false;
    }

    unsigned char first = (unsigned char)str[0];
    unsigned char last = (unsigned char)str[str.length() - 1];

    if(isalpha(first) && isalpha(last))
    {
        return (tolower(first) == tolower(last));
    }

    return false;
}


void copy_lines(const string& fileIn, const string& fileOut)
{
    ifstream in(fileIn);
    ofstream out(fileOut);
    if((!in.is_open()) || (!out.is_open()))
    {
        cout << "Ошибка открытия файлов при копировании!" << endl;
        exit(3);
    }

    string line;
    while(getline(in, line))
    {
        if(check_letter(line))
        {
            out << line << "\n";
        }
    }

    in.close();
    out.close();
}


int count_chars(const string& filename)
{
    ifstream f(filename);
    if(!f.is_open())
    {
        cout << "Ошибка открытия файла для подсчета символов!" << endl;
        exit(4);
    }

    string line;
    int totalChars{0};

    while(getline(f, line))
    {
        totalChars += line.length();
    }

    f.close();
    return totalChars;
}


int main()
{
    string file1 = "F1.txt";
    string file2 = "F2.txt";

    create_file(file1);
    print_file(file1);

    copy_lines(file1, file2);
    print_file(file2);

    int charCount = count_chars(file2);
    cout << "\nКоличество символов в файле " << file2 << ": " << charCount << endl;

    return 0;
}
