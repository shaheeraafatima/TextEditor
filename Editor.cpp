#include "Editor.h"
#include "TextUtils.h"
#include <iostream>
using namespace std;

// Print a usage message
static void printUsage(const char* usage)
{
    cout << "Usage: " << usage << endl;
}

Editor::Editor()
{
    running = true;
    currentLine = 0;
}

// =========================================
// MAIN LOOP
// =========================================

void Editor::printPrompt() const
{
    cout << "[";

    if (doc.hasFileName())
        cout << doc.getFileName();
    else
        cout << "untitled";

   
    if (doc.isModified())
        cout << "*";

    cout << "]> ";
}

void Editor::run()
{
    cout << "================================\n";
    cout << "          TEXT EDITOR\n";
    cout << "================================\n";
    cout << "Type 'help' to see the list of commands.\n\n";

    while (running)
    {
        printPrompt();

        bool gotInput;
        char* input = TextUtils::readInput(gotInput);

     
        if (!gotInput)
        {
            delete[] input;
            cout << "\nInput ended. Exiting Text Editor...\n";
            break;
        }

        CommandParser cmd;
        cmd.parse(input);

        delete[] input;

        execute(cmd);
    }
}

void Editor::execute(const CommandParser& cmd)
{
    if (cmd.count() == 0)
        return;

    
    char* name = TextUtils::copyText(cmd.token(0));
    int len = TextUtils::length(name);
    bool force = false;

    if (len > 1 && name[len - 1] == '!')
    {
        force = true;
        name[len - 1] = '\0';
    }

    if (TextUtils::equalsIgnoreCase(name, "new"))
        cmdNew(force);
    else if (TextUtils::equalsIgnoreCase(name, "open"))
        cmdOpen(cmd, force);
    else if (TextUtils::equalsIgnoreCase(name, "save"))
        cmdSave();
    else if (TextUtils::equalsIgnoreCase(name, "saveas"))
        cmdSaveAs(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "status"))
        cmdStatus();
    else if (TextUtils::equalsIgnoreCase(name, "exit") ||
             TextUtils::equalsIgnoreCase(name, "quit"))
        cmdExit(force);

    else if (TextUtils::equalsIgnoreCase(name, "show"))
        cmdShow(cmd, true);
    else if (TextUtils::equalsIgnoreCase(name, "print"))
        cmdShow(cmd, false);
    else if (TextUtils::equalsIgnoreCase(name, "reverse"))
        cmdReverse(cmd, true);
    else if (TextUtils::equalsIgnoreCase(name, "rprint"))
        cmdReverse(cmd, false);
    else if (TextUtils::equalsIgnoreCase(name, "next"))
        cmdNext();
    else if (TextUtils::equalsIgnoreCase(name, "prev"))
        cmdPrev();
    else if (TextUtils::equalsIgnoreCase(name, "goto"))
        cmdGoto(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "removeblank"))
        cmdRemoveBlank();
    else if (TextUtils::equalsIgnoreCase(name, "lines"))
        cmdLines();
    else if (TextUtils::equalsIgnoreCase(name, "chars"))
        cmdChars();

    else if (TextUtils::equalsIgnoreCase(name, "append"))
        cmdAppend(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "insert"))
        cmdInsert(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "insertlines"))
        cmdInsertLines(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "type"))
        cmdType(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "setline"))
        cmdSetLine(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "delete"))
        cmdDelete(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "clear"))
        cmdClear();

    else if (TextUtils::equalsIgnoreCase(name, "inserttext"))
        cmdInsertText(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "deletechar"))
        cmdDeleteChar(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "deleteword"))
        cmdDeleteWord(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "deletechars"))
        cmdDeleteChars(cmd);

    else if (TextUtils::equalsIgnoreCase(name, "find"))
        cmdFind(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "replace"))
        cmdReplace(cmd);
    else if (TextUtils::equalsIgnoreCase(name, "replaceall"))
        cmdReplaceAll(cmd);

    else if (TextUtils::equalsIgnoreCase(name, "undo"))
        cmdUndo();
    else if (TextUtils::equalsIgnoreCase(name, "redo"))
        cmdRedo();

    else if (TextUtils::equalsIgnoreCase(name, "help"))
        cmdHelp();
    else
        cout << "Unknown command '" << cmd.token(0)
             << "'. Type 'help' to see the list of commands.\n";

    delete[] name;
}

