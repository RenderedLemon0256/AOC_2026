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

vector<char> waypoints = {'r','o','y','g','b','v'};

int getDistance(char character, int index)
{
    int charIndex = 0;
    for(int i = 0; i < waypoints.size();i++) if(waypoints[i] == character) charIndex = i; 
    if(charIndex > index)return charIndex - index;
    else return charIndex+ 6 - index;
}

void part1(const string line)
{
    vector<char> waypoints = {'r','o','y','g','b','v'};
    int index = 0;
    int total = 0;
    for(char character : line)
    {
        int charIndex = 0;
        for(int i = 0; i < waypoints.size();i++) if(waypoints[i] == character) charIndex = i; 
        if(charIndex > index)total+= charIndex - index;
        else total += charIndex+ 6 - index;
        index = charIndex;
    }
    cout << total << endl;
}


void part2(const string line)
{
    cout << line.size()* 6 -5 << endl;
}

int main()
{
    string line = readInput()[0];
    part1(line);
    part2(line);
    return 0;
}
