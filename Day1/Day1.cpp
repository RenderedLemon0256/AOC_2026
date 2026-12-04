#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <assert.h>
#include <regex>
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

void part1(const vector<string> lines)
{
    unordered_map<int,int> frequencyMap;
    assert(lines.size() > 0);
    for(string line : lines)
    {
        int num = atoi(line.c_str());
        if(frequencyMap.find(num) == frequencyMap.end())frequencyMap[num] = 1;
        else frequencyMap[num] = frequencyMap[num] +1;
    }
    long long total = 0;
    long long maxTotal = 0;
    long long maxI = 0;
    vector<int> banList;
    for(int i = 0; i < 3;i++)
    {
        for(int j =0; j < 1000;j++)
        {
            if(frequencyMap.find(j) == frequencyMap.end())continue;
            if(frequencyMap[j] <= maxTotal)continue;
            bool skip = false;
            for(int k : banList) if(j==k) skip = true;
            if(skip) continue; 
            maxTotal = frequencyMap[j];
            maxI = j;
        }
        if(total == 0)total = maxI;
        else total *= maxI;
        banList.push_back(maxI);
        maxTotal = 0;
        maxI = 0;
    }
    cout << total << endl;
}

void part2(const vector<string> lines)
{
    
    unordered_map<int,int> frequencyMap;
    assert(lines.size() > 0);
    for(string line : lines)
    {
        int num = atoi(line.c_str());
        if(frequencyMap.find(num) == frequencyMap.end())frequencyMap[num] = 1;
        else frequencyMap[num] = frequencyMap[num] +1;
    }
    long long total = 0;
    long long minTotal = 100000;
    long long maxI = 0;
    vector<int> banList;
    for(int i = 0; i < 3;i++)
    {
        for(int j =0; j < 1000;j++)
        {
            if(frequencyMap.find(j) == frequencyMap.end())continue;
            if(frequencyMap[j] >= minTotal)continue;
            if(frequencyMap[j] == 0)continue;
            bool skip = false;
            for(int k : banList) if(j==k) skip = true;
            if(skip) continue; 
            minTotal = frequencyMap[j];
            maxI = j;
        }
        if(total == 0)total = maxI;
        else total *= maxI;
        banList.push_back(maxI);
        minTotal = 10000000;
        maxI = 0;
    }
    cout << total << endl;
}

int main()
{
    vector<string> lines = readInput();
    part1(lines);
    part2(lines);
    return 0;
}