bool Editor::readNumber(const CommandParser& cmd, int index,
                        int& value) const
{
    const char* text = cmd.token(index);

    if (text == NULL || !TextUtils::isNumber(text))
        return false;

    value = TextUtils::toNumber(text);

    return true;
}

void Editor::readLines(int position, int count)
{
    UndoNode* previousState = history.recordBefore(doc, position, 0);

    int inserted = 0;

    if (count < 0)
        cout << "Enter your text. Type END on a separate line to finish.\n";

    while (count < 0 || inserted < count)
    {
        if (count >= 0)
            cout << "Enter line " << inserted + 1 << ": ";

        bool gotInput;
        char* text = TextUtils::readInput(gotInput);

        if (!gotInput)
        {
            delete[] text;
            break;
        }

        if (count < 0 && TextUtils::equals(text, "END"))
        {
            delete[] text;
            break;
        }

        doc.insertLine(position + inserted, text);
        inserted++;

        delete[] text;
    }

    history.recordAfter(doc, previousState, inserted);

    cout << inserted << " line(s) inserted.\n";
}

// =========================================
// FILE COMMANDS
// =========================================

void Editor::cmdNew(bool force)
{
    if (doc.isModified() && !force)
    {
        cout << "Document has unsaved changes. "
             << "Use 'save' first or 'new!' to discard them.\n";
        return;
    }

    doc.createDocument();
    history.clearHistory();
    currentLine = 0;

    cout << "New document created!\n";
    cout << "Use 'append <text>' or 'type' to add text.\n";
}

void Editor::cmdOpen(const CommandParser& cmd, bool force)
{
    char* filename = cmd.rest(1);

    if (TextUtils::length(filename) == 0)
    {
        printUsage("open <filename>");
        delete[] filename;
        return;
    }

    if (doc.isModified() && !force)
    {
        cout << "Document has unsaved changes. "
             << "Use 'save' first or 'open! <filename>' to discard them.\n";
        delete[] filename;
        return;
    }

    if (doc.openDocument(filename))
    {
        history.clearHistory();
        currentLine = 0;
        cout << "Document opened successfully! ("
             << doc.countLines() << " lines)\n";
    }
    else
    {
        cout << "Unable to open file!\n";
    }

    delete[] filename;
}

void Editor::cmdSave()
{
    if (!doc.hasFileName())
    {
        cout << "No filename assigned.\n";
        cout << "Please use: saveas <filename>\n";
        return;
    }

    if (doc.saveDocument())
        cout << "Document saved successfully!\n";
    else
        cout << "Unable to save file!\n";
}

void Editor::cmdSaveAs(const CommandParser& cmd)
{
    char* filename = cmd.rest(1);

    if (TextUtils::length(filename) == 0)
    {
        printUsage("saveas <filename>");
        delete[] filename;
        return;
    }

    if (doc.saveAs(filename))
        cout << "Document saved with new filename!\n";
    else
        cout << "Unable to save file!\n";

    delete[] filename;
}

void Editor::cmdStatus() const
{
    cout << "File       : ";

    if (doc.hasFileName())
        cout << doc.getFileName() << endl;
    else
        cout << "(not saved yet)\n";

    cout << "Lines      : " << doc.countLines() << endl;
    cout << "Characters : " << doc.countCharacters() << endl;

    if (doc.isModified())
        cout << "Document has unsaved changes.\n";
    else
        cout << "Document has no unsaved changes.\n";
}

void Editor::cmdExit(bool force)
{
    if (doc.isModified() && !force)
    {
        cout << "Document has unsaved changes. "
             << "Use 'save' first or 'exit!' to quit anyway.\n";
        return;
    }

    cout << "Exiting Text Editor...\n";
    running = false;
}

// =========================================
// DISPLAY COMMANDS
// =========================================

void Editor::cmdShow(const CommandParser& cmd, bool numbered) const
{
    const char* usage = numbered ? "show [line] [endLine]"
                                 : "print [line] [endLine]";

    int total = doc.countLines();
    int start = 1;
    int end = total;

    if (cmd.count() > 3)
    {
        printUsage(usage);
        return;
    }

    if (cmd.count() >= 2)
    {
        if (!readNumber(cmd, 1, start))
        {
            printUsage(usage);
            return;
        }

        end = start;

        if (cmd.count() == 3 && !readNumber(cmd, 2, end))
        {
            printUsage(usage);
            return;
        }
    }

    if (total == 0)
    {
        cout << "Document is empty!\n";
        return;
    }

    if (start < 1 || end > total || start > end)
    {
        cout << "Invalid line range! (document has "
             << total << " lines)\n";
        return;
    }

    doc.display(start, end, numbered);
}

