#include "../../inc/Graph/Graph.hpp"
//complete
AdjacencyMatrix& GAGraph::adjMatrix(){
    return this->_adjMatrix;
}
void GAGraph::setSize(int size){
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

void GAGraph::dfs(int node = 0) {
    this->_visited[node] = true;
    for (int nextNode = 0; nextNode < this->_adjMatrix.size(); ++nextNode) {
        if (this->_adjMatrix.isEdge(node,nextNode) && !this->_visited[nextNode]) { 
            this->_dfsTree.insert({nextNode, node}); 
            dfs(nextNode);
        }
    }
}

void GAGraph::getDfsTree(){
    this->_visited.reserve(this->_verticesCount);
    this->_visited.assign(this->_visited.size(), false);
    this->_dfsTree.clear();
    this->dfs();
    std::cout << "Дерево обхода в глубину:" << std::endl;
    for (const auto& entry : _dfsTree) {
        std::cout << "Вершина " << entry.first << ", предок: " << entry.second << std::endl;
        this->addEdgeProperty(entry.second, entry.first, "color", "red");
    }
    std::ofstream out("out.gv");
    this->render(out);
    out.close();
    system("dot -Tsvg out.gv > out.svg");
    system("display out.svg");
}
