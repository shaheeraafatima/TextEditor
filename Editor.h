#ifndef EDITOR_H
#define EDITOR_H

#include "Document.h"
#include "UndoStack.h"
#include "CommandParser.h"

// Runs the command prompt and connects every command
// with the Document and UndoStack classes.
class Editor
{
private:
    Document doc;
    UndoStack history;
    bool running;
    // Line used by next / prev (0 = not set). It is a fixed line NUMBER,
    // not a link to the text: if lines are inserted or deleted above it,
    // it keeps pointing at the same number. It is clamped to the document
    // size whenever it is used.
    int currentLine;

    // Copying is not allowed
    Editor(const Editor&);
    Editor& operator=(const Editor&);

    void printPrompt() const;
    void execute(const CommandParser& cmd);

    // Read argument 'index' of the command as a positive number
    bool readNumber(const CommandParser& cmd, int index, int& value) const;

    // Read lines from the keyboard and insert them
    // (count < 0 means: keep reading until END is typed)
    void readLines(int position, int count);

    // ---------- File commands ----------
    void cmdNew(bool force);
    void cmdOpen(const CommandParser& cmd, bool force);
    void cmdSave();
    void cmdSaveAs(const CommandParser& cmd);
    void cmdStatus() const;
    void cmdExit(bool force);

    // ---------- Display commands ----------
    void cmdShow(const CommandParser& cmd, bool numbered) const;
    void cmdReverse(const CommandParser& cmd, bool numbered) const;
    void cmdLines() const;
    void cmdChars() const;

    // ---------- Line commands ----------
    void cmdAppend(const CommandParser& cmd);
    void cmdInsert(const CommandParser& cmd);
    void cmdInsertLines(const CommandParser& cmd);
    void cmdType(const CommandParser& cmd);
    void cmdSetLine(const CommandParser& cmd);
    void cmdDelete(const CommandParser& cmd);
    void cmdClear();
    void cmdRemoveBlank();

    // ---------- Moving between lines ----------
    void cmdNext();
    void cmdPrev();
    void cmdGoto(const CommandParser& cmd);
    void showCurrent() const;
    void clampCurrentLine();

    // ---------- Text commands ----------
    void cmdInsertText(const CommandParser& cmd);
    void cmdDeleteChar(const CommandParser& cmd);
    void cmdDeleteWord(const CommandParser& cmd);
    void cmdDeleteChars(const CommandParser& cmd);

    // ---------- Search and replace ----------
    void cmdFind(const CommandParser& cmd);
    void cmdReplace(const CommandParser& cmd);
    void cmdReplaceAll(const CommandParser& cmd);

    // ---------- Undo and redo ----------
    void cmdUndo();
    void cmdRedo();

    void cmdHelp() const;

public:
    Editor();

    // Main command loop
    void run();
};

#endif