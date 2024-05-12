#ifndef GRAPHREADER_H
#define GRAPHREADER_H

#include <vector>
#include <string>
#include <sstream>

class GraphReader {
public:
    enum class GraphType {
        AdjacencyMatrix,
        IncidenceMatrix,
        AdjacencyList
    };

    static std::vector<std::vector<bool>> readGraph(const std::string& filename, GraphType graphType);

private:
    static std::vector<std::vector<bool>> readAdjacencyMatrix(std::ifstream& file);
    static std::vector<std::vector<bool>> readIncidenceMatrix(std::ifstream& file);
    static std::vector<std::vector<bool>> readAdjacencyList(std::ifstream& file);
};

#endif // GRAPHREADER_H
