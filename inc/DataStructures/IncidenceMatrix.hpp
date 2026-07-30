#ifndef INCIDENCEMATRIX_H
#define INCIDENCEMATRIX_H

#include <vector>

class IncidenceMatrix {
private:
    std::vector<std::vector<std::pair<int,int>>> _incMatrix;
    bool _directed;
    int _verticesCount;
    int _edgesCount;
public:
    IncidenceMatrix(int verticesCount, int edges, bool direction);
    void addEdge(int source, int destination, int weight = 1);
    void delEdge(int edge);
    bool isEdge(int vertex1, int vertex2) const;
    int size() const;
    int numberOfEdges();
    std::vector<std::vector<std::pair<int,int>>>& matrix();
    void setDirection(bool directed);
    void setSize(int vertices, int edges);
};

#endif // INCIDENCEMATRIX_H
