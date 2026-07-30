#include "../../inc/Graph/Graph.hpp"

AdjacencyMatrix& GAGraph::adjMatrix(){
    return this->_adjMatrix;
}

AdjacencyList& GAGraph::adjList(){
    return this->_adjList;
}

IncidenceMatrix& GAGraph::incMatrix(){
    return this->_incMatrix;
}

std::vector<int> GAGraph::shortestPath(int vert){
    bellmanFord(vert);
    return _shortestPaths[vert];
}

const std::vector<std::vector<int>>& GAGraph::shortestPaths(){
    return _shortestPaths;
}

void GAGraph::setSize(int size, int edges){
    this->_adjMatrix.setSize(size);
    this->_adjList.setSize(size);
    this->_incMatrix.setSize(size ,edges);
    this->_edgesCount = edges;
    this->_verticesCount = size;
    this->_shortestPaths.resize(size);
}

void GAGraph::render(std::ostream& out){
    out<<(this->_directed ? "digraph": "graph")<< " GAGraph{\nrankdir =LR\n";

    if (this->_adjMatrix.size()){
        for(int src = 0; src < this->_verticesCount; src++){
            for(int dest = (_directed ? 0 : src);dest < this->_verticesCount; dest++){
                if(_adjMatrix.isEdge(src,dest)){
                    out<<src<<(_directed ? "->" : "--")<<dest;
                    if(this->_directed){
                        if (this->_edgeProp.find({src,dest})!= _edgeProp.end()) {
                            out<<"[ " << _edgeProp[{src,dest}]<<" ]";
                        }
                    } else {
                        if (this->_edgeProp.find({src,dest})!= _edgeProp.end()) {
                            out<<"[ " << _edgeProp[{src,dest}]<<" ]";
                        } else if (this->_edgeProp.find({dest,src})!= _edgeProp.end()){
                            out<<"[ " << _edgeProp[{dest,src}]<<" ]";
                        }
                    }
                    out<<'\n';
                }
            }
        }
    }
    out<<"\n}";
    return;

}

void GAGraph::addVertProperty(int vert, std::string name, std::string value){
    if(vert<this->_verticesCount){
        this->_vertProp[vert]=name+" = "+value;
    }
}

void GAGraph::addEdgeProperty(int source,int destination, std::string name, std::string value){
    if(this->isEdge(source, destination)){
        this->_edgeProp[{source,destination}]=name+" = "+value;
    } else {
        std::cout<<source<<' '<< destination<<'\n';
    }
}

bool GAGraph::isEdge(int source, int destination){
    if(this->_adjMatrix.size()){
        return this->_adjMatrix.isEdge(source, destination);
    } else if (this->_adjList.size()){
        return this->_adjList.isEdge(source, destination);
    } else if (this->_incMatrix.size()){
        return this->_incMatrix.isEdge(source, destination);
    }
    return false;
}

void GAGraph::addEdge(int source, int destination, int weight){
    this->_edgesCount++;
    this->_adjMatrix.addEdge(source, destination, weight);
    this->_adjList.addEdge(source,destination, weight);
    this->_incMatrix.addEdge(source,destination, weight);
}

void GAGraph::delEdge(int source, int destination, int edge){
    if(isEdge(source, destination)){
        this->_edgesCount--;
    }
    this->_adjMatrix.delEdge(source, destination);
    this->_adjList.delEdge(source, destination);
    this->_incMatrix.delEdge(edge);
}

void GAGraph::setDirection(bool isdir){
    this->_directed = isdir;
    _adjMatrix.setDirection(isdir);
    _adjList.setDirection(isdir);
    _incMatrix.setDirection(isdir);
}

void GAGraph::dfs(int node) {
    if(_visited[node]) return;
    this->_visited[node] = true;
    for (int nextNode = 0; nextNode < this->_adjMatrix.size(); ++nextNode) {
        if (this->isEdge(node,nextNode) && !this->_visited[nextNode]) { 
            this->_dfsTree.insert({nextNode, node}); 
            dfs(nextNode);
        }
    }
}

void GAGraph::getDfsTree(int vert){
    this->_visited.reserve(this->_verticesCount);
    this->_visited.assign(this->_visited.size(), false);
    this->_dfsTree.clear();
    this->_edgeProp.clear();
    this->dfs(vert);
    for (const auto& entry : _dfsTree) {
        this->addEdgeProperty(entry.second, entry.first, "color", "red");
    }
    std::ofstream out("dfs.gv");
    this->render(out);
    out.close();
    if (system("dot -Tsvg dfs.gv > dfs.svg")) throw std::runtime_error("Problems rendering graph.");
}

void GAGraph::bfs(int node){
    std::queue<int> q;
    this->_visited[node] = true;
    q.push(node);
    while (!q.empty()) {
        int current = q.front(); q.pop();
        for (int neighbor = 0; neighbor < this->_verticesCount; ++neighbor) {
            if (this->isEdge(current, neighbor) && !this->_visited[neighbor]) {
                this->_visited[neighbor] = true;
                this->_bfsTree.insert({neighbor, current});
                q.push(neighbor);
            }
        }
    }
}

void GAGraph::getBfsTree(){
    this->_visited.reserve(this->_verticesCount);
    this->_visited.assign(this->_visited.size(), false);
    this->_bfsTree.clear();
    this->_edgeProp.clear();
    this->bfs();
    for (const auto& entry : _bfsTree) {
        this->addEdgeProperty(entry.second, entry.first, "color", "red");
    }
    std::ofstream out("bfs.gv");
    this->render(out);
    out.close();
    if (system("dot -Tsvg bfs.gv > bfs.svg")) throw std::runtime_error("Problems rendering graph.");
}

void GAGraph::bellmanFord(uint64_t vert){
    std::vector<int> distance(_verticesCount, INF);
    distance[vert] = 0;

    for (int i = 1; i < _verticesCount; ++i) {
        for (int u = 0; u < _verticesCount; ++u) {
            for (const auto& edge : _adjList.list()[u]) {
                int v = edge.first;
                int weight = edge.second;
                if (distance[u] != INF && distance[u] + weight < distance[v]) {
                    distance[v] = distance[u] + weight;
                }
            }
        }
    }

/*

   ***Negative cycle detection***

    for (int u = 0; u < _verticesCount; ++u) {
        for (const auto& edge : _adjList.list()[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (distance[u] != INF && distance[u] + weight < distance[v]) {
                std::cout << "Graph contains negative cycle." << std::endl;
                return;
            }
        }
    }
*/

    _shortestPaths[vert] = distance;

/*
    for (int i = 0; i < _verticesCount; ++i) {
        if (distance[i] == INF) {
            std::cout << "Distance from " << vert << " to " << i << ": INF" << std::endl;
        } else {
            std::cout << "Distance from " << vert << " to " << i << ": " << distance[i] << std::endl;
        }
    }
*/
}

void GAGraph::dijkstra(uint64_t vert){
    _shortestPaths[vert].assign(_verticesCount, INF);
    _shortestPaths[vert][vert] = 0;

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> pq;
    pq.emplace(0, vert);

    while (!pq.empty()) {
        int distance = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (distance > _shortestPaths[vert][u]) {
            continue;
        }

        for (const auto& edge : _adjList.list()[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (_shortestPaths[vert][u] + weight < _shortestPaths[vert][v]) {
                _shortestPaths[vert][v] = _shortestPaths[vert][u] + weight;
                pq.emplace(_shortestPaths[vert][v], v);
            }
        }
    }
/*
    for (int i = 0; i < _verticesCount; ++i) {
        if (_shortestPaths[vert][i] == INF) {
            std::cout << "Distance from " << vert << " to " << i << ": INF" << std::endl;
        } else {
            std::cout << "Distance from " << vert << " to " << i << ": " << _shortestPaths[vert][i] << std::endl;
        }
    }
*/
}

void GAGraph::floydWarshall()
{
    _shortestPaths.clear();
    _shortestPaths.assign(_verticesCount, std::vector<int>(_verticesCount));

    for(int source = 0; source < _verticesCount; source++)
        for(int destination = 0; destination < _verticesCount; destination++){
            _shortestPaths[source][destination] = _adjMatrix.matrix()[source][destination] ? _adjMatrix.matrix()[source][destination] : INF; 
            if(destination == source) _shortestPaths[source][destination] = 0;
        }

    for (int k = 0; k < _verticesCount; ++k) {
        for (int i = 0; i < _verticesCount; ++i) {
            for (int j = 0; j < _verticesCount; ++j) {
                if (_shortestPaths[i][k] != INF && _shortestPaths[k][j] != INF && _shortestPaths[i][k] + _shortestPaths[k][j] < _shortestPaths[i][j]) {
                    _shortestPaths[i][j] = _shortestPaths[i][k] + _shortestPaths[k][j];
                }
            }
        }
    }
}

void GAGraph::buildAdjacencyMatrixFromAdjacencyList() {
    _adjMatrix.setSize(_adjList.size());
    for (int i = 0; i < _verticesCount; ++i) {
        for (const auto& edge : _adjList.list()[i]) {
            int j = edge.first;
            int weight = edge.second;
            _adjMatrix.addEdge(i,j,weight);
        }
    }
}

void GAGraph::buildAdjacencyListFromAdjacencyMatrix(){
    _adjList.setSize(_adjMatrix.size());
    for (int i = 0; i < _verticesCount; ++i) {
        for (int j = 0; j < _verticesCount; ++j) {
            if (_adjMatrix.matrix()[i][j]) {
                _adjList.addEdge(i, j, _adjMatrix.matrix()[i][j]);
            }
        }
    }
}

void GAGraph::buildAdjacencyMatrixFromIncMatrix(){
    int V = _verticesCount;
    int E = _edgesCount;

    _adjMatrix.setSize(V);

    for (int j = 0; j < E; ++j) {
        int source = -1, destionation = -1, weight = 0;

        for (int i = 0; i < V; ++i) {
            if (_incMatrix.matrix()[i][j].first != 0) {
                if (_incMatrix.matrix()[i][j].first == 1) {
                    source = i;
                } else if (_incMatrix.matrix()[i][j].first == -1) {
                    destionation = i;
                }
                weight = _incMatrix.matrix()[i][j].second;
            }
        }

        if (source != -1 && destionation != -1) {
            _adjMatrix.addEdge(source,destionation, weight);
        }
    }

    return;
}

int GAGraph::size(){
    return this->_verticesCount;
}

int GAGraph::numberOfEdges(){
    if(_adjMatrix.size()) return _adjMatrix.numberOfEdges();
    if(_incMatrix.size()) return _incMatrix.numberOfEdges();
    if(_adjList.size()) return _adjList.numberOfEdges();
    return 0;
}

bool GAGraph::direction(){
    return this->_directed;
}

bool GAGraph::isConnected(){
    int start = 0;
    while (start < _verticesCount && _adjList.list()[start].empty()) {
        start++;
    }
    if (start == _verticesCount) {
        return true;
    }

    this->_visited.reserve(this->_verticesCount);
    this->_visited.assign(this->_visited.size(), false);
    dfs(start);

    for (int i = 0; i < _verticesCount; i++) {
        if (!_adjList.list()[i].empty() && !_visited[i]) {
            return false;
        }
    }
    return true;
}

bool GAGraph::isStronglyConnected() {
    std::stack<int> Stack;
    std::fill(_visited.begin(), _visited.end(), false);
    for (int i = 0; i < _verticesCount; ++i) {
        if (!_visited[i]) {
            fillOrder(i, Stack);
        }
    }
    std::cout<<"1\n";

    std::fill(_visited.begin(), _visited.end(), false);
    std::cout<<"1\n";

    int startNode = Stack.top();
    dfs_transpose(startNode);
    std::cout<<"1\n";

    for (int i = 0; i < _verticesCount; ++i) {
        if (!_visited[i]) {
            return false;
        }
    }

    std::fill(_visited.begin(), _visited.end(), false);
    dfs(startNode);
    std::cout<<"1\n";

    for (int i = 0; i < _verticesCount; ++i) {
        if (!_visited[i]) {
            return false;
        }
    }

    return true;
}

void GAGraph::fillOrder(int v, std::stack<int>& Stack) {
    _visited[v] = true;
    std::cout<<v<<'\n';
    for (const auto& neighbor : _adjList.list()[v]) {
        if (!_visited[neighbor.first]) {
            fillOrder(neighbor.first, Stack);
        }
    }
    Stack.push(v);
}

void GAGraph::dfs_transpose(int v) {
    _visited[v] = true;
    for (int i = 0; i < _verticesCount; ++i) {
        for (const auto& neighbor : _adjList.list()[i]) {
            if (neighbor.first == v && !_visited[i]) {
                dfs_transpose(i);
            }
        }
    }
}