// Lab 12_1
// Погонюк Ілля
// Лабораторна робота № 12.1
// Бінарні файли.
// Варіант 12

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool Create(const string& name, int n);
bool Find(istream& file, int& maxOdd, int& minEven);
bool Save(const string& name, int maxOdd, int minEven);
bool Print(const string& name);

int main()
{
    string first, second;
    cout << "New input file (example: numbers.bin): ";
    getline(cin, first);
    cout << "New result file (example: result.bin): ";
    getline(cin, second);
    // Використовуємо нові імена, щоб не стерти старі дані.
    if (first == second || ifstream(first) || ifstream(second))
    {
        cout << "Choose two different new file names." << endl;
        return 1;
    }

    int n;
    cout << "How many integers? ";
    if (!(cin >> n) || n < 1)
        return 1;
    cout << "Enter integers: ";
    if (!Create(first, n))
    {
        cout << "Cannot create input file." << endl;
        return 1;
    }

    int maxOdd, minEven;
    ifstream file(first, ios::binary);
    if (!file || !Find(file, maxOdd, minEven))
    {
        cout << "Need at least one odd and one even number." << endl;
        return 1;
    }
    if (!Save(second, maxOdd, minEven) || !Print(second))
    {
        cout << "Result file error." << endl;
        return 1;
    }
    return 0;
}

bool Create(const string& name, int n)
{
    ofstream file(name, ios::binary);
    if (!file) return false;
    for (int i = 0; i < n; i++)
    {
        int x;
        if (!(cin >> x)) return false;
        // Записуємо байти одного цілого числа.
        file.write((char*)&x, sizeof(x));
    }
    file.close();
    return !file.fail();
}

bool Find(istream& file, int& maxOdd, int& minEven)
{
    bool odd = false, even = false; // Поки що чисел не знайшли.
    int x;
    while (file.read((char*)&x, sizeof(x)))
    {
        if (x % 2 != 0)
        {
            // Перше непарне число одразу стає найбільшим.
            if (!odd || x > maxOdd)
                maxOdd = x;
            odd = true;
        }
        else
        {
            if (!even || x < minEven)
                minEven = x;
            even = true;
        }
    }
    return odd && even; // Потрібні обидва результати.
}

bool Save(const string& name, int maxOdd, int minEven)
{
    ofstream file(name, ios::binary);
    file.write((char*)&maxOdd, sizeof(maxOdd));
    file.write((char*)&minEven, sizeof(minEven));
    file.close();
    return !file.fail();
}

bool Print(const string& name)
{
    ifstream file(name, ios::binary);
    int x, y;
    if (!file.read((char*)&x, sizeof(x))) return false;
    if (!file.read((char*)&y, sizeof(y))) return false;
    cout << "Maximum odd = " << x << endl;
    cout << "Minimum even = " << y << endl;
    return true;
}
