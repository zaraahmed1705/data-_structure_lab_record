
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Edge structure
struct Edge {
    int source;
    int destination;
    int distance;
};

// Sort edges according to distance
bool compare(Edge a, Edge b) {
    return a.distance < b.distance;
}

class Graph {
    int vertices;
    vector<Edge> edges;

    int parent[100];
    int rank[100];

public:

    // Constructor
    Graph(int v) {
        vertices = v;

        for (int i = 0; i < vertices; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    // Add connection between two kilns
    void addEdge(int u, int v, int distance) {
        Edge e;
        e.source = u;
        e.destination = v;
        e.distance = distance;

        edges.push_back(e);
    }

    // Find parent
    int findParent(int node) {
        if (parent[node] != node) {
            parent[node] = findParent(parent[node]);
        }

        return parent[node];
    }

    // Join two sets
    void unionSets(int u, int v) {
        int rootU = findParent(u);
        int rootV = findParent(v);

        if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        }
        else if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        }
        else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }
    }

    // Kruskal's MST Algorithm
    void KruskalMST() {

        sort(edges.begin(), edges.end(), compare);

        int totalDistance = 0;
        int edgeCount = 0;

        cout << "\nMinimum Spanning Tree Connections:\n";

        for (int i = 0; i < edges.size(); i++) {

            int u = edges[i].source;
            int v = edges[i].destination;

            int rootU = findParent(u);
            int rootV = findParent(v);

            // Check cycle
            if (rootU != rootV) {

                cout << "Kiln " << u << " - Kiln " << v
                     << " = " << edges[i].distance << " km" << endl;

                totalDistance += edges[i].distance;

                unionSets(u, v);

                edgeCount++;

                if (edgeCount == vertices - 1) {
                    break;
                }
            }
        }

        if (edgeCount != vertices - 1) {
            cout << "\nMST cannot be formed. Graph is disconnected.\n";
        }
        else {
            cout << "\nTotal Minimum Distance = "
                 << totalDistance << " km" << endl;
        }
    }
};

int main() {

    // Total 5 Brick Kilns
    Graph g(5);

    // Connections and distances between kilns
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 2);
    g.addEdge(2, 3, 4);
    g.addEdge(3, 4, 2);
    g.addEdge(2, 4, 5);
    g.addEdge(0, 4, 7);

    cout << "BRICK KILN PROJECT";
    cout << "\nMinimum Spanning Tree (MST)\n";

    g.KruskalMST();

    return 0;
}