void Editor::cmdReverse(const CommandParser& cmd, bool numbered) const
{
    const char* usage = numbered ? "reverse [line] [endLine]"
                                 : "rprint [line] [endLine]";

    int total = doc.countLines();
    int start = 1;
    int end = total;

    if (cmd.count() > 3)
    {
        printUsage(usage);
        return;
    }

    if (cmd.count() >= 2)
    {
        if (!readNumber(cmd, 1, start))
        {
            printUsage(usage);
            return;
        }

        end = start;

        if (cmd.count() == 3 && !readNumber(cmd, 2, end))
        {
            printUsage(usage);
            return;
        }
    }

    if (total == 0)
    {
        cout << "Document is empty!\n";
        return;
    }

    if (start < 1 || end > total || start > end)
    {
        cout << "Invalid line range! (document has "
             << total << " lines)\n";
        return;
    }

    doc.displayReverse(start, end, numbered);
}

void Editor::cmdLines() const
{
    cout << "Total Lines: " << doc.countLines() << endl;
}

void Editor::cmdChars() const
{
    cout << "Total Characters: " << doc.countCharacters() << endl;
}

// =========================================
// LINE COMMANDS
// =========================================

void Editor::cmdAppend(const CommandParser& cmd)
{
    char* text = cmd.rest(1);

    int position = doc.countLines() + 1;

    UndoNode* previousState = history.recordBefore(doc, position, 0);

    doc.insertLine(position, text);

    history.recordAfter(doc, previousState, 1);

    delete[] text;

    cout << "Line " << doc.countLines() << " added.\n";
}

void Editor::cmdInsert(const CommandParser& cmd)
{
    int position = 0;

    if (cmd.count() < 2 || !readNumber(cmd, 1, position))
    {
        printUsage("insert <line> [text]");
        return;
    }

    if (position < 1 || position > doc.countLines() + 1)
    {
        cout << "Invalid position! (1 to "
             << doc.countLines() + 1 << ")\n";
        return;
    }

    char* text = cmd.rest(2);

    UndoNode* previousState = history.recordBefore(doc, position, 0);

    doc.insertLine(position, text);

    history.recordAfter(doc, previousState, 1);

    delete[] text;

    cout << "Line inserted at position " << position << ".\n";
}

void Editor::cmdInsertLines(const CommandParser& cmd)
{
    int position = 0;
    int count = 0;

    if (cmd.count() != 3 || !readNumber(cmd, 1, position) ||
        !readNumber(cmd, 2, count))
    {
        printUsage("insertlines <line> <count>");
        return;
    }

    if (position < 1 || position > doc.countLines() + 1 || count < 1)
    {
        cout << "Invalid position or count! (position 1 to "
             << doc.countLines() + 1 << ")\n";
        return;
    }

    readLines(position, count);
}

void Editor::cmdType(const CommandParser& cmd)
{
    int position = doc.countLines() + 1;

    if (cmd.count() > 2 ||
        (cmd.count() == 2 && !readNumber(cmd, 1, position)))
    {
        printUsage("type [line]");
        return;
    }

    if (position < 1 || position > doc.countLines() + 1)
    {
        cout << "Invalid position! (1 to "
             << doc.countLines() + 1 << ")\n";
        return;
    }

    readLines(position, -1);
}

void Editor::cmdSetLine(const CommandParser& cmd)
{
    int lineNumber = 0;

    if (cmd.count() < 2 || !readNumber(cmd, 1, lineNumber))
    {
        printUsage("setline <line> [text]");
        return;
    }

    if (doc.getLine(lineNumber) == NULL)
    {
        cout << "Invalid line number!\n";
        return;
    }

    char* text = cmd.rest(2);

    UndoNode* previousState = history.recordBefore(doc, lineNumber, 1);

    doc.setLine(lineNumber, text);

    history.recordAfter(doc, previousState, 1);

    delete[] text;

    cout << "Line " << lineNumber << " updated.\n";
}

