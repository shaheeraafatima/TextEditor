#include "UndoStack.h"
#include "TextUtils.h"
#include <iostream>
using namespace std;

UndoStack::UndoStack()
{
    undoTop = NULL;
    undoBottom = NULL;
    undoCount = 0;
    redoTop = NULL;
}

UndoStack::~UndoStack()
{
    clearHistory();
}

// Copy 'count' lines starting at 'position' (copied = lines really found)
UndoLine* UndoStack::copyLines(const Document& doc, int position,
                               int count, int& copied)
{
    UndoLine* first = NULL;
    UndoLine* last = NULL;
    const Node* source = NULL;

    copied = 0;

    if (count > 0)
        source = doc.getLineNode(position);

    while (source != NULL && copied < count)
    {
        UndoLine* newLine = new UndoLine;

        newLine->line = TextUtils::copyText(source->line);
        newLine->next = NULL;

        if (first == NULL)
            first = newLine;
        else
            last->next = newLine;

        last = newLine;
        copied++;
        source = source->next;
    }

    return first;
}

void UndoStack::deleteLines(UndoLine* first)
{
    while (first != NULL)
    {
        UndoLine* temp = first;
        first = first->next;

        delete[] temp->line;
        delete temp;
    }
}

void UndoStack::deleteNode(UndoNode* node)
{
    if (node == NULL)
        return;

    deleteLines(node->oldLines);
    deleteLines(node->newLines);

    delete node;
}

void UndoStack::clearStack(UndoNode*& top)
{
    while (top != NULL)
    {
        UndoNode* temp = top;
        top = top->next;

        deleteNode(temp);
    }
}

bool UndoStack::sameLines(const UndoLine* first,
                          const UndoLine* second) const
{
    while (first != NULL && second != NULL)
    {
        if (!TextUtils::equals(first->line, second->line))
            return false;

        first = first->next;
        second = second->next;
    }

    return first == NULL && second == NULL;
}

// Replace 'removeCount' lines at 'position' by the given lines.
// Lines that exist on both sides are overwritten in place; only the
// difference in line count causes nodes to be added or removed.
void UndoStack::applyEdit(Document& doc, int position,
                          int removeCount, const UndoLine* lines)
{
    int current = position;
    int replaced = 0;

    while (replaced < removeCount && lines != NULL)
    {
        doc.setLine(current, lines->line);

        lines = lines->next;
        replaced++;
        current++;
    }

    if (replaced < removeCount)
        doc.deleteRange(current, position + removeCount - 1);

    while (lines != NULL)
    {
        doc.insertLine(current, lines->line);

        lines = lines->next;
        current++;
    }
}

void UndoStack::push(UndoNode*& top, UndoNode* node)
{
    node->prev = NULL;
    node->next = top;

    if (top != NULL)
        top->prev = node;

    top = node;
}

UndoNode* UndoStack::pop(UndoNode*& top)
{
    if (top == NULL)
        return NULL;

    UndoNode* node = top;

    top = top->next;

    if (top != NULL)
        top->prev = NULL;

    node->next = NULL;
    node->prev = NULL;

    return node;
}

void UndoStack::pushUndo(UndoNode* node)
{
    push(undoTop, node);

    if (undoBottom == NULL)
        undoBottom = node;

    undoCount++;

   
    while (undoCount > MAX_HISTORY)
    {
        UndoNode* oldest = undoBottom;

        undoBottom = oldest->prev;

        if (undoBottom != NULL)
            undoBottom->next = NULL;
        else
            undoTop = NULL;

        deleteNode(oldest);
        undoCount--;
    }
}

UndoNode* UndoStack::popUndo()
{
    UndoNode* node = pop(undoTop);

    if (node != NULL)
    {
        undoCount--;

        if (undoTop == NULL)
            undoBottom = NULL;
    }

    return node;
}

UndoNode* UndoStack::recordBefore(const Document& doc, int position,
                                  int count)
{
    UndoNode* node = new UndoNode;

    node->position = position;
    node->oldLines = copyLines(doc, position, count, node->oldCount);
    node->newLines = NULL;
    node->newCount = 0;
    node->next = NULL;
    node->prev = NULL;

    return node;
}

void UndoStack::recordAfter(const Document& doc, UndoNode* pending,
                            int newCount)
{
    if (pending == NULL)
        return;

    pending->newLines = copyLines(doc, pending->position,
                                  newCount, pending->newCount);

  
    if (pending->oldCount == pending->newCount &&
        sameLines(pending->oldLines, pending->newLines))
    {
        deleteNode(pending);
        return;
    }

    pushUndo(pending);

   
    clearStack(redoTop);
}

bool UndoStack::undo(Document& doc)
{
    UndoNode* node = popUndo();

    if (node == NULL)
        return false;

    applyEdit(doc, node->position, node->newCount, node->oldLines);

    push(redoTop, node);

    return true;
}

bool UndoStack::redo(Document& doc)
{
    UndoNode* node = pop(redoTop);

    if (node == NULL)
        return false;

    applyEdit(doc, node->position, node->oldCount, node->newLines);

    pushUndo(node);

    return true;
}

void UndoStack::clearHistory()
{
    clearStack(undoTop);
    clearStack(redoTop);

    undoBottom = NULL;
    undoCount = 0;
}