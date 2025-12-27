#include "prim.h"
#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

PrimMST::PrimMST() : totalWeight(0), isGraphLoaded(false), isAlgorithmRun(false) {}

int PrimMST::findMinVertex(const vector<bool>& inMST,
    const vector<long long>& minEdge) const {
    int minVertex = -1;
    long long minValue = numeric_limits<long long>::max();

    for (size_t i = 0; i < graph.size(); ++i) {
        if (!inMST[i] && minEdge[i] < minValue) {
            minValue = minEdge[i];
            minVertex = static_cast<int>(i);
        }
    }

    return minVertex;
}

bool PrimMST::loadGraph(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file '" << filename << "'" << endl;
        return false;
    }

    int n;
    if (!(file >> n)) {
        cerr << "Error: Failed to read vertex count" << endl;
        return false;
    }

    if (n <= 0) {
        cerr << "Error: Invalid vertex count: " << n << endl;
        return false;
    }

    graph.assign(n, vector<int>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!(file >> graph[i][j])) {
                cerr << "Error: Failed to read matrix element at ["
                    << i << "][" << j << "]" << endl;
                graph.clear();
                return false;
            }

            if (graph[i][j] < 0) {
                cerr << "Error: Negative edge weight at ["
                    << i << "][" << j << "] = " << graph[i][j] << endl;
                graph.clear();
                return false;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (graph[i][j] != graph[j][i]) {
                int maxWeight = max(graph[i][j], graph[j][i]);
                graph[i][j] = graph[j][i] = maxWeight;
            }
        }
    }

    isGraphLoaded = true;
    isAlgorithmRun = false;
    return true;
}

bool PrimMST::findMST(int startVertex) {
    if (!isGraphLoaded) {
        cerr << "Error: No graph loaded" << endl;
        return false;
    }

    int n = static_cast<int>(graph.size());
    if (startVertex < 0 || startVertex >= n) {
        cerr << "Error: Start vertex " << startVertex
            << " is out of range [0, " << n - 1 << "]" << endl;
        return false;
    }

    vector<bool> inMST(n, false);
    vector<long long> minEdge(n, numeric_limits<long long>::max());
    parent.assign(n, -1);
    totalWeight = 0;

    minEdge[startVertex] = 0;
    int verticesProcessed = 0;

    for (int step = 0; step < n; ++step) {
        int current = findMinVertex(inMST, minEdge);

        if (current == -1) {
            if (verticesProcessed < n) {
                cerr << "Error: Graph is not connected. MST cannot be built for all vertices." << endl;
                isAlgorithmRun = false;
                return false;
            }
            break;
        }

        inMST[current] = true;
        totalWeight += minEdge[current];
        verticesProcessed++;

        for (int neighbor = 0; neighbor < n; ++neighbor) {
            int edgeWeight = graph[current][neighbor];

            if (edgeWeight > 0 && !inMST[neighbor] &&
                static_cast<long long>(edgeWeight) < minEdge[neighbor]) {
                minEdge[neighbor] = edgeWeight;
                parent[neighbor] = current;
            }
        }
    }

    isAlgorithmRun = true;
    return true;
}

void PrimMST::displayResult() const {
    if (!isAlgorithmRun) {
        cout << "Error: MST has not been computed yet." << endl;
        return;
    }

    cout << "Minimum spanning tree built successfully." << endl;
    cout << "Total MST weight: " << totalWeight << endl;
    cout << "Edges of minimum spanning tree:" << endl;

    for (size_t i = 0; i < parent.size(); ++i) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i << endl;
        }
    }

    cout << "-------------------------------------------" << endl;
}

bool PrimMST::saveResult(const std::string& filename) const {
    if (!isAlgorithmRun) {
        cerr << "Error: Cannot save result - MST not computed" << endl;
        return false;
    }

    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot create file '" << filename << "'" << endl;
        return false;
    }

    file << totalWeight << endl;
    for (size_t i = 0; i < parent.size(); ++i) {
        if (parent[i] != -1) {
            file << parent[i] << " " << i << endl;
        }
    }

    file.close();
    cout << "Result saved to file: " << filename << endl;
    return true;
}