void Editor::cmdDelete(const CommandParser& cmd)
{
    int start = 0;
    int end = 0;

    if (cmd.count() < 2 || cmd.count() > 3 ||
        !readNumber(cmd, 1, start))
    {
        printUsage("delete <line> [endLine]");
        return;
    }

    end = start;

    if (cmd.count() == 3 && !readNumber(cmd, 2, end))
    {
        printUsage("delete <line> [endLine]");
        return;
    }

    if (start < 1 || end > doc.countLines() || start > end)
    {
        cout << "Invalid line number or range! (document has "
             << doc.countLines() << " lines)\n";
        return;
    }

    UndoNode* previousState =
        history.recordBefore(doc, start, end - start + 1);

    doc.deleteRange(start, end);

    history.recordAfter(doc, previousState, 0);

    if (start == end)
        cout << "Line deleted successfully!\n";
    else
        cout << "Range deleted successfully!\n";
}

void Editor::cmdClear()
{
    UndoNode* previousState = history.recordBefore(doc, 1, doc.countLines());

    doc.clearDocument();

    history.recordAfter(doc, previousState, 0);

    cout << "Document cleared successfully!\n";
}

void Editor::cmdRemoveBlank()
{
    int first = 0;
    int last = 0;

    if (!doc.findBlankLines(first, last))
    {
        cout << "No blank lines found.\n";
        return;
    }

    // Only the lines between the first and last blank line can change
    int span = last - first + 1;

    UndoNode* previousState = history.recordBefore(doc, first, span);

    int removed = doc.removeBlankLines();

    history.recordAfter(doc, previousState, span - removed);

    cout << removed << " blank line(s) removed.\n";
}

// =========================================
// MOVING BETWEEN LINES
// =========================================

void Editor::showCurrent() const
{
    doc.display(currentLine, currentLine, true);
}

// Keep the current line inside the document (0 when it is empty)
void Editor::clampCurrentLine()
{
    int total = doc.countLines();

    if (currentLine > total)
        currentLine = total;
}

void Editor::cmdNext()
{
    if (doc.countLines() == 0)
    {
        currentLine = 0;
        cout << "Document is empty!\n";
        return;
    }

    clampCurrentLine();

    if (currentLine == doc.countLines())
    {
        cout << "Already at the last line.\n";
        return;
    }

    currentLine++;
    showCurrent();
}

void Editor::cmdPrev()
{
    if (doc.countLines() == 0)
    {
        currentLine = 0;
        cout << "Document is empty!\n";
        return;
    }

    clampCurrentLine();

    if (currentLine == 0)
        currentLine = doc.countLines();    // first use: start at the end
    else if (currentLine == 1)
    {
        cout << "Already at the first line.\n";
        return;
    }
    else
        currentLine--;

    showCurrent();
}

void Editor::cmdGoto(const CommandParser& cmd)
{
    int lineNumber = 0;

    if (cmd.count() != 2 || !readNumber(cmd, 1, lineNumber))
    {
        printUsage("goto <line>");
        return;
    }

    if (lineNumber < 1 || lineNumber > doc.countLines())
    {
        cout << "Invalid line number! (document has "
             << doc.countLines() << " lines)\n";
        return;
    }

    currentLine = lineNumber;
    showCurrent();
}

// =========================================
// TEXT COMMANDS
// =========================================

void Editor::cmdInsertText(const CommandParser& cmd)
{
    int lineNumber = 0;
    int position = 0;

    if (cmd.count() < 4 || !readNumber(cmd, 1, lineNumber) ||
        !readNumber(cmd, 2, position))
    {
        printUsage("inserttext <line> <column> <text>");
        return;
    }

    char* oldText = doc.getLine(lineNumber);

    if (oldText == NULL)
    {
        cout << "Invalid line number!\n";
        return;
    }

    int oldLength = TextUtils::length(oldText);

    if (position < 1 || position > oldLength + 1)
    {
        cout << "Invalid character position! (1 to "
             << oldLength + 1 << ")\n";
        return;
    }

    char* text = cmd.rest(3);

    UndoNode* previousState = history.recordBefore(doc, lineNumber, 1);

    doc.insertText(lineNumber, position, text);

    history.recordAfter(doc, previousState, 1);

    delete[] text;

    cout << "Text inserted successfully!\n";
}

