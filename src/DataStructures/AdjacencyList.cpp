#include "../../inc/DataStructures/AdjacencyList.hpp"

AdjacencyList::AdjacencyList(int vertices, bool direction) {
    this->setSize(vertices);
    _directed = direction;
}

void AdjacencyList::addEdge(int vertex1, int vertex2, int weight, bool dir) {
    _list[vertex1].push_back({vertex2, weight});
    if (!_directed) _list[vertex2].push_back({vertex1,weight});
    _edgesCount++;
}

void AdjacencyList::delEdge(int vertex1, int vertex2) {
    auto& edges = _list[vertex1];
    auto it = edges.begin();
    for(; it != edges.end(); it++){
        if (it->first == vertex2) break;
    }
    if (it != edges.end()) {
        std::swap(*it, edges.back());
        edges.pop_back();
        _edgesCount--;
    }
    if (!_directed) {
        auto& edges2 = _list[vertex2];
        auto it2 = edges2.begin();
        for(; it2 != edges2.end(); it2++){
            if (it2->first == vertex1) break;
        }
        if (it2 != edges2.end()) {
            std::swap(*it2, edges2.back());
            edges2.pop_back();
        }
    }
}

bool AdjacencyList::isEdge(int vertex1, int vertex2) const {
    auto& edges = _list[vertex1];
    auto it = edges.begin();
    for(; it != edges.end(); it++){
        if (it->first == vertex2) break;
    }
    if (!_directed){
        auto& edges = _list[vertex2];
        auto it2 = edges.begin();
        for(; it2 != edges.end(); it2++){
            if (it2->first == vertex1) break;
        }
        return it != _list.at(vertex1).end() || it2 != _list.at(vertex2).end();
    }
    return it != _list.at(vertex1).end();
}

int AdjacencyList::size() const {
    return _verticesCount;
}

int AdjacencyList::numberOfEdges(){
    return this->_edgesCount;
}

std::vector<std::vector<std::pair<int,int>>>& AdjacencyList::list() {
    return _list;
}

void AdjacencyList::setDirection(bool directed) {
    _directed = directed;
}

void AdjacencyList::setSize(int vertices) {
    this->_list.clear();
    this->_list.resize(vertices);
    this->_list.assign(vertices, std::vector<std::pair<int ,int>>());
    this->_verticesCount = vertices;
    this->_edgesCount = 0;
}
