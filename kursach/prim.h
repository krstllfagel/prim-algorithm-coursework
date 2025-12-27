#include <vector>
#include <string>

class PrimMST {
private:
    std::vector<std::vector<int>> graph;
    int totalWeight;
    std::vector<int> parent;
    bool isGraphLoaded;
    bool isAlgorithmRun;

    int findMinVertex(const std::vector<bool>& inMST, const std::vector<long long>& minEdge) const;

public:
    PrimMST();

    bool loadGraph(const std::string& filename);
    bool findMST(int startVertex);
    void displayResult() const;
    bool saveResult(const std::string& filename = "mst_result.txt") const;

    int getVertexCount() const { return graph.size(); }
    bool isLoaded() const { return isGraphLoaded; }
};
