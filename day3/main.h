#include <iostream>
#include <string>


int countNumberOfLines(std::string input);
int findLengthOfOneLine(std::string input);
void makeArray(int numOfLines, int lengthOfLine, std::string input, char** forest);
int findSquares(char** forest, int numOfLines, int lengthOfLine);
int findNextCharInLine(char** forest, int line, int c, int lengthOfLine, int numOfLines);
bool findBottomLine(char** forest, int topRightC, int topLeftC, int bottomLine);
