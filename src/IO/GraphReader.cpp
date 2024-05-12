#include "../../inc/IO/GraphReader.hpp"
#include <iostream>
#include <fstream>

std::vector<std::vector<bool>> GraphReader::readGraph(const std::string& filename, GraphType graphType) {
    std::vector<std::vector<bool>> graph;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return graph;
    }

    switch (graphType) {
        case GraphType::AdjacencyMatrix:
            graph = readAdjacencyMatrix(file);
            break;
        case GraphType::IncidenceMatrix:
            graph = readIncidenceMatrix(file);
            break;
        case GraphType::AdjacencyList:
            graph = readAdjacencyList(file);
            break;
    }

    file.close();
    return graph;
}

std::vector<std::vector<bool>> GraphReader::readAdjacencyMatrix(std::ifstream& file) {
    std::vector<std::vector<bool>> graph;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::vector<bool> row;
        bool num;
        while (iss >> num) {
            row.push_back(num);
        }
        graph.push_back(row);
    }
    return graph;
}

std::vector<std::vector<bool>> GraphReader::readIncidenceMatrix(std::ifstream& file) {
    std::vector<std::vector<bool>> graph;
    std::string line;
    while (std::getline(file, line)) {
        std::vector<bool> row;
        for (char c : line) {
            if (c != ' ') {
                row.push_back(c - '0');
            }
        }
        graph.push_back(row);
    }
    return graph;
}

std::vector<std::vector<bool>> GraphReader::readAdjacencyList(std::ifstream& file) {
    std::vector<std::vector<bool>> graph;
    std::string line;
    while (std::getline(file, line)) {
        std::vector<bool> row;
        for (char c : line) {
            if (c != ' ') {
                row.push_back(c - '0');
            }
        }
        graph.push_back(row);
    }
    return graph;
}
