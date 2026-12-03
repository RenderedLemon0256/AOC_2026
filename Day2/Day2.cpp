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

void part1()
{
    string line = readInput()[0];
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


void part2()
{
    string line = readInput()[0];
    int index = 0;
    int total = 0;
    for(int i =0; i < line.size();i++)
    {
        char character = line[i];
        int maxIndex = i;
        int maxDist = 0;
        int charIndex = 0;
        for(int j = 0; j < waypoints.size();j++) if(waypoints[j] == character) charIndex = j; 
        maxDist = getDistance(character,index);
        for(int j = i+1; j < line.size();j++)
        {
            int dist = getDistance(line[j],index);
            if(dist <= maxDist) continue;
            maxDist = dist;
            maxIndex = j;
            for(int k = 0; k < waypoints.size();k++) if(waypoints[k] == line[j]) charIndex = k; 
        }
        if(maxIndex == i) //no swap
        {
            total += getDistance(character,index);
            index = charIndex;
            continue;
        }
        total += maxDist;
        index = charIndex;
        char place = line[maxIndex];
        line[maxIndex] = line[i];
        line[i] = place;
    }
    cout << total << endl;
}

int main()
{
    part1();
    part2();
    return 0;
}
