#include "Document.h"
#include "TextUtils.h"
#include <iostream>
#include <fstream>
using namespace std;

// Read a line from a file dynamically
static char* readFileLine(ifstream& file, bool& foundLine)
{
    int capacity = 16;
    int size = 0;

    char* text = new char[capacity];
    char ch;

    foundLine = false;

    while (file.get(ch))
    {
        foundLine = true;

        if (ch == '\n')
            break;

        if (size == capacity - 1)
        {
            capacity *= 2;

            char* temp = new char[capacity];

            for (int i = 0; i < size; i++)
                temp[i] = text[i];

            delete[] text;
            text = temp;
        }

        if (ch != '\r')
            text[size++] = ch;
    }

    text[size] = '\0';

    return text;
}

// A line is blank when it is empty or contains only spaces / tabs
static bool isBlankLine(const char* text)
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (!TextUtils::isSpace(text[i]))
            return false;
    }

    return true;
}

Document::Document()
{
    head = NULL;
    tail = NULL;
    totalLines = 0;

    cursor = NULL;
    cursorPos = 0;

    currentFile = NULL;
    hasFile = false;
    modified = false;
}

Document::~Document()
{
    clearDocument();

    delete[] currentFile;
}

// private helpers

Node* Document::getNode(int position) const
{
    if (position < 1 || position > totalLines)
        return NULL;

    
    Node* node = head;
    int index = 1;
    int best = position - 1;

    if (totalLines - position < best)
    {
        node = tail;
        index = totalLines;
        best = totalLines - position;
    }

    if (cursor != NULL)
    {
        int distance = position - cursorPos;

        if (distance < 0)
            distance = -distance;

        if (distance < best)
        {
            node = cursor;
            index = cursorPos;
        }
    }

    while (index < position)
    {
        node = node->next;
        index++;
    }

    while (index > position)
    {
        node = node->prev;
        index--;
    }

    cursor = node;
    cursorPos = position;

    return node;
}

// Unlink and free a node using only its own prev / next pointers
void Document::unlinkNode(Node* node)
{
    Node* before = node->prev;
    Node* after = node->next;

    if (before != NULL)
        before->next = after;
    else
        head = after;

    if (after != NULL)
        after->prev = before;
    else
        tail = before;

    delete[] node->line;
    delete node;

    totalLines--;
    modified = true;

    
    cursor = NULL;
    cursorPos = 0;
}

// Write document contents into a file
bool Document::writeFile(const char* filename)
{
    ofstream file(filename);

    if (!file)
        return false;

    Node* temp = head;

    while (temp != NULL)
    {
        file << temp->line << '\n';
        temp = temp->next;
    }

    file.close();

    return !file.fail();
}

// Check whether pattern starts at a given position in text
bool Document::matchAt(const char* text, const char* pattern,
                       int position) const
{
    int i = 0;

    while (pattern[i] != '\0')
    {
        if (text[position + i] == '\0' ||
            text[position + i] != pattern[i])
            return false;

        i++;
    }

    return true;
}

// Count non-overlapping matches in one line
int Document::countMatchesInLine(const char* text,
                                 const char* pattern) const
{
    int textLength = TextUtils::length(text);
    int patternLength = TextUtils::length(pattern);
    int matches = 0;

    if (patternLength == 0)
        return 0;

    int i = 0;

    while (i <= textLength - patternLength)
    {
        if (matchAt(text, pattern, i))
        {
            matches++;
            i += patternLength;
        }
        else
        {
            i++;
        }
    }

    return matches;
}

// Replace one occurrence in a line using zero-based position
void Document::replaceAt(Node* current, int position,
                         int oldLength, const char* newText)
{
    int lineLength = TextUtils::length(current->line);
    int newLength = TextUtils::length(newText);
    int updatedLength = lineLength - oldLength + newLength;

    char* updatedLine = new char[updatedLength + 1];
    int j = 0;

    
    for (int i = 0; i < position; i++)
        updatedLine[j++] = current->line[i];


    for (int i = 0; i < newLength; i++)
        updatedLine[j++] = newText[i];

    
    for (int i = position + oldLength; i < lineLength; i++)
        updatedLine[j++] = current->line[i];

    updatedLine[j] = '\0';

    delete[] current->line;
    current->line = updatedLine;
}


