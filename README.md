 <div align="center">

<img width="100%" src="https://capsule-render.vercel.app/api?type=waving&color=0:080F20,50:123B68,100:1677B8&height=200&section=header&text=TEXT%20EDITOR&fontSize=48&fontColor=69D9FF&fontAlignY=38&desc=A%20COMMAND-LINE%20TEXT%20EDITING%20EXPERIENCE&descSize=13&descAlignY=60&descColor=DCEBFF" />

<p>
  <img src="https://img.shields.io/badge/Language-C++-2563EB?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/Data_Structure-Doubly_Linked_List-1677B8?style=for-the-badge" />
  <img src="https://img.shields.io/badge/History-Undo%20%2F%20Redo-38BDF8?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Interface-Terminal-080F20?style=for-the-badge&logo=windows-terminal&logoColor=69D9FF" />
</p>

**A lightweight, line-based text editor built in C++ with a custom doubly linked list, character-level editing, file handling, and an efficient undo/redo system.**

[Features](#-features) · [Installation](#-installation) · [Commands](#-command-reference) · [Architecture](#-project-architecture)

</div>

---

## ◈ Overview

This project implements a command-line text editor that allows users to create, edit, search, and manage text documents directly through a terminal interface.

The document is represented using a **doubly linked list**, where each node stores an individual line. A custom undo/redo mechanism records only the lines affected by an operation instead of storing complete document copies.

The implementation uses only `<iostream>` and `<fstream>` for standard input/output and file handling, alongside custom character-array utilities.

## ◈ Features

<table>
<tr>
<td width="50%" valign="top">

### 01. File Management

- Create and open documents
- Save and save as
- Track unsaved changes
- File status information

### 02. Line Editing

- Append and insert lines
- Modify existing lines
- Delete individual lines or ranges
- Remove blank lines

### 03. Character Editing

- Insert text at any position
- Delete individual characters
- Delete character ranges
- Delete specific words

</td>
<td width="50%" valign="top">

### 04. Search & Replace

- Find all occurrences
- Replace a specific occurrence
- Replace all occurrences
- Case-sensitive matching

### 05. Undo & Redo

- Reverse previous edits
- Restore undone changes
- Change-based history storage
- Up to 200 history entries

### 06. Navigation & Display

- Move between lines
- Jump to specific lines
- Forward and reverse display
- Line and character statistics

</td>
</tr>
</table>

## ◈ Tech Stack

| Technology | Usage |
|:---:|---|
| C++ | Core programming language |
| Doubly Linked List | Document representation |
| Stack | Undo/redo management |
| Character Arrays | Manual text manipulation |
| `iostream` | Terminal input/output |
| `fstream` | File reading and writing |

## ◈ Installation

### Prerequisites

- C++ compiler (GCC / G++)
- Terminal or command-line interface

### Compile

Run the following command inside the project directory:

```bash
g++ -o editor *.cpp
```

### Run

**Linux / macOS**

```bash
./editor
```

**Windows**

```bash
editor.exe
```

Once the editor starts, enter `help` to view all available commands.

## ◈ Terminal Preview

```text
[untitled]> new
New document created!

[untitled]> append Hello world
Line 1 added.

[untitled*]> append This is a test
Line 2 added.

[untitled*]> insert 2 Second line
Line inserted at position 2.

[untitled*]> show
1. Hello world
2. Second line
3. This is a test

[untitled*]> find is
Found at Line 3, Column 3
Found at Line 3, Column 6
Total matches found: 2

[untitled*]> undo
Undo successful!

[untitled*]> saveas demo.txt
Document saved with new filename!

[demo.txt]> exit
Exiting Text Editor...
```

## ◈ Command Reference

<details>
<summary><b>01. File Operations</b></summary>

| Command | Description |
|---|---|
| `new` | Create a new document |
| `open <filename>` | Open an existing file |
| `save` | Save the current document |
| `saveas <filename>` | Save under a new filename |
| `status` | Show filename, size and modification status |
| `exit` / `quit` | Exit the editor |

To discard unsaved changes, append `!` to `new`, `open` or `exit`.

```text
new!
open! notes.txt
exit!
```

Without `!`, these commands refuse to proceed if unsaved changes exist. If opening a file fails, the current document is preserved.

An existing file specified with `saveas` is overwritten without confirmation.

</details>

<details>
<summary><b>02. Display Commands</b></summary>

| Command | Description |
|---|---|
| `show` | Display all lines with numbers |
| `show 3` | Display line 3 |
| `show 2 5` | Display lines 2–5 |
| `print` | Display all lines without numbers |
| `print 2 5` | Display lines 2–5 |
| `reverse` | Display all lines in reverse order |
| `reverse 2 5` | Display lines 5 down to 2 |
| `rprint` | Reverse display without numbers |
| `rprint 2 5` | Reverse display of a range |
| `lines` | Show number of lines |
| `chars` | Show number of characters |

Line breaks are not included in the character count.

</details>

<details>
<summary><b>03. Adding Lines</b></summary>

| Command | Description |
|---|---|
| `append [text]` | Add a line at the end |
| `insert <line> [text]` | Insert a line at a position |
| `insertlines <line> <count>` | Insert multiple lines |
| `type` | Enter multiple lines at the end |
| `type <line>` | Enter multiple lines at a position |

For `insertlines`, the editor prompts for each line.

For `type`, enter `END` on a separate line to finish.

Example:

```text
[doc*]> insertlines 2 2
Enter line 1: first new line
Enter line 2: second new line
2 line(s) inserted.
```

The insertion position can range from 1 to the total number of lines + 1.

</details>

<details>
<summary><b>04. Modifying and Deleting Lines</b></summary>

| Command | Description |
|---|---|
| `setline <line> [text]` | Replace the entire contents of a line |
| `delete <line>` | Delete one line |
| `delete <start> <end>` | Delete a range of lines |
| `clear` | Delete all lines while keeping the filename |
| `removeblank` | Delete empty or whitespace-only lines |

</details>

<details>
<summary><b>05. Character-Level Editing</b></summary>

| Command | Description |
|---|---|
| `inserttext <line> <col> <text>` | Insert text at a character position |
| `deletechar <line> <col>` | Delete one character |
| `deletechars <line> <startCol> <endCol>` | Delete a range of characters |
| `deleteword <line> <wordNumber>` | Delete a specific word |

Example:

```text
Original: Hello world

inserttext 1 7 "big "
Result:   Hello big world

deletechars 1 7 10
Result:   Hello world

deleteword 1 2
Result:   Hello
```

The insertion column can range from 1 to line length + 1. `deletechars` includes both endpoints.

`deleteword` removes the selected word together with one neighbouring space to avoid double spacing.

</details>

<details>
<summary><b>06. Search and Replace</b></summary>

| Command | Description |
|---|---|
| `find <text>` | Find every occurrence |
| `replace <old> <new> [n]` | Replace the nth occurrence |
| `replaceall <old> <new>` | Replace all occurrences |

Examples:

```text
find is
replace world there
replace "is a" "was a" 2
replaceall cat dog
replaceall "old text" ""
```

**Matching rules:**

- Matching is case-sensitive.
- Occurrences do not overlap.
- The old text cannot be empty.
- The new text can be empty to remove the matched text.
- If the requested occurrence does not exist, the editor reports the available match count.

For example, searching for `aa` in `aaaa` produces two matches.

</details>

<details>
<summary><b>07. Line Navigation</b></summary>

| Command | Description |
|---|---|
| `next` | Move to and display the next line |
| `prev` | Move to and display the previous line |
| `goto <line>` | Jump to and display a specific line |

The editor remembers the current line.

- First use of `next` selects line 1.
- First use of `prev` selects the last line.
- Moving beyond either end displays an appropriate message.

Navigation does not modify the document.

</details>

<details>
<summary><b>08. Undo and Redo</b></summary>

| Command | Description |
|---|---|
| `undo` | Undo the most recent change |
| `redo` | Redo the most recently undone change |

### How it works

Each editing operation is stored as a replacement containing:

- The position where the edit occurred.
- The lines removed by the operation.
- The lines inserted by the operation.

Undo and redo swap these two sets of lines.

This makes history operations dependent on the size of the edit rather than the entire document.

### History Rules

- One editing command equals one undo step.
- A complete `type` session counts as one step.
- Commands that make no changes are not stored.
- A new edit clears the redo history.
- `new` and `open` clear the entire history.
- Up to 200 changes are remembered.
- Older entries are discarded when the limit is exceeded.
- Undo and redo mark the document as modified.
- Saving, displaying, searching and navigation are not undoable.

All editing commands support undo and redo:

`append`, `insert`, `insertlines`, `type`, `setline`, `delete`, `clear`, `removeblank`, `inserttext`, `deletechar`, `deletechars`, `deleteword`, `replace`, `replaceall`.

</details>

## ◈ Project Architecture

### Folder Structure

```text
TEXT-EDITOR/
│
├── main.cpp
│
├── Editor.h
├── Editor.cpp
│
├── CommandParser.h
├── CommandParser.cpp
│
├── Document.h
├── Document.cpp
│
├── UndoStack.h
├── UndoStack.cpp
│
├── TextUtils.h
└── TextUtils.cpp
```

### Module Responsibilities

| File | Responsibility |
|---|---|
| `main.cpp` | Starts the editor |
| `Editor.h / Editor.cpp` | Command prompt and command execution |
| `CommandParser.h / CommandParser.cpp` | Tokenizes commands and handles quoted arguments |
| `Document.h / Document.cpp` | Document storage, editing and file operations |
| `UndoStack.h / UndoStack.cpp` | Undo/redo history management |
| `TextUtils.h / TextUtils.cpp` | Custom character-array utilities |

### How the Document Works

The document is stored as a doubly linked list, with each node representing one line of text.

Each node contains:

```cpp
struct Node {
    char* line;
    Node* next;
    Node* prev;
};
```

To locate a line, the editor starts from the nearest of the first node, last node, or previously accessed node.

This improves repeated access to nearby lines.

Since every node maintains a previous pointer, deleting a node that is already available does not require another traversal to find its predecessor.

### How Undo/Redo Works

Instead of duplicating the complete document, the history system stores only the affected lines and their position.

Undo and redo exchange the removed and inserted lines to restore or reapply an operation.

This reduces unnecessary copying and makes the cost of a history operation dependent on the size of the edit.

### Command Parsing

The custom command parser separates commands and arguments while supporting quoted text.

This allows arguments containing spaces to be interpreted correctly.

### Character Array Utilities

The project uses custom character-array helper functions instead of standard string functions, providing practice with manual text manipulation and dynamic memory management.

## ◈ Learning Outcomes

Through this project, I gained practical experience with:

- Doubly linked lists and pointer manipulation.
- Dynamic memory allocation and deallocation.
- Character arrays and manual string manipulation.
- Stack-based undo/redo implementation.
- File handling using `ifstream` and `ofstream`.
- Command parsing and tokenization.
- Modular programming and separation of responsibilities.
- Efficient document editing and change tracking.

---

<div align="center">

### BUILT WITH C++

**DATA STRUCTURES · MEMORY MANAGEMENT · FILE HANDLING**

<img width="100%" src="https://capsule-render.vercel.app/api?type=waving&color=0:080F20,50:123B68,100:1677B8&height=100&section=footer" />

</div>
