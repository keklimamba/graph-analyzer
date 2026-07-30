#ifndef ADJACENCYLIST_H
#define ADJACENCYLIST_H

#include <vector>
#include <unordered_map>
#include <algorithm>

class AdjacencyList {
private:
    std::vector<std::vector<std::pair<int,int>>> _list;
    bool _directed;
    int _verticesCount = 0;
    int _edgesCount = 0;
public:
    AdjacencyList(int vertices, bool direction);
    void addEdge(int vertex1, int vertex2, int weight = 1, bool dir = false);
    void delEdge(int vertex1, int vertex2);
    bool isEdge(int vertex1, int vertex2) const;
    int size() const;
    int numberOfEdges();
    std::vector<std::vector<std::pair<int, int>>>& list();
    void setDirection(bool directed);
    void setSize(int vertices);
};

#endif
