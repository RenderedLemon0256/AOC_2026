#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include "../Helpful_Commands.cpp"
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
        for(int y = i; y < width;y++)
        {
            int maxX = width;
            bool skip = false;
            bool decrementMaxX = false;
            for(int x=j+1;x < maxX;x++)
            {
                if(!treeMap[y][x])continue;
                int xDiff = x-j;
                int yDiff = y-i;
                int newX = x - yDiff;
                int newY = y + xDiff;
                //can't be under 0 in this phase
                if(newY >= width){
                    decrementMaxX = true;
                    break;} //the next loops of x are guaranteed to be out of range
                if(!treeMap[newY][newX])continue;
                newX -= xDiff;
                newY -= yDiff;
                if(newX < 0){ //when this is under x, all further coordinates will also be
                    skip = true;
                    break;
                }
                if(!treeMap[newY][newX])continue;
                total2++;
                if(y==i)total1++;
            }
            if(decrementMaxX)maxX--;
            if(skip)break;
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

