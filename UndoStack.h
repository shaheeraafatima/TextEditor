#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include "Document.h"

struct UndoLine
{
    char* line;
    UndoLine* next;
};

// One edit. Only the lines that were touched are stored:
// the oldCount lines starting at 'position' were replaced
// by newCount lines (either count can be 0).
struct UndoNode
{
    int position;

    UndoLine* oldLines;
    int oldCount;

    UndoLine* newLines;
    int newCount;

    UndoNode* next;     // older edit
    UndoNode* prev;     // newer edit
};

class UndoStack
{
private:
    // The oldest edits are dropped when the history gets longer
    static const int MAX_HISTORY = 200;

    UndoNode* undoTop;      // newest edit
    UndoNode* undoBottom;   // oldest edit
    int undoCount;

    UndoNode* redoTop;

    // Copying is not allowed
    UndoStack(const UndoStack&);
    UndoStack& operator=(const UndoStack&);

    UndoLine* copyLines(const Document& doc, int position,
                        int count, int& copied);
    void deleteLines(UndoLine* first);
    void deleteNode(UndoNode* node);
    void clearStack(UndoNode*& top);
    bool sameLines(const UndoLine* first, const UndoLine* second) const;

    // Replace 'removeCount' lines at 'position' by the given lines
    void applyEdit(Document& doc, int position,
                   int removeCount, const UndoLine* lines);

    void push(UndoNode*& top, UndoNode* node);
    UndoNode* pop(UndoNode*& top);

    void pushUndo(UndoNode* node);
    UndoNode* popUndo();

public:
    UndoStack();
    ~UndoStack();

    // Call before an edit: saves only the 'count' lines that start at
    // 'position' (count 0 = lines will only be inserted there).
    UndoNode* recordBefore(const Document& doc, int position, int count);

    // Call after the edit: 'newCount' lines now start at the same position.
    // The edit is kept only if it really changed the document.
    void recordAfter(const Document& doc, UndoNode* pending, int newCount);

    // Return false when there is nothing to undo / redo
    bool undo(Document& doc);
    bool redo(Document& doc);

    void clearHistory();
};

#endif