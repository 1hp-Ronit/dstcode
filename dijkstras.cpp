#include <iostream>
using namespace std;

const int V = 5;
const int INF = 99999;

// Function to find the vertex with minimum distance
int minDistance(int dist[], bool visited[]) {

    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < V; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            minIndex = i;
        }
    }

    return minIndex;
}

// Dijkstra's Algorithm
void dijkstra(int graph[V][V], int source) {

    int dist[V] = {INF};
    bool visited[V] = {false};

    // // Initialize
    // for (int i = 0; i < V; i++) {
    //     dist[i] = INF;
    //     visited[i] = false;
    // }

    dist[source] = 0;

    // Repeat V-1 times
    for (int count = 0; count < V - 1; count++) {

        int u = minDistance(dist, visited);

        visited[u] = true;

        // Update distances of adjacent vertices
        for (int v = 0; v < V; v++) {

            if (!visited[v] &&
                graph[u][v] != 0 &&
                dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "Vertex\tDistance from Source\n";

    for (int i = 0; i < V; i++) {
        cout << i << "\t" << dist[i] << endl;
    }
}

int main() {

    int graph[V][V] = {

        {0,10,0,0,5},
        {0,0,1,0,2},
        {0,0,0,4,0},
        {7,0,6,0,0},
        {0,3,9,2,0}

    };

    dijkstra(graph, 0);

    return 0;
}