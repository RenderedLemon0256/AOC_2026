#include <vector>
#include <iostream>
#include <fstream>
#include <cmath>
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

#include <deque>
#include <unordered_map>
using namespace std;
struct node
{
    int num;
    int depth;
};
deque<node> searchQueue;
unordered_map<int,bool> visitedNodes;

vector<node> getNeighbours(node currNode,const vector<string> buttons)
{
    vector<node> nodes;
    int currNum = currNode.num;
    int depth = currNode.depth;
    if(depth == 3)return nodes;
    for(string button : buttons)
    {
        if(button.size() == 3) //[?]
        {
            int newNum = currNum * 10 + (button[1]-'0');
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 4 && button[1] == '/')
        {
            int newNum = currNum / (button[2]-'0');
            node newNode;
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            visitedNodes[newNum] = true;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 4 && button[1] == '*')
        {
            int newNum = currNum * (button[2]-'0');
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 5)
        {
            string newNumString = "";
            int copyCurrNum = currNum;
            while(copyCurrNum > 0)
            {;
                newNumString = newNumString+char((copyCurrNum%8)+'0');
                copyCurrNum /= 8;
            }
            int newNum = 0;
            for(int i = 0;i <newNumString.size();i++)
            {
                newNum += (newNumString[i]-'0') * pow(10,i);
            }
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 6 && button[1] == 'b')
        {
            int newNum = currNum / 10;
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 6 && button[2] == '-')
        {
            char replaced = button[1];
            char replacer = button[4];
            string stringNum = to_string(currNum);
            for(int i =0; i < stringNum.size();i++)
            {
                if(stringNum[i] == replaced)stringNum[i] = replacer;
            }
            int newNum = atoi(stringNum.c_str());
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
    }
    return nodes;
}

void processNode(node currNode,const vector<string> buttons)
{
    vector<node> neighbours = getNeighbours(currNode,buttons);
    for(node nd : neighbours)
    {
        searchQueue.push_back(nd);
    }
}

int getTotal(const vector<string> buttons)
{
    int total = 0;
    visitedNodes.clear();
    while(searchQueue.size() > 0)searchQueue.pop_back();
    visitedNodes[0] = true;
    node startNode;
    startNode.depth = 0;
    startNode.num = 0;
    searchQueue.push_front(startNode);
    while(searchQueue.size()>0)
    {
        node nextNode = searchQueue.front();
        searchQueue.pop_front();
        total += nextNode.num;
        processNode(nextNode,buttons);
    }
    return total;
}

void part1()
{
    vector<string> buttons = stripWords(readInput()[0]);
    cout << getTotal(buttons) << endl;
}

vector<node> getFullNeighbours(node currNode,const vector<string> buttons)
{
    vector<node> nodes;
    int currNum = currNode.num;
    int depth = currNode.depth;
    for(string button : buttons)
    {
        if(button.size() == 3) //[?]
        {
            int newNum = currNum * 10 + (button[1]-'0');
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            if(to_string(newNum).size() > 4)continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 4 && button[1] == '/')
        {
            int newNum = currNum / (button[2]-'0');
            node newNode;
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            if(to_string(newNum).size() > 4)continue;
            visitedNodes[newNum] = true;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 4 && button[1] == '*')
        {
            int newNum = currNum * (button[2]-'0');
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            if(to_string(newNum).size() > 4)continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 5)
        {
            string newNumString = "";
            int copyCurrNum = currNum;
            while(copyCurrNum > 0)
            {;
                newNumString = newNumString+char((copyCurrNum%8)+'0');
                copyCurrNum /= 8;
            }
            int newNum = 0;
            for(int i = 0;i <newNumString.size();i++)
            {
                newNum += (newNumString[i]-'0') * pow(10,i);
            }
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            if(to_string(newNum).size() > 4)continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 6 && button[1] == 'b')
        {
            int newNum = currNum / 10;
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            if(to_string(newNum).size() > 4)continue;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
        if(button.size() == 6 && button[2] == '-')
        {
            char replaced = button[1];
            char replacer = button[4];
            string stringNum = to_string(currNum);
            for(int i =0; i < stringNum.size();i++)
            {
                if(stringNum[i] == replaced)stringNum[i] = replacer;
            }
            int newNum = atoi(stringNum.c_str());
            if(visitedNodes.find(newNum) != visitedNodes.end())continue;
            if(to_string(newNum).size() > 4)continue;;
            visitedNodes[newNum] = true;
            node newNode;
            newNode.num = newNum;
            newNode.depth = depth+1;
            nodes.push_back(newNode);
            continue;
        }
    }
    return nodes;
}

void processFullNode(node currNode,const vector<string> buttons)
{
    vector<node> neighbours = getFullNeighbours(currNode,buttons);
    for(node nd : neighbours)
    {
        searchQueue.push_back(nd);
    }
}

int getFullTotal(const vector<string> buttons)
{
    long long total = 0;
    visitedNodes.clear();
    while(searchQueue.size() > 0)searchQueue.pop_back();
    visitedNodes[0] = true;
    node startNode;
    startNode.depth = 0;
    startNode.num = 0;
    searchQueue.push_front(startNode);
    while(searchQueue.size()>0)
    {
        node nextNode = searchQueue.front();
        searchQueue.pop_front();
        total += nextNode.num;
        processFullNode(nextNode,buttons);
    }
    return total;
}

void part2()
{
    vector<string> buttons = stripWords(readInput()[0]);
    cout << getFullTotal(buttons) << endl;
}

int main()
{
    part1();
    part2();
    return 0;
}