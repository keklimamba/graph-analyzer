#include "../../inc/Graph/Graph.hpp"
//complete
AdjacencyMatrix& GAGraph::adjMatrix(){
    return this->_adjMatrix;
}
//uncomplete
void GAGraph::setSize(int size){
    this->_adjMatrix.matrix().assign(size, std::vector<bool>(size, false));
    this->_adjMatrix.setSize(size);
    this->_verticesCount = size;
}
//uncomplete
void GAGraph::render(std::ostream& out){
    out<<(this->_directed ? "digraph": "graph")<< " GAGraph{\n";
    //if adjacency matrix initialized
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

                    out<<";\n";
                }
            }
        }
        out<<"\n}";
        return;
    }

}
//complete
void GAGraph::addVertProperty(int vert, std::string name, std::string value){
    if(vert<this->_verticesCount){
        this->_vertProp[vert]=name+" = "+value;
    }
}
//complete
void GAGraph::addEdgeProperty(int source,int destination, std::string name, std::string value){
    if(this->isEdge(source, destination)){
        this->_edgeProp[{source,destination}]=name+" = "+value;
    } else {
        std::cout<<source<<' '<< destination<<'\n';
    }
}
//uncomplete
bool GAGraph::isEdge(int source, int destination){
    if(this->_adjMatrix.size()){
        return this->_adjMatrix.isEdge(source, destination);
    }
    return false;
}
//uncomplete
void GAGraph::addEdge(int source, int destination){
    this->_adjMatrix.addEdge(source, destination);
}
//uncomplete
void GAGraph::delEdge(int source, int destination){
    this->_adjMatrix.delEdge(source, destination);
}
void GAGraph::setDirection(bool isdir){
    this->_directed = isdir;
    _adjMatrix.setDirection(isdir);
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
    system("dot -Tsvg dfs.gv > dfs.svg");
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
        std::cout<<'\n';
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
    system("dot -Tsvg bfs.gv > bfs.svg");
}
