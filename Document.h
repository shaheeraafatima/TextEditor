#ifndef DOCUMENT_H
#define DOCUMENT_H

struct Node
{
    char* line;
    Node* next;
    Node* prev;
};

class Document
{
private:
    Node* head;
    Node* tail;
    int totalLines;

    // Remembers the line that was reached last, so that a neighbouring
    // line (previous / next) can be found in a single step.
    mutable Node* cursor;
    mutable int cursorPos;

    char* currentFile;
    bool hasFile;
    bool modified;

    // Copying a document is not allowed
    Document(const Document&);
    Document& operator=(const Document&);

    // Find the node of a line (1-based), NULL if invalid.
    // Starts from the closest of: head, tail, last visited line.
    Node* getNode(int position) const;

    // Unlink and free a node that is already known: O(1), because the
    // previous and next lines are reached through the node's own pointers.
    void unlinkNode(Node* node);

    // Write document contents into a file
    bool writeFile(const char* filename);

    // Search and replace helpers
    bool matchAt(const char* text, const char* pattern, int position) const;
    int countMatchesInLine(const char* text, const char* pattern) const;
    void replaceAt(Node* current, int position,
                   int oldLength, const char* newText);

public:
    Document();
    ~Document();

    // ---------- Line operations ----------
    bool insertLine(int position, const char* text);
    bool deleteLine(int position);
    bool deleteRange(int start, int end);

    // Blank = empty or only spaces / tabs
    bool findBlankLines(int& first, int& last) const;
    int removeBlankLines();
    char* getLine(int position);
    bool setLine(int position, const char* newText);

    // ---------- Display and counting ----------
    void display(int start, int end, bool numbered) const;

    // Same range, printed from the last line back to the first
    void displayReverse(int start, int end, bool numbered) const;
    int countLines() const;
    int countCharacters() const;

    // Gives read-only access to the first line (used by undo/redo)
    const Node* getHead() const;

    // Read-only access to the node of a line (1-based), NULL if invalid
    const Node* getLineNode(int position) const;

    // ---------- Text editing ----------
    bool insertText(int lineNumber, int position, const char* text);
    bool deleteChars(int lineNumber, int start, int end);
    bool deleteWord(int lineNumber, int wordNumber);

    // ---------- Search and replace ----------
    int searchText(const char* pattern) const;
    int countMatches(const char* pattern) const;

    // Line number holding the selected occurrence (0 if there is none)
    int findOccurrenceLine(const char* pattern, int selected) const;

    // First and last line that contain the pattern (false if none)
    bool findMatchLines(const char* pattern, int& first, int& last) const;
    bool replaceOccurrence(const char* oldText, const char* newText,
                           int selected);
    int replaceAll(const char* oldText, const char* newText);

    // ---------- Document and file operations ----------
    void clearDocument();
    void createDocument();
    bool openDocument(const char* filename);
    bool saveDocument();
    bool saveAs(const char* filename);

    bool hasFileName() const;
    const char* getFileName() const;
    bool isModified() const;
};

#endif