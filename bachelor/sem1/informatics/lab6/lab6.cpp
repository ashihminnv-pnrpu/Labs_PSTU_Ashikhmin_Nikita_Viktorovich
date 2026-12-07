#include <string>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;


bool HasVowels(string line)
{
    // Гласные латиницы и кириллицы
    string vowels = "aeiouyAEIOUYуеыаоэяиюУЕЫАОЭЯИЮ";
    for(char x : line)
    {
        for(char y : vowels)
        {
            if (x == y)
                return 1;
        }
    }
    return 0;
}


int main()
{
    string line;
    getline(cin, line);

    istringstream line_iss(line);
    vector<string> words;
    string word;

    while (line_iss >> word)
    {
        words.push_back(word);
    }

    for(string x : words)
    {
        if (!HasVowels(x))
        {
            cout << x << endl;
        }
    }

    return 0;
}


