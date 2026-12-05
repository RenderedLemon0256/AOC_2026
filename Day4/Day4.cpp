#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include "../Helpful_Commands.cpp"
using namespace std;

const int width = 4041;
constexpr unsigned char fullInput[] = {
    #embed "Input.txt"
    , '\0'
};
int strings[width][2];

int part2(const string line)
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

int getLowestMultiple(int index)
{
    int length = strings[index][1] - strings[index][0]+1;
    int startIndex = strings[index][0];
    for(int i = 1; i <= length;i++) //substring size that we are checking
    {
        bool skip = false;
        //need to copy the string
        string copyLine;
        for(int l = 0;l <= length;l++)
        {
            copyLine+=fullInput[startIndex+l];
        }
        for(int j = 0; j < i;j++)//offset of substring
        { 
            
            for(int k = j+i; k < length;k+=i)//multiples of substring size
            {
                if(copyLine[j] != fullInput[startIndex+k] && fullInput[startIndex+k] != '?' && copyLine[j] != '?'){
                    skip = true;
                    break;
                }
                if(copyLine[j] !=fullInput[startIndex+k] && copyLine[j] == '?')copyLine[j] = fullInput[startIndex+k];
            }
            if(skip)break;
        }
        if(skip)continue;
        return i;
    }
    return -1;
}

void solve()
{
    string barcode;
    int index = 0;
    for(int i = 0; i < width;i++)
    {
        strings[i][0] = index;
        while(true){
            barcode+=fullInput[index];
            index++;
            if(fullInput[index] == '\r' || fullInput[index] == '\0') break;
        }
        strings[i][1] = index-1;
        index+=2;
    }

    int total = 0;
    for(int i = 0; i < width;i++)
    {
        int subStringSize = getLowestMultiple(i);
        total += subStringSize;
    }
    cout << total << endl;

    int subStringSize = part2(barcode);
    cout << subStringSize << endl;
}

int main()
{
    solve();
    return 0;
}