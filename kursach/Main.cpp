#include "prim.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    PrimMST mst;

    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <input_file> [start_vertex]" << endl;
        cerr << "  <input_file>    - path to graph file" << endl;
        cerr << "  [start_vertex]  - start vertex (default: 0)" << endl;
        return 1;
    }

    string filename = argv[1];
    int startVertex = 0;

    if (argc > 2) {
        try {
            startVertex = stoi(argv[2]);
        }
        catch (const invalid_argument& e) {
            cerr << "Error: Start vertex must be an integer" << endl;
            return 1;
        }
    }

    if (!mst.loadGraph(filename)) {
        return 1;
    }

    if (startVertex < 0 || startVertex >= mst.getVertexCount()) {
        cerr << "Error: Start vertex " << startVertex
            << " is out of range [0, " << mst.getVertexCount() - 1 << "]" << endl;
        return 1;
    }

    if (!mst.findMST(startVertex)) {
        return 1;
    }

    mst.displayResult();

    string outputFilename = "mst_result.txt";
    mst.saveResult(outputFilename);

    return 0;
}