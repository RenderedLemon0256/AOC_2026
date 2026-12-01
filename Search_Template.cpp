#include <deque>
#include <unordered_map>
using namespace std;
struct node
{
    int x;
    int y;
};
deque<node> searchQueue;
unordered_map<int,bool> visitedNodes;
vector<int> buttonA;
vector<int> buttonB;
vector<int> target;

vector<node> getNeighbours(node currNode)
{
    //
}

void processNode(node currNode)
{
    visitedNodes[currNode.x+currNode.y*20000] = true;
    vector<node> neighbours = getNeighbours(currNode);
    for(node nd : neighbours)
    {
        searchQueue.push_front(nd);
    }
}

int getPath(vector<int>&target)
{
    visitedNodes.clear();
    while(searchQueue.size() > 0)searchQueue.pop_back();
    node startNode;
    startNode.x = 0;
    startNode.y = 0;
    searchQueue.push_front(startNode);
    while(searchQueue.size()>0)
    {
        node nextNode = searchQueue.front();
        searchQueue.pop_front();
        if(nextNode.x == target[0] && nextNode.y == target[1]){
            return 1;}
        processNode(nextNode);
    }
    return 0;
}