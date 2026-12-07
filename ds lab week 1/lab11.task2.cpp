
#include <iostream>
#include <vector>
#include <queue>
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

    // BFS Traversal
    void BFS(int start) {

        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {

            int vertex = q.front();
            q.pop();

            cout << vertex << " ";

            for (int i = 0; i < adj[vertex].size(); i++) {

                int neighbor = adj[vertex][i];

                if (!visited[neighbor]) {

                    visited[neighbor] = true;
                    q.push(neighbor);
                }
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

    cout << "BFS Traversal:" << endl;

    g.BFS(0);

    return 0;
}
