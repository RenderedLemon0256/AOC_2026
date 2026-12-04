#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include "../Helpful_Commands.cpp"
using namespace std;

vector<string> readInput()
{
    string fileLine;
    fstream file("input.txt");
    vector<string> lines;
    while(getline(file,fileLine))
    {
        lines.push_back(fileLine);
    }
    return lines;
}

int getLowestMultiple(const string line)
{
    for(int i = 1; i <= line.size();i++) //mutliple
    {
        bool skip = false;
        string copyLine = line;
        for(int j = 0; j < i;j++)
        { //index of multiple
            
            for(int k = j+i; k < line.size();k+=i)
            {
                if(copyLine[j] != line[k] && line[k] != '?' && copyLine[j] != '?'){
                    skip = true;
                    break;
                }
                if(copyLine[j] != line[k] && copyLine[j] == '?')copyLine[j] = line[k];
            }
            if(skip)break;
        }
        if(skip)continue;
        return i;
    }
    return -1;
}

void part1(const vector<string> lines)
{
    int total = 0;
    for(string line : lines)
    {
        int subStringSize = getLowestMultiple(line);
        total += subStringSize;
    }
    cout << total << endl;
}

void part2(const vector<string> lines)
{
    string barcode;
    for(const string line : lines)
    {
        for(const char ca : line)
        {
            barcode+=ca;
        }
    }
    int subStringSize = getLowestMultiple(barcode);
    cout << subStringSize << endl;
}

int main()
{
    vector<string> lines = readInput();
    part1(lines);
    part2(lines);
    return 0;
}