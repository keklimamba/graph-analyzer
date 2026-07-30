#include "../../inc/DataStructures/AdjacencyMatrix.hpp"
#include <iostream>

AdjacencyMatrix::AdjacencyMatrix(int verticesCount, bool directed) : _verticesCount(verticesCount), _directed(directed) {
    _matrix.resize(verticesCount, std::vector<int>(verticesCount, 0));
}

void AdjacencyMatrix::addEdge(int source, int destination, int weight) {
    if (source >= 0 && source < _verticesCount && destination >= 0 && destination < _verticesCount) {
        if(_directed || !(_matrix[source][destination] && _matrix[destination][source]) )_edgesCount++;
        _matrix[source][destination] = weight;
        _matrix[destination][source] = _directed ?  _matrix[destination][source] : weight;
    }
}

void AdjacencyMatrix::delEdge(int source, int destination){
    if (source >= 0 && source < _verticesCount && destination >= 0 && destination < _verticesCount) {
        if(_matrix[source][destination]) {_edgesCount--;
        _matrix[source][destination] = 0;
        _matrix[destination][source] = _directed ? _matrix[destination][source] : 0;
        }
    }
}

bool AdjacencyMatrix::isEdge(int source, int destination) const {
    if (source >= 0 && source < _verticesCount && destination >= 0 && destination < _verticesCount) {
        return _matrix[source][destination];
    }
    return false;
}

int AdjacencyMatrix::size(){
    return this->_verticesCount;
}

int AdjacencyMatrix::numberOfEdges(){
    return this->_edgesCount;
}

std::vector<std::vector<int>>& AdjacencyMatrix::matrix(){
    return this->_matrix;
} 

void AdjacencyMatrix::setDirection(bool isdir){
    this->_directed = isdir;
}

void AdjacencyMatrix::setSize(int size){
    this->_matrix.clear();
    this->_matrix.reserve(size);
    this->_matrix.assign(size, std::vector<int>(size, 0));
    this->_verticesCount = size;
    this->_edgesCount = 0;
}



