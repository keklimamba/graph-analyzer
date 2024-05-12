#ifndef ADJACENCYMATRIX_H
#define ADJACENCYMATRIX_H

#include <vector>

class AdjacencyMatrix {
private:
    std::vector<std::vector<bool>> _matrix;
    int _verticesCount;
    bool _directed;
public:
    AdjacencyMatrix(int verticesCount, bool directed);
    void addEdge(int source, int destination);
    void delEdge(int source, int destination);
    bool isEdge(int source, int destination) const;
    int size();
    std::vector<std::vector<bool>>& matrix();
    void setDirection(bool isdir);
    void setSize(int size);
};

#endif // ADJACENCYMATRIX_H
