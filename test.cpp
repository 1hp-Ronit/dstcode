#include <iostream>
using namespace std;

int adjMatrix[5][5] = {{0, 1, 1, 0, 0},
                       {1, 0, 0, 1, 1}, // A B D E C
                       {1, 0, 0, 0, 1},
                       {0, 1, 0, 0, 0},
                       {0, 1, 1, 0, 0}};

bool visitedDFS[5] = {false};

void DFS(int current)
{
    visitedDFS[current] = true;
    cout << char('A' + current) << " ";

    for (int i = 0; i < 5; i++)
    {
        if (!visitedDFS[i] && adjMatrix[current][i] == 1)
        {
            DFS(i);
        }
    }
}

int main()
{
    DFS(0);
}