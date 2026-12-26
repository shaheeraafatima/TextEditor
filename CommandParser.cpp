#include "CommandParser.h"
#include "TextUtils.h"
#include <iostream>
using namespace std;

CommandParser::CommandParser()
{
    line = NULL;
    tokens = NULL;
    starts = NULL;
    tokenCount = 0;
}

CommandParser::~CommandParser()
{
    clear();
}

void CommandParser::clear()
{
    for (int i = 0; i < tokenCount; i++)
        delete[] tokens[i];

    delete[] tokens;
    delete[] starts;
    delete[] line;

    tokens = NULL;
    starts = NULL;
    line = NULL;
    tokenCount = 0;
}

bool CommandParser::nextToken(int& pos, int& rawStart,
                              int& textStart, int& textEnd) const
{
    while (line[pos] != '\0' && TextUtils::isSpace(line[pos]))
        pos++;

    if (line[pos] == '\0')
        return false;

    rawStart = pos;

    if (line[pos] == '"')
    {
        
        pos++;
        textStart = pos;

        while (line[pos] != '\0' && line[pos] != '"')
            pos++;

        textEnd = pos;

        if (line[pos] == '"')
            pos++;
    }
    else
    {
        
        textStart = pos;

        while (line[pos] != '\0' && !TextUtils::isSpace(line[pos]))
            pos++;

        textEnd = pos;
    }

    return true;
}

void CommandParser::parse(const char* input)
{
    clear();

    line = TextUtils::copyText(input);

    int pos = 0;
    int rawStart = 0;
    int textStart = 0;
    int textEnd = 0;
    int total = 0;

 
    while (nextToken(pos, rawStart, textStart, textEnd))
        total++;

    if (total == 0)
        return;

    tokens = new char*[total];
    starts = new int[total];

    pos = 0;

   
    while (tokenCount < total &&
           nextToken(pos, rawStart, textStart, textEnd))
    {
        tokens[tokenCount] = TextUtils::copyRange(line, textStart, textEnd);
        starts[tokenCount] = rawStart;
        tokenCount++;
    }
}

int CommandParser::count() const
{
    return tokenCount;
}

const char* CommandParser::token(int index) const
{
    if (index < 0 || index >= tokenCount)
        return NULL;

    return tokens[index];
}

char* CommandParser::rest(int index) const
{
    if (index < 0 || index >= tokenCount)
        return TextUtils::copyText("");

    int start = starts[index];
    int end = TextUtils::length(line);


    while (end > start && TextUtils::isSpace(line[end - 1]))
        end--;

    
    if (end - start >= 2 && line[start] == '"' && line[end - 1] == '"')
    {
        start++;
        end--;
    }

    return TextUtils::copyRange(line, start, end);
}
