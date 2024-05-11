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
                    out<<src<<"--"<<dest;
                    if( this->_edgeProp.find({src,dest})!= _edgeProp.end()){
                        out<<"[ " << _edgeProp[{src,dest}]<<" ]";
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
void GAGraph::addEdgeProperty(int source,int destination, std::string name, std::string value){
    if(this->isEdge(source, destination)){
        this->_edgeProp[{source,destination}]=name+" = "+value;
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