void Editor::cmdDeleteChar(const CommandParser& cmd)
{
    int lineNumber = 0;
    int position = 0;

    if (cmd.count() != 3 || !readNumber(cmd, 1, lineNumber) ||
        !readNumber(cmd, 2, position))
    {
        printUsage("deletechar <line> <column>");
        return;
    }

    char* oldText = doc.getLine(lineNumber);

    if (oldText == NULL)
    {
        cout << "Invalid line number!\n";
        return;
    }

    if (position < 1 || position > TextUtils::length(oldText))
    {
        cout << "Invalid position!\n";
        return;
    }

    UndoNode* previousState = history.recordBefore(doc, lineNumber, 1);

    doc.deleteChars(lineNumber, position, position);

    history.recordAfter(doc, previousState, 1);

    cout << "Text deleted successfully!\n";
}

void Editor::cmdDeleteWord(const CommandParser& cmd)
{
    int lineNumber = 0;
    int wordNumber = 0;

    if (cmd.count() != 3 || !readNumber(cmd, 1, lineNumber) ||
        !readNumber(cmd, 2, wordNumber))
    {
        printUsage("deleteword <line> <wordNumber>");
        return;
    }

    if (doc.getLine(lineNumber) == NULL)
    {
        cout << "Invalid line number!\n";
        return;
    }

    UndoNode* previousState = history.recordBefore(doc, lineNumber, 1);

    bool deleted = doc.deleteWord(lineNumber, wordNumber);

    history.recordAfter(doc, previousState, 1);

    if (deleted)
        cout << "Text deleted successfully!\n";
    else
        cout << "Invalid word number!\n";
}

void Editor::cmdDeleteChars(const CommandParser& cmd)
{
    int lineNumber = 0;
    int start = 0;
    int end = 0;

    if (cmd.count() != 4 || !readNumber(cmd, 1, lineNumber) ||
        !readNumber(cmd, 2, start) || !readNumber(cmd, 3, end))
    {
        printUsage("deletechars <line> <startColumn> <endColumn>");
        return;
    }

    char* oldText = doc.getLine(lineNumber);

    if (oldText == NULL)
    {
        cout << "Invalid line number!\n";
        return;
    }

    if (start < 1 || end > TextUtils::length(oldText) || start > end)
    {
        cout << "Invalid range!\n";
        return;
    }

    UndoNode* previousState = history.recordBefore(doc, lineNumber, 1);

    doc.deleteChars(lineNumber, start, end);

    history.recordAfter(doc, previousState, 1);

    cout << "Text deleted successfully!\n";
}

// =========================================
// SEARCH AND REPLACE
// =========================================

void Editor::cmdFind(const CommandParser& cmd)
{
    char* pattern = cmd.rest(1);

    if (TextUtils::length(pattern) == 0)
    {
        printUsage("find <text>");
        delete[] pattern;
        return;
    }

    int total = doc.searchText(pattern);

    if (total == 0)
        cout << "No matches found.\n";
    else
        cout << "Total matches found: " << total << endl;

    delete[] pattern;
}

void Editor::cmdReplace(const CommandParser& cmd)
{
    int selected = 1;

    if (cmd.count() < 3 || cmd.count() > 4 ||
        (cmd.count() == 4 && !readNumber(cmd, 3, selected)))
    {
        printUsage("replace <old> <new> [occurrenceNumber]");
        cout << "Use double quotes around text that contains spaces.\n";
        return;
    }

    const char* oldText = cmd.token(1);
    const char* newText = cmd.token(2);

    if (TextUtils::length(oldText) == 0)
    {
        cout << "Search text cannot be empty!\n";
        return;
    }

    int totalMatches = doc.countMatches(oldText);

    if (totalMatches == 0)
    {
        cout << "No matches found. Nothing was replaced.\n";
        return;
    }

    if (selected < 1 || selected > totalMatches)
    {
        cout << "Invalid occurrence number! There are "
             << totalMatches << " occurrence(s).\n";
        return;
    }

    // The replacement only touches the line holding the occurrence
    int lineNumber = doc.findOccurrenceLine(oldText, selected);

    UndoNode* previousState = history.recordBefore(doc, lineNumber, 1);

    bool replaced = doc.replaceOccurrence(oldText, newText, selected);

    history.recordAfter(doc, previousState, 1);

    if (replaced)
        cout << "Occurrence " << selected
             << " of " << totalMatches << " replaced successfully!\n";
}

