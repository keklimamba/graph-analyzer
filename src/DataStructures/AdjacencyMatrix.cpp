#include "../../inc/DataStructures/AdjacencyMatrix.hpp"

AdjacencyMatrix::AdjacencyMatrix(int verticesCount, bool directed) : _verticesCount(verticesCount), _directed(directed) {
    _matrix.resize(verticesCount, std::vector<bool>(verticesCount, false));
}

void AdjacencyMatrix::addEdge(int source, int destination) {
    if (source >= 0 && source < _verticesCount && destination >= 0 && destination < _verticesCount) {
        _matrix[source][destination] = true;
        _matrix[destination][source] = _directed ? false : true;
    }
}

bool AdjacencyMatrix::isEdge(int source, int destination) const {
    if (source >= 0 && source < _verticesCount && destination >= 0 && destination < _verticesCount) {
        return _matrix[source][destination];
    }
    return false;
}
