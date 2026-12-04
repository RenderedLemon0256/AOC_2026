#include <vector>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void solve()
{
    string fileLine;
    fstream file("Input.txt");
    const int width = 141;
    bool treeMap[width][width];
    int y = 0;
    while(getline(file,fileLine))
    {
        for(int x = 0 ; x < width;x++) treeMap[y][x] = (fileLine[x] == '#') ? true:false;
        y++;
    }
    int total1 = 0;
    int total2 = 0;
    for(int i=0;i < width;i++)
    {
        for(int j=0; j < width;j++)
        {
            if(!treeMap[i][j])continue;
            for(int y = i; y < width && y <= i+j;y++) //y <= i+j is when the bottom left corner will not have a negative x
            {
                for(int x=j+1;x < width && x+y < width+j;x++) //x+y < width+j is when the bottom right corner will be out of bounds
                {
                    if(!treeMap[y][x])continue;
                    int xDiff = x-j;
                    int yDiff = y-i;
                    int newX = x - yDiff;
                    int newY = y + xDiff;
                    if(!treeMap[newY][newX])continue;
                    if(!treeMap[newY-yDiff][newX-xDiff])continue;
                    total2++;
                    if(y==i)total1++;
                }
            }
        }
    }
    cout << total1<< endl;
    cout << total2<< endl;
}

int main()
{
    solve();
    return 0;
}