// LINE OPERATIONS
// Insert a line at a specific position
bool Document::insertLine(int position, const char* text)
{
    if (position < 1 || position > totalLines + 1)
        return false;

    Node* newNode = new Node;

    newNode->line = TextUtils::copyText(text);
    newNode->next = NULL;
    newNode->prev = NULL;

    if (position == 1)
    {
        newNode->next = head;

        if (head != NULL)
            head->prev = newNode;
        else
            tail = newNode;

        head = newNode;
    }
    else if (position == totalLines + 1)
    {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    else
    {
        Node* before = getNode(position - 1);
        Node* after = before->next;

        newNode->prev = before;
        newNode->next = after;
        before->next = newNode;
        after->prev = newNode;
    }

    totalLines++;
    modified = true;

    cursor = newNode;
    cursorPos = position;

    return true;
}

// Delete one line
bool Document::deleteLine(int position)
{
    if (position < 1 || position > totalLines)
        return false;

    Node* temp = getNode(position);
    Node* before = temp->prev;

    unlinkNode(temp);

    
    if (before != NULL)
    {
        cursor = before;
        cursorPos = position - 1;
    }
    else if (head != NULL)
    {
        cursor = head;
        cursorPos = 1;
    }

    return true;
}

// Delete a range of lines (one lookup, then one pass through the range)
bool Document::deleteRange(int start, int end)
{
    if (start < 1 || end > totalLines || start > end)
        return false;

    int count = end - start + 1;

    Node* current = getNode(start);
    Node* before = current->prev;

    for (int i = 0; i < count; i++)
    {
        Node* temp = current;
        current = current->next;

        delete[] temp->line;
        delete temp;
    }

    Node* after = current;

    if (before != NULL)
        before->next = after;
    else
        head = after;

    if (after != NULL)
        after->prev = before;
    else
        tail = before;

    totalLines -= count;
    modified = true;

    if (before != NULL)
    {
        cursor = before;
        cursorPos = start - 1;
    }
    else if (after != NULL)
    {
        cursor = after;
        cursorPos = 1;
    }
    else
    {
        cursor = NULL;
        cursorPos = 0;
    }

    return true;
}

// First and last blank line of the document
bool Document::findBlankLines(int& first, int& last) const
{
    first = 0;
    last = 0;

    const Node* current = head;
    int lineNumber = 1;

    while (current != NULL)
    {
        if (isBlankLine(current->line))
        {
            if (first == 0)
                first = lineNumber;

            last = lineNumber;
        }

        current = current->next;
        lineNumber++;
    }

    return first != 0;
}

// Remove every blank line in one pass. Each node is unlinked through
// its own pointers, so no search for a predecessor is needed.
int Document::removeBlankLines()
{
    int removed = 0;
    Node* current = head;

    while (current != NULL)
    {
        Node* following = current->next;

        if (isBlankLine(current->line))
        {
            unlinkNode(current);
            removed++;
        }

        current = following;
    }

    return removed;
}

// Access a particular line
char* Document::getLine(int position)
{
    Node* temp = getNode(position);

    if (temp == NULL)
        return NULL;

    return temp->line;
}

// Update a particular line
bool Document::setLine(int position, const char* newText)
{
    Node* temp = getNode(position);

    if (temp == NULL)
        return false;

    char* replacement = TextUtils::copyText(newText);

    delete[] temp->line;
    temp->line = replacement;

    modified = true;

    return true;
}

// =========================================
// DISPLAY AND COUNTING
// =========================================

// Display lines start..end, with or without line numbers
void Document::display(int start, int end, bool numbered) const
{
    if (head == NULL)
    {
        cout << "Document is empty!\n";
        return;
    }

    if (start < 1)
        start = 1;

    if (end > totalLines)
        end = totalLines;

    Node* temp = getNode(start);

    for (int number = start; number <= end && temp != NULL; number++)
    {
        if (numbered)
            cout << number << ". ";

        cout << temp->line << '\n';

        temp = temp->next;
    }
}

// Display lines end..start (last line first)
void Document::displayReverse(int start, int end, bool numbered) const
{
    if (head == NULL)
    {
        cout << "Document is empty!\n";
        return;
    }

    if (start < 1)
        start = 1;

    if (end > totalLines)
        end = totalLines;

    Node* temp = getNode(end);

    for (int number = end; number >= start && temp != NULL; number--)
    {
        if (numbered)
            cout << number << ". ";

        cout << temp->line << '\n';

        temp = temp->prev;
    }
}

int Document::countLines() const
{
    return totalLines;
}

int Document::countCharacters() const
{
    int count = 0;
    Node* temp = head;

    while (temp != NULL)
    {
        count += TextUtils::length(temp->line);
        temp = temp->next;
    }

    return count;
}

const Node* Document::getHead() const
{
    return head;
}

const Node* Document::getLineNode(int position) const
{
    return getNode(position);
}

// =========================================
// TEXT EDITING
// =========================================

// Insert text at a specified character position (1 to length + 1)
bool Document::insertText(int lineNumber, int position, const char* text)
{
    char* oldText = getLine(lineNumber);

    if (oldText == NULL)
        return false;

    int oldLength = TextUtils::length(oldText);

    if (position < 1 || position > oldLength + 1)
        return false;

    int newLength = TextUtils::length(text);

    char* result = new char[oldLength + newLength + 1];

    int i = 0;


    while (i < position - 1)
    {
        result[i] = oldText[i];
        i++;
    }


    for (int j = 0; j < newLength; j++)
        result[i++] = text[j];

    
    for (int j = position - 1; j < oldLength; j++)
        result[i++] = oldText[j];

    result[i] = '\0';

    setLine(lineNumber, result);

    delete[] result;

    return true;
}

// Delete characters start..end (1-based, inclusive) from a line
bool Document::deleteChars(int lineNumber, int start, int end)
{
    char* oldText = getLine(lineNumber);

    if (oldText == NULL)
        return false;

    int len = TextUtils::length(oldText);

    if (start < 1 || end > len || start > end)
        return false;

    int newLength = len - (end - start + 1);

    char* result = new char[newLength + 1];

    int j = 0;

    for (int i = 0; i < len; i++)
    {
        if (i < start - 1 || i >= end)
            result[j++] = oldText[i];
    }

    result[j] = '\0';

    setLine(lineNumber, result);

    delete[] result;

    return true;
}

// Delete the Nth word of a line
bool Document::deleteWord(int lineNumber, int wordNumber)
{
    char* oldText = getLine(lineNumber);

    if (oldText == NULL || wordNumber < 1)
        return false;

    int len = TextUtils::length(oldText);

    int currentWord = 0;
    int i = 0;
    int start = 0;
    int end = 0;
    bool found = false;

    
    while (i < len)
    {
        while (i < len && TextUtils::isSpace(oldText[i]))
            i++;

        if (i >= len)
            break;

        currentWord++;

        int wordStart = i;

        while (i < len && !TextUtils::isSpace(oldText[i]))
            i++;

        int wordEnd = i;

        if (currentWord == wordNumber)
        {
            start = wordStart + 1;
            end = wordEnd;

           
            if (i < len)
                end++;

       
            else if (wordStart > 0)
                start--;

            found = true;
            break;
        }
    }

    if (!found)
        return false;

    return deleteChars(lineNumber, start, end);
}

// =========================================
// SEARCH AND REPLACE
// =========================================

// Print every non-overlapping occurrence, return how many were found
int Document::searchText(const char* pattern) const
{
    int patternLength = TextUtils::length(pattern);

    if (patternLength == 0)
        return 0;

    Node* current = head;
    int lineNumber = 1;
    int totalMatches = 0;

    while (current != NULL)
    {
        int lineLength = TextUtils::length(current->line);
        int position = 0;

        while (position <= lineLength - patternLength)
        {
            if (matchAt(current->line, pattern, position))
            {
                cout << "Found at Line " << lineNumber
                     << ", Column " << position + 1 << endl;

                totalMatches++;
                position += patternLength;
            }
            else
            {
                position++;
            }
        }

        current = current->next;
        lineNumber++;
    }

    return totalMatches;
}

// Count all non-overlapping occurrences in the document
int Document::countMatches(const char* pattern) const
{
    int total = 0;
    Node* current = head;

    while (current != NULL)
    {
        total += countMatchesInLine(current->line, pattern);
        current = current->next;
    }

    return total;
}

// Line number that holds the selected occurrence (0 if there is none)
int Document::findOccurrenceLine(const char* pattern, int selected) const
{
    if (TextUtils::length(pattern) == 0 || selected < 1)
        return 0;

    const Node* current = head;
    int lineNumber = 1;
    int seen = 0;

    while (current != NULL)
    {
        seen += countMatchesInLine(current->line, pattern);

        if (seen >= selected)
            return lineNumber;

        current = current->next;
        lineNumber++;
    }

    return 0;
}

// First and last line that contain the pattern
bool Document::findMatchLines(const char* pattern, int& first,
                              int& last) const
{
    first = 0;
    last = 0;

    const Node* current = head;
    int lineNumber = 1;

    while (current != NULL)
    {
        if (countMatchesInLine(current->line, pattern) > 0)
        {
            if (first == 0)
                first = lineNumber;

            last = lineNumber;
        }

        current = current->next;
        lineNumber++;
    }

    return first != 0;
}

// Replace one selected occurrence (1-based) in the whole document
bool Document::replaceOccurrence(const char* oldText,
                                 const char* newText, int selected)
{
    int oldLength = TextUtils::length(oldText);

    if (oldLength == 0 || selected < 1)
        return false;

    Node* current = head;
    int occurrence = 0;

    while (current != NULL)
    {
        int lineLength = TextUtils::length(current->line);
        int position = 0;

        while (position <= lineLength - oldLength)
        {
            if (matchAt(current->line, oldText, position))
            {
                occurrence++;

                if (occurrence == selected)
                {
                    replaceAt(current, position, oldLength, newText);
                    modified = true;
                    return true;
                }

                position += oldLength;
            }
            else
            {
                position++;
            }
        }

        current = current->next;
    }

    return false;
}

// Replace every non-overlapping occurrence, return how many
int Document::replaceAll(const char* oldText, const char* newText)
{
    int oldLength = TextUtils::length(oldText);

    if (oldLength == 0)
        return 0;

    int newLength = TextUtils::length(newText);
    int totalReplacements = 0;
    Node* current = head;

    while (current != NULL)
    {
        int lineLength = TextUtils::length(current->line);
        int matches = countMatchesInLine(current->line, oldText);

        if (matches > 0)
        {
            int updatedLength =
                lineLength + matches * (newLength - oldLength);

            char* updatedLine = new char[updatedLength + 1];

            int i = 0;
            int j = 0;

            while (i < lineLength)
            {
                if (i <= lineLength - oldLength &&
                    matchAt(current->line, oldText, i))
                {
                    for (int k = 0; k < newLength; k++)
                        updatedLine[j++] = newText[k];

                    i += oldLength;
                    totalReplacements++;
                }
                else
                {
                    updatedLine[j++] = current->line[i];
                    i++;
                }
            }

            updatedLine[j] = '\0';

            delete[] current->line;
            current->line = updatedLine;
        }

        current = current->next;
    }

    if (totalReplacements > 0)
        modified = true;

    return totalReplacements;
}

// =========================================
// DOCUMENT AND FILE OPERATIONS
// =========================================

// Clear all document lines
void Document::clearDocument()
{
    if (totalLines > 0)
        modified = true;

    while (head != NULL)
    {
        Node* temp = head;
        head = head->next;

        delete[] temp->line;
        delete temp;
    }

    tail = NULL;
    totalLines = 0;

    cursor = NULL;
    cursorPos = 0;
}

// Start a new, empty and unnamed document
void Document::createDocument()
{
    clearDocument();

    if (currentFile != NULL)
    {
        delete[] currentFile;
        currentFile = NULL;
    }

    hasFile = false;
    modified = false;
}

// Open an existing document (the old one is kept if opening fails)
bool Document::openDocument(const char* filename)
{
    ifstream file(filename);

    if (!file)
        return false;

    clearDocument();

    bool foundLine;

    while (true)
    {
        char* text = readFileLine(file, foundLine);

        if (!foundLine)
        {
            delete[] text;
            break;
        }

        insertLine(totalLines + 1, text);

        delete[] text;
    }

    file.close();

    if (currentFile != NULL)
        delete[] currentFile;

    currentFile = TextUtils::copyText(filename);
    hasFile = true;
    modified = false;

    return true;
}

// Save document in current filename
bool Document::saveDocument()
{
    if (!hasFile)
        return false;

    if (writeFile(currentFile))
    {
        modified = false;
        return true;
    }

    return false;
}

// Save document under a new filename
bool Document::saveAs(const char* filename)
{
    if (!writeFile(filename))
        return false;

    if (currentFile != NULL)
        delete[] currentFile;

    currentFile = TextUtils::copyText(filename);

    hasFile = true;
    modified = false;

    return true;
}

bool Document::hasFileName() const
{
    return hasFile;
}

const char* Document::getFileName() const
{
    return currentFile;
}

bool Document::isModified() const
{
    return modified;
}