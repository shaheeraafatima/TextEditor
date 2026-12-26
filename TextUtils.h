#ifndef TEXTUTILS_H
#define TEXTUTILS_H

// Small helper class with static functions for working with
// character arrays (no standard string functions are used).
class TextUtils
{
public:
    // Calculate length of a character array
    static int length(const char* text);

    // Copy text into dynamic memory
    static char* copyText(const char* text);

    // Copy characters from index start up to (but not including) end
    static char* copyRange(const char* text, int start, int end);

    // Check whether a character is a space or tab
    static bool isSpace(char ch);

    // Convert one character to lower case
    static char toLower(char ch);

    // Compare two texts
    static bool equals(const char* first, const char* second);
    static bool equalsIgnoreCase(const char* first, const char* second);

    // Check whether text is a positive whole number (1 to 9 digits)
    static bool isNumber(const char* text);

    // Convert a valid number text into an integer
    static int toNumber(const char* text);

    // Read a complete line from the keyboard using dynamic memory.
    // gotInput becomes false when the input has ended (end of file).
    static char* readInput(bool& gotInput);
};

#endif
