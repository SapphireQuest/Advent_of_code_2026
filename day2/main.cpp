#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <bits/stdc++.h>
#include <string>
#include <cstdio>

std::map<char, int> colors; 
std::vector<char> instructions;

char findNextColor(std::map<char,int>& colors, char currentColor)
{   

    int numOfCurrentColor = colors.at(currentColor);
    char optimalColor;
    int maxDistance = 0;
    for(const auto &element : colors)
    {
        int currentDistance = element.second - numOfCurrentColor;
        if(currentDistance < 0)
        {
            currentDistance += 6; 
        }
        if(currentDistance > maxDistance)
        {
            maxDistance = currentDistance;
            optimalColor = element.first;
        }
    }
    return optimalColor;
}

long long findDistance(std::string input, char startingColor)
{
    std::ifstream file(input);

    if(!file)
    {
        return 1;
    }
    char instruction;
    char previous = startingColor;
    long long numOfSteps = 0;
    int step;
    while(file.get(instruction))
    {
        if (colors.find(instruction) == colors.end()) continue; 
        instructions.push_back(instruction);

        int i = colors.at(instruction);
        int p = colors.at(previous);
 
        step = i - p;
        if(step <= 0)
        {
            step += 6; 
        }
        numOfSteps += step;
        previous = instruction;
    }
    file.close();
    return numOfSteps;
}

int main()
{

    colors['r'] = 0;
    colors['o'] = 1;
    colors['y'] = 2;
    colors['g'] = 3;
    colors['b'] = 4;
    colors['v'] = 5;
    
    std::cout << findDistance("input.txt", 'r') << std::endl;
    
    std::ofstream file2("output.txt");
    char nextColor = 'r'; 
    for(int i = 0; i < 6; i++)
    {
        char curColor = nextColor;
        int numOfCurColor = std::count(instructions.begin(), instructions.end(), curColor);
        for(int i = 0; i < numOfCurColor; i++)
        {
            file2 << curColor;
        }
        nextColor = findNextColor(colors, curColor);
    }
    file2.close();
    instructions.clear();
    std::cout << findDistance("output.txt", 'r') << std::endl;

    std::remove("output.txt");

    return 0;
}
