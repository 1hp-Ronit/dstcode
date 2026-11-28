#include <iostream>
#include <climits>
using namespace std;

const int V = 5;
const int INF = INT_MAX;

int minDistance(int dist[], bool visited[]){
    int minIndex = -1;
    int min = INF;
    for (int  i = 0 ; i<V; i++){
        if (!visited[i] && dist[i] < min){
            min = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void dijkstras(int graph[V][V], int source){
    int dist[V] = {INF};
    bool visited[V] = {false};

    dist[source] = 0;

    for (int count = 0; count < V-1; count++){
        int u = minDistance(dist, visited);
        visited[u] = true;
        for(int v = 0; v<V; v++){
            if(!visited[v] && graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v] && dist[u]!=INF){
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}