void Editor::cmdReplaceAll(const CommandParser& cmd)
{
    if (cmd.count() != 3)
    {
        printUsage("replaceall <old> <new>");
        cout << "Use double quotes around text that contains spaces.\n";
        return;
    }

    const char* oldText = cmd.token(1);
    const char* newText = cmd.token(2);

    if (TextUtils::length(oldText) == 0)
    {
        cout << "Search text cannot be empty!\n";
        return;
    }

    // Only the lines from the first to the last match are saved
    int firstLine = 0;
    int lastLine = 0;

    if (!doc.findMatchLines(oldText, firstLine, lastLine))
    {
        cout << "No matches found. Nothing was replaced.\n";
        return;
    }

    int span = lastLine - firstLine + 1;

    UndoNode* previousState = history.recordBefore(doc, firstLine, span);

    int total = doc.replaceAll(oldText, newText);

    history.recordAfter(doc, previousState, span);

    cout << "Total replacements made: " << total << endl;
}

// =========================================
// UNDO AND REDO
// =========================================

void Editor::cmdUndo()
{
    if (history.undo(doc))
        cout << "Undo successful!\n";
    else
        cout << "Nothing to undo!\n";
}

void Editor::cmdRedo()
{
    if (history.redo(doc))
        cout << "Redo successful!\n";
    else
        cout << "Nothing to redo!\n";
}

// =========================================
// HELP
// =========================================

void Editor::cmdHelp() const
{
    cout << "\n--------- FILE COMMANDS ---------\n";
    cout << "new                          Start a new empty document\n";
    cout << "open <filename>              Open an existing document\n";
    cout << "save                         Save to the current filename\n";
    cout << "saveas <filename>            Save under a new filename\n";
    cout << "status                       Show file name, size and unsaved changes\n";
    cout << "exit | quit                  Leave the editor\n";
    cout << "(add ! to new, open or exit to discard unsaved changes, e.g. exit!)\n";

    cout << "\n--------- DISPLAY COMMANDS ---------\n";
    cout << "show [line] [endLine]        Display with line numbers\n";
    cout << "print [line] [endLine]       Display without line numbers\n";
    cout << "reverse [line] [endLine]     Display from the last line up, with numbers\n";
    cout << "rprint [line] [endLine]      Display from the last line up, no numbers\n";
    cout << "lines                        Count lines\n";
    cout << "chars                        Count characters\n";

    cout << "\n--------- LINE COMMANDS ---------\n";
    cout << "append [text]                Add a line at the end\n";
    cout << "insert <line> [text]         Insert a line at a position\n";
    cout << "insertlines <line> <count>   Insert several lines (you are asked for each)\n";
    cout << "type [line]                  Type lines until END (default: at the end)\n";
    cout << "setline <line> [text]        Replace the whole text of a line\n";
    cout << "delete <line> [endLine]      Delete one line or a range of lines\n";
    cout << "clear                        Delete every line\n";
    cout << "removeblank                  Delete every blank line\n";

    cout << "\n--------- MOVING BETWEEN LINES ---------\n";
    cout << "next                         Move to the next line and show it\n";
    cout << "prev                         Move to the previous line (first use: last line)\n";
    cout << "goto <line>                  Make a line the current line\n";

    cout << "\n--------- TEXT COMMANDS ---------\n";
    cout << "inserttext <line> <col> <text>        Insert text inside a line\n";
    cout << "deletechar <line> <col>               Delete one character\n";
    cout << "deleteword <line> <wordNumber>        Delete one word\n";
    cout << "deletechars <line> <start> <end>      Delete a range of characters\n";

    cout << "\n--------- SEARCH AND REPLACE ---------\n";
    cout << "find <text>                  Find every occurrence\n";
    cout << "replace <old> <new> [n]      Replace occurrence n (default 1)\n";
    cout << "replaceall <old> <new>       Replace every occurrence\n";

    cout << "\n--------- UNDO AND REDO ---------\n";
    cout << "undo                         Undo the last change\n";
    cout << "redo                         Redo the last undone change\n";

    cout << "\n--------- NOTES ---------\n";
    cout << "Put \"double quotes\" around text that has spaces in replace/replaceall.\n";
    cout << "For append, insert, setline, inserttext, find: wrap the text in\n";
    cout << "double quotes to keep spaces at its start or end.\n";
    cout << "Commands are not case sensitive. Lines and columns start at 1.\n\n";
}