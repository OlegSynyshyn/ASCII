#include <iostream>
#include <fstream>
using namespace std;

class File
{
public:
    virtual void Display(const char* path)
    {
        ifstream file(path);
        char ch;

        if (!file.is_open())
        {
            cout << "Error opening file" << endl;
            return;
        }

        while (file.get(ch))
        {
            cout << ch;
        }

        file.close();
        cout << endl;
    }
};

class ASCIIFile : public File
{
public:
    void Display(const char* path) override
    {
        ifstream file(path, ios::binary);
        char ch;

        if (!file.is_open())
        {
            cout << "Error opening file" << endl;
            return;
        }

        while (file.get(ch))
        {
            cout << (int)(unsigned char)ch << " ";
        }

        file.close();
        cout << endl;
    }
};

class BinaryFile : public File
{
public:
    void Display(const char* path) override
    {
        ifstream file(path, ios::binary);
        char ch;

        if (!file.is_open())
        {
            cout << "Error opening file" << endl;
            return;
        }

        while (file.get(ch))
        {
            for (int i = 7; i >= 0; i--)
            {
                cout << (((unsigned char)ch >> i) & 1);
            }

            cout << " ";
        }

        file.close();
        cout << endl;
    }
};

class TextFile : public File
{
public:
    void Display(const char* path) override
    {
        File::Display(path);
    }
};

int main()
{
    ofstream out("test.txt");
    out << "Hello";
    out.close();

    File file;
    ASCIIFile ascii;
    BinaryFile binary;
    TextFile text;

    File* ptr;

    cout << "Original file:" << endl;
    ptr = &file;
    ptr->Display("test.txt");

    cout << "ASCII format:" << endl;
    ptr = &ascii;
    ptr->Display("test.txt");

    cout << "Binary format:" << endl;
    ptr = &binary;
    ptr->Display("test.txt");

    cout << "Text format:" << endl;
    ptr = &text;
    ptr->Display("test.txt");

    return 0;
}