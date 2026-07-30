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
#include <exception>
#include <stack>

const int INF = std::numeric_limits<int>::max();

class GAGraph{
    private:
        GraphReader _reader;
        AdjacencyMatrix _adjMatrix;
        AdjacencyList _adjList;
        IncidenceMatrix _incMatrix;
        std::map<std::pair<int,int>, std::string> _edgeProp;
        std::map<int, std::string> _vertProp;
        std::map<int, int> _dfsTree;
        std::map<int, int> _bfsTree;
        std::vector<bool> _visited;
        std::vector<std::vector<int>> _shortestPaths;
        int _verticesCount;
        int _edgesCount;
        bool _directed;
    public:
        GAGraph() : _adjMatrix({0,0}), _adjList({0,0}), _incMatrix({0,0,0}), _verticesCount(0), _directed(true) {};
        GAGraph(const GAGraph& other) = delete;
        GAGraph(GAGraph&& other) = delete;
        GAGraph& operator= (GAGraph&& other) = delete;
        GAGraph& operator= (const GAGraph& other) = delete;
        AdjacencyMatrix& adjMatrix();
        AdjacencyList& adjList();
        IncidenceMatrix& incMatrix();
        std::vector<int> shortestPath(int vert);
        const std::vector<std::vector<int>>& shortestPaths();


        void setSize(int size, int edges = 0);
        void render(std::ostream& out);
        void addEdgeProperty(int source, int destination, std::string name, std::string value);
        void addVertProperty(int vert, std::string name, std::string value);
        void addEdge(int source, int destination, int weight = 0);
        void delEdge(int source=-1, int destination=-1, int edge=-1);
        
        
        void dfs(int node=0);
        void getDfsTree(int vert=0);
        void bfs(int node=0);
        void getBfsTree();
        void setDirection(bool isdir);
        void bellmanFord(uint64_t vert);
        void dijkstra(uint64_t vert);
        void floydWarshall();

        void buildAdjacencyMatrixFromAdjacencyList();
        void buildAdjacencyMatrixFromIncMatrix();

        void buildAdjacencyListFromAdjacencyMatrix();
        void buildAdjacencyListFromIncMatrix();

        void buildIncMatrixFromAdjacencyMatrix();
        void buildIncMatrixFromAdjacencyList();

        
        int size();
        int numberOfEdges();
        
        bool direction();
        bool isEdge(int source, int destination);
        bool isConnected();
        bool isStronglyConnected();
        void fillOrder(int v, std::stack<int>& Stack);
        void dfs_transpose(int v);
};

#endif