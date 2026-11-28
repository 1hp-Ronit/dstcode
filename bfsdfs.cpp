#include <iostream>
#include <vector>
#include <queue>

using namespace std;
// adjency matrix for DFS using stack
int adjMatrix[5][5] = {{0, 1, 1, 0, 0},
                       {1, 0, 0, 1, 1}, // A B D E C
                       {1, 0, 0, 0, 1},
                       {0, 1, 0, 0, 0},
                       {0, 1, 1, 0, 0}};

// adj list for BFS using queue
vector<int> adjlist[5] = {
    {1, 2},
    {0, 3, 4},
    {0, 4},  // A B C D E
    {1},
    {1, 2},
};

bool visitedDFS[5] = {false};

void DFS(int current)
{
    cout << char(current + 'A') << " ";
    visitedDFS[current] = true;

    for (int i = 0; i < 5; i++)
    {
        if (adjMatrix[current][i] == 1 && !visitedDFS[i])
        {
            DFS(i);
        }
    }
}


void BFS(int start){
    bool visitedBFS[5] = {false};
    queue<int> q;

    visitedBFS[start] = true;

    q.push(start);

    while (!q.empty()){
        int current = q.front();
        q.pop();

        cout << char(current + 'A') << " ";

        for (int neighbour : adjlist[current]){
            if (!visitedBFS[neighbour]){
                visitedBFS[neighbour] = true;
                q.push(neighbour);
            }
        }
    }

}

int main() {
    cout << "Starting location: A\n\n";

    cout << "DFS Path (Using Matrix): ";
    DFS(0); // Start DFS at location 0 (A)
    cout << "\n\n";

    cout << "BFS Path (Using List):   ";
    BFS(0); // Start BFS at location 0 (A)
    cout << "\n";

    return 0;
}