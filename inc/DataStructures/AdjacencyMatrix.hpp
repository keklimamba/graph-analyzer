#ifndef ADJACENCYMATRIX_H
#define ADJACENCYMATRIX_H

#include <vector>



class AdjacencyMatrix {
private:
    std::vector<std::vector<int>> _matrix;
    int _verticesCount;
    int _edgesCount;
    bool _directed;
public:
    AdjacencyMatrix(int verticesCount, bool directed);
    void addEdge(int source, int destination, int weight = 1);
    void delEdge(int source, int destination);
    bool isEdge(int source, int destination) const;
    int size();
    int numberOfEdges();
    std::vector<std::vector<int>>& matrix();
    void setDirection(bool isdir);
    void setSize(int size);
};

#endif // ADJACENCYMATRIX_H
