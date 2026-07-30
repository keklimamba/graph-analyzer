#include "../../inc/DataStructures/IncidenceMatrix.hpp"

IncidenceMatrix::IncidenceMatrix(int vertices, int edges, bool direction) {
    this->setSize(vertices, edges);
    _directed = direction;
}

void IncidenceMatrix::addEdge(int vertex1, int vertex2, int weight) {
    _edgesCount++;
    for(auto vert : _incMatrix) {
        vert.push_back({0,0});
    }
    _incMatrix[vertex1].back() = {vertex2, weight};
    if(!_directed) _incMatrix[vertex2].back()={vertex1, weight};
}

void IncidenceMatrix::delEdge(int edge) {
    if(!(_edgesCount > edge)) return;
    _edgesCount--;
    for(auto vert : _incMatrix) {
        vert.erase(vert.begin()+edge);
    }
}

bool IncidenceMatrix::isEdge(int vertex1, int vertex2) const {
    for(auto dest : _incMatrix[vertex1]){
        if (dest.first == vertex2) return true;
    }
    return false;
}

int IncidenceMatrix::size() const {
    return _incMatrix.size();
}

int IncidenceMatrix::numberOfEdges(){
    return this->_edgesCount;
}

std::vector<std::vector<std::pair<int,int>>>& IncidenceMatrix::matrix() {
    return _incMatrix;
}

void IncidenceMatrix::setDirection(bool directed) {
    _directed = directed;
}

void IncidenceMatrix::setSize(int vertices, int edges) {
    _edgesCount = edges;
    _verticesCount = vertices;
    _incMatrix.clear();
    _incMatrix.reserve(vertices);
    _incMatrix.assign(vertices, std::vector<std::pair<int,int>>(edges, {0,0}));
}

