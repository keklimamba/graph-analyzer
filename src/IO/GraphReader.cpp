#include "../../inc/IO/GraphReader.hpp"

void GraphReader::readAdjacencyMatrix(const std::string& filename, AdjacencyMatrix& matrix) {
    std::string line;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("File opening error.");
    }
    uint64_t source = 0;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int num;
        uint64_t dest = 0;
        while (iss >> num) {
            dest++;
            if(num){
                matrix.addEdge(source,dest,num);
            }
        }
        source++;
    }
}

void GraphReader::readIncidenceMatrix(const std::string& filename, IncidenceMatrix& matrix) {
    std::vector<std::vector<std::pair<int,int>>> graph;
    std::string line;
    std::ifstream file(filename);
    uint64_t edges = 0, vert = 0;
    if (!file.is_open()) {
        throw std::runtime_error("File opening error.");
    }
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::vector<std::pair<int,int>> row;
        vert++;
        int num; int dest = 0;
        while(iss>>num){
            dest++;
            row.push_back({dest, num});
            if (num) edges++;
        }
        graph.push_back(row);
    }
    file.close();
    matrix.matrix() = graph;
    matrix.setSize(vert, edges); 
    return;
}

void GraphReader::readAdjacencyList(const std::string& filename, AdjacencyList& list) {
    std::string line;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("File opening error.");
    }
    uint64_t source = 0, flag = 0;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        uint64_t dest=0, num;
        while(iss>>dest>>num){
            if(!list.isEdge(source, dest)){
                list.addEdge(source,dest,num);
            }
        }
        source++;
    }
    file.close();
}
