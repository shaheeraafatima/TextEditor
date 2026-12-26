#include "TextUtils.h"
#include <iostream>
using namespace std;

int TextUtils::length(const char* text)
{
    int count = 0;

    while (text[count] != '\0')
        count++;

    return count;
}

char* TextUtils::copyText(const char* text)
{
    int len = length(text);

    char* newText = new char[len + 1];

    for (int i = 0; i <= len; i++)
        newText[i] = text[i];

    return newText;
}

char* TextUtils::copyRange(const char* text, int start, int end)
{
    char* result = new char[end - start + 1];
    int j = 0;

    for (int i = start; i < end; i++)
        result[j++] = text[i];

    result[j] = '\0';

    return result;
}

bool TextUtils::isSpace(char ch)
{
    return ch == ' ' || ch == '\t';
}

char TextUtils::toLower(char ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return (char)(ch + ('a' - 'A'));

    return ch;
}

bool TextUtils::equals(const char* first, const char* second)
{
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0' &&
           first[i] == second[i])
    {
        i++;
    }

    return first[i] == second[i];
}

bool TextUtils::equalsIgnoreCase(const char* first, const char* second)
{
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0' &&
           toLower(first[i]) == toLower(second[i]))
    {
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

bool TextUtils::isNumber(const char* text)
{
    int len = length(text);

    if (len < 1 || len > 9)
        return false;

    for (int i = 0; i < len; i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
    }

    return true;
}

int TextUtils::toNumber(const char* text)
{
    int value = 0;

    for (int i = 0; text[i] != '\0'; i++)
        value = value * 10 + (text[i] - '0');

    return value;
}

char* TextUtils::readInput(bool& gotInput)
{
    int capacity = 16;
    int size = 0;

    char* text = new char[capacity];
    char ch;

    gotInput = false;

    while (cin.get(ch))
    {
        gotInput = true;

        if (ch == '\n')
            break;

        if (ch == '\r')
            continue;

        if (size == capacity - 1)
        {
            capacity *= 2;

            char* temp = new char[capacity];

            for (int i = 0; i < size; i++)
                temp[i] = text[i];

            delete[] text;
            text = temp;
        }

        text[size++] = ch;
    }

    text[size] = '\0';

    return text;
}
