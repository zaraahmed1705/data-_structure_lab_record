
#include <iostream>
#include <vector>
using namespace std;

class Graph {
public:
    int vertices;
    vector<int> adj[100];
    bool visited[100];

    Graph(int v) {
        vertices = v;

        for (int i = 0; i < vertices; i++) {
            visited[i] = false;
        }
    }

    // Add Edge
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Recursive DFS
    void DFS(int vertex) {

        visited[vertex] = true;

        cout << vertex << " ";

        for (int i = 0; i < adj[vertex].size(); i++) {

            int neighbor = adj[vertex][i];

            if (!visited[neighbor]) {
                DFS(neighbor);
            }
        }
    }
};

int main() {

    Graph g(5);

    // Add edges
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);

    cout << "DFS Traversal:" << endl;

    g.DFS(0);

    return 0;
}
