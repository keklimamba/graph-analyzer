#ifndef GRAPH_H
#define GRAPH_H
#include "../DataStructures/AdjacencyList.hpp"
#include "../DataStructures/AdjacencyMatrix.hpp"
#include "../DataStructures/IncidenceMatrix.hpp"
#include <map>
#include <utility>
#include <string>
#include <fstream>
#include <iostream>

class GAGraph{
    private:
        AdjacencyMatrix _adjMatrix;
        int _verticesCount;
        bool _directed;
        bool _withNegative;
        std::map<std::pair<int,int>, std::string> _edgeProp;
    public:
        GAGraph() : _adjMatrix({0,0}), _verticesCount(0), _directed(false), _withNegative(false) {};
        GAGraph(const GAGraph& other) = delete;
        GAGraph(GAGraph&& other) = delete;
        GAGraph& operator= (GAGraph&& other) = delete;
        GAGraph& operator= (const GAGraph& other) = delete;
        void setSize(int size);
        AdjacencyMatrix& adjMatrix();
        void render(std::ostream& out);
        void addEdgeProperty(int source, int destination, std::string name, std::string value);
        void addEdge(int source, int destination);
        void delEdge(int source, int destination);
        bool isEdge(int source, int destination);
};

#endif