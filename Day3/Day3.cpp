#include <vector>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void solve()
{
    constexpr unsigned char treeMap[] = {
        #embed "Input.txt"
        , '\0'
    };
    const int width = 141;
    int total1 = 0;
    int total2 = 0;
    for(int i=0;i < width;i++)
    {
        for(int j=0; j < width;j++)
        {
            if(treeMap[(i*(width+2))+j] != '#')continue;
            for(int y = i; y < width && y <= i+j;y++) //y <= i+j is when the bottom left corner will not have a negative x
            {
                for(int x=j+1;x < width && x+y < width+j;x++) //x+y < width+j is when the bottom right corner will be out of bounds
                {
                    if(treeMap[(y*(width+2))+x] != '#')continue;
                    int xDiff = x-j;
                    int yDiff = y-i;
                    int newX = x - yDiff;
                    int newY = y + xDiff;
                    if(treeMap[(newY*(width+2))+newX] != '#')continue;
                    if(treeMap[((newY-yDiff)*(width+2))+(newX-xDiff)] != '#')continue;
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

