#include <iostream>
#include <climits>

using namespace std;

#define V 5 // Total number of campus buildings

void primsMST(int graph[V][V])
{
    bool visited[V] = {false};
    int edgesSelected = 0; // we need n-1 that is V-1
    int totalCost = 0;

    // Step 1: Start from building 0
    visited[0] = true;

    cout << "Selected Cable Connections:\n";
    cout << "Edge \t\tCost\n";

    while (edgesSelected < V - 1)
    {
        int min_cost = INT_MAX;

        int u = -1;
        int v = -1;
        // Scan every building i in our connected territory
        for (int i = 0; i < V; i++)
        {
            if (visited[i])
            {
                // Check all neighbors j of visited i
                for (int j = 0; j < V; j++)
                {
                    if (!visited[j] && graph[i][j] > 0 && graph[i][j] < min_cost)
                    {
                        min_cost = graph[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }
    // Add the cheapest cable found in our network
    totalCost+=min_cost;
    visited[v] = true;
    edgesSelected+=1;
    cout << "Building " << u << " - " << v << "\t" << min_cost << "\n";
    }

    cout << "--------------------\n";
    cout << "Total Minimum Cost: " << totalCost << "\n";
}

int main()
{

    int campusGraph[V][V] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}};



        primsMST(campusGraph);

    return 0;
}
