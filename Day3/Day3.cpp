#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include "../Helpful_Commands.cpp"
using namespace std;

vector<string> readInput()
{
    string fileLine;
    fstream file("Input.txt");
    vector<string> lines;
    while(getline(file,fileLine))
    {
        lines.push_back(fileLine);
    }
    return lines;
}

void part1()
{
    vector<string> lines = readInput();
    int total = 0;
    for(int i=0;i < lines.size();i++)
    {
    for(int j=0; j < lines[0].size();j++)
    {
        if(lines[i][j] != '#')continue;
        for(int x=j+1,y=i+1; y < lines.size() && x < lines[i].size();x++, y++)
        {
            if(lines[y][x] != '#')continue;
            if(lines[i][x] != '#')continue;
            if(lines[y][j] != '#')continue;
            total++;
        }
    }
    }
    cout << total<< endl;
}

void part2()
{
    vector<string> lines = readInput();
    int total = 0;
    for(int i=0;i < lines.size();i++)
    {
    for(int j=0; j < lines[0].size();j++)
    {
        if(lines[i][j] != '#')continue;
        for(int y = i; y < lines.size();y++)
        {
        for(int x=j+1;x < lines[0].size();x++)
        {
            if(lines[y][x] != '#')continue;
            int xDiff = x-j;
            int yDiff = y-i;
            int newX = x - yDiff;
            int newY = y + xDiff;
            if(newX < 0 || newX >= lines[0].size() || newY < 0 || newY >= lines.size())continue;
            if(lines[newY][newX] != '#')continue;
            newX -= xDiff;
            newY -= yDiff;
            if(newX < 0 || newX >= lines[0].size() || newY < 0 || newY >= lines.size())continue;
            if(lines[newY][newX] != '#')continue;
            total++;
        }
        }
    }
    }
    cout << total<< endl;
}

int main()
{
    part1();
    part2();
    return 0;
}

