#ifndef COMMANDPARSER_H
#define COMMANDPARSER_H

// Splits one line typed by the user into words (tokens).
// A token may be written inside double quotes to contain spaces:
//     replace "old text" "new text"
class CommandParser
{
private:
    char* line;        // copy of the complete input line
    char** tokens;     // the separated words
    int* starts;       // where each token begins in the line
    int tokenCount;

    // Copying is not allowed
    CommandParser(const CommandParser&);
    CommandParser& operator=(const CommandParser&);

    void clear();

    // Find the next token starting from pos
    bool nextToken(int& pos, int& rawStart,
                   int& textStart, int& textEnd) const;

public:
    CommandParser();
    ~CommandParser();

    // Split a new input line (replaces the previous one)
    void parse(const char* input);

    // Number of tokens (the command name is token 0)
    int count() const;

    // Token at index, NULL if it does not exist
    const char* token(int index) const;

    // Everything typed from token 'index' to the end of the line,
    // returned as new dynamic memory (caller must delete[]).
    // Trailing spaces are removed, and if the text is wrapped in
    // one pair of double quotes the quotes are removed and the
    // spaces inside them are kept.
    char* rest(int index) const;
};

#endif
