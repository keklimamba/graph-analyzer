#ifndef GRAPH_H
#define GRAPH_H
#include "../DataStructures/AdjacencyList.hpp"
#include "../DataStructures/AdjacencyMatrix.hpp"
#include "../DataStructures/IncidenceMatrix.hpp"
#include "../IO/GraphReader.hpp"
#include <map>
#include <utility>
#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <limits>
#include <queue>

class GAGraph{
    private:
        GraphReader _reader;
        AdjacencyMatrix _adjMatrix;
        int _verticesCount;
        bool _directed;
        bool _withNegative;
        std::map<std::pair<int,int>, std::string> _edgeProp;
        std::map<int, std::string> _vertProp;
        std::map<int, int> _dfsTree;
        std::map<int, int> _bfsTree;
        std::vector<bool> _visited;
    public:
        GAGraph() : _adjMatrix({0,0}), _verticesCount(0), _directed(true), _withNegative(false) {};
        GAGraph(const GAGraph& other) = delete;
        GAGraph(GAGraph&& other) = delete;
        GAGraph& operator= (GAGraph&& other) = delete;
        GAGraph& operator= (const GAGraph& other) = delete;
        void setSize(int size);
        AdjacencyMatrix& adjMatrix();
        void render(std::ostream& out);
        void addEdgeProperty(int source, int destination, std::string name, std::string value);
        void addVertProperty(int vert, std::string name, std::string value);
        void addEdge(int source, int destination);
        void delEdge(int source, int destination);
        bool isEdge(int source, int destination);
        void dfs(int node=0);
        void getDfsTree(int vert=0);
        void bfs(int node=0);
        void getBfsTree();
        void setDirection(bool isdir);
};

#endif