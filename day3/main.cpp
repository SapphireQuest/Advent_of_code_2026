#include "main.h"
#include <iostream>
#include <fstream>
#include <string>


int countNumberOfLines(std::string input)
{
    std::ifstream file(input);
    if(!file)
    {
        return 0;
    }

    int counter = 0;
    std::string _;
    while(std::getline(file, _))
    {
        counter++;
    }
    file.close();
    return counter;
}

int findLengthOfOneLine(std::string input)
{
    std::ifstream file(input);
    if(!file)
    {
        return 0;
    }
    std::string line;
    std::getline(file,line);
    return line.size();
}

void makeArray(int numOfLines, int lengthOfLine, std::string input, char** forest)
{
    std::ifstream file(input);
    std::string line;
    int currLine = 0;
    int currChar = 0;
    while(std::getline(file, line))
    {
        for(char c : line)
        {
            if(c != '\n')
            {
                forest[currLine][currChar] = c;
            }
            currChar++;
        }
        currChar = 0;
        currLine++;
    }
    file.close();
}

int findSquares(char** forest, int numOfLines, int lengthOfLine)
{
    int squareCounter = 0;
    for(int line = 0; line < numOfLines-1; line++)
    {
        for(int c = 0; c < lengthOfLine-1; c++)
        {
            if(forest[line][c] == '#')
            {
                squareCounter += findNextCharInLine(forest, line, c, lengthOfLine, numOfLines);
            }
        }
    }
    return squareCounter;
}

int findNextCharInLine(char** forest, int line, int c, int lengthOfLine, int numOfLines)
{
    int topLeftC = c;
    int squareCounterInLine = 0;
    c++;
    while(c < lengthOfLine)
    {
        if(forest[line][c] == '#')
        {
            int distance = c - topLeftC;
            int bottomLine = distance + line;
            if(numOfLines-1 < bottomLine)
            {
                return squareCounterInLine;
            }
            if(findBottomLine(forest, c, topLeftC, bottomLine))
            {
                squareCounterInLine++;
            }
        }
        c++;
    }
    return squareCounterInLine;
}

bool findBottomLine(char** forest, int topRightC, int topLeftC, int bottomLine)
{
    if(forest[bottomLine][topRightC] == '#' && forest[bottomLine][topLeftC] == '#')
    {
        return true;
    }
    return false;
}


int main()
{
    int numOfLines = countNumberOfLines("input.txt");
    std::cout << numOfLines << std::endl;
    int lengthOfLine = findLengthOfOneLine("input.txt");
    std::cout << lengthOfLine << std::endl;
    if(numOfLines <= 0 || lengthOfLine <= 0)
    {
        return 0;
    }

    char** forest = new char*[numOfLines];
    forest[0] = new char[numOfLines * lengthOfLine];
    for (int i = 1; i < numOfLines; i++)
    {
        forest[i] = forest[0] + i * lengthOfLine;
    }
    makeArray(numOfLines, lengthOfLine, "input.txt", forest);


    std::cout << "Squares: " << findSquares(forest, numOfLines, lengthOfLine) << std::endl;
    
    delete[] forest[0];
    delete[] forest;
    return 0;
}