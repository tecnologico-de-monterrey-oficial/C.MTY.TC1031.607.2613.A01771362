// Pamela Hernández
// A01771362
#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "Edge.h"
using namespace std;

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
    int findVertex(string vertex);
public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
};

int Graph::findVertex(string vertex) {
    // Busca el vértice y devuelve su posición dentro del vector.
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}

void Graph::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}




#endif /* Graph_h */