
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

    // Add Edge between locations
    void addEdge(int u, int v) {

        if (u < 0 || v < 0 ||
            u >= vertices || v >= vertices) {
            cout << "Invalid Location!" << endl;
            return;
        }

        adj[u].push_back(v);
        adj[v].push_back(u);

        cout << "Connection Added Successfully!" << endl;
    }

    // Display Graph
    void displayGraph() {

        cout << "\nCampus Connections:" << endl;

        for (int i = 0; i < vertices; i++) {

            cout << "Location " << i << " -> ";

            for (int j = 0; j < adj[i].size(); j++) {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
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

    // Reset Visited Array
    void resetVisited() {

        for (int i = 0; i < vertices; i++) {
            visited[i] = false;
        }
    }

    // BFS Traversal
    void BFS(int start) {

        resetVisited();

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

    // Start DFS
    void startDFS(int start) {

        resetVisited();

        cout << "\nDFS Traversal:" << endl;

        DFS(start);

        cout << endl;
    }
};

int main() {

    Graph g(5);

    int choice;
    int u, v;

    do {

        cout << "\n===== UNIVERSITY CAMPUS NAVIGATION =====" << endl;

        cout << "0. Location 0 - Main Gate" << endl;
        cout << "1. Location 1 - Library" << endl;
        cout << "2. Location 2 - Cafeteria" << endl;
        cout << "3. Location 3 - Computer Lab" << endl;
        cout << "4. Location 4 - Administration Block" << endl;

        cout << "\n1. Add Connection" << endl;
        cout << "2. Display Graph" << endl;
        cout << "3. DFS Traversal" << endl;
        cout << "4. BFS Traversal" << endl;
        cout << "5. Exit" << endl;

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:

                cout << "Enter First Location: ";
                cin >> u;

                cout << "Enter Second Location: ";
                cin >> v;

                g.addEdge(u, v);

                break;

            case 2:

                g.displayGraph();

                break;

            case 3:

                cout << "Enter Starting Location: ";
                cin >> u;

                if (u >= 0 && u < 5) {
                    g.startDFS(u);
                }
                else {
                    cout << "Invalid Location!" << endl;
                }

                break;

            case 4:

                cout << "Enter Starting Location: ";
                cin >> u;

                if (u >= 0 && u < 5) {
                    cout << "\nBFS Traversal:" << endl;
                    g.BFS(u);
                    cout << endl;
                }
                else {
                    cout << "Invalid Location!" << endl;
                }

                break;

            case 5:

                cout << "Exiting Program..." << endl;

                break;

            default:

                cout << "Invalid Choice!" << endl;
        }

    } while (choice != 5);

    return 0;
}
