#ifndef GRAPHREADER_H
#define GRAPHREADER_H

#include <vector>
#include <string>
#include <sstream>
#include <exception>
#include <iostream>
#include <fstream>
#include "../DataStructures/AdjacencyList.hpp"
#include "../DataStructures/IncidenceMatrix.hpp"
#include "../DataStructures/AdjacencyMatrix.hpp"

class GraphReader {
public:
    static void readAdjacencyMatrix(const std::string& filename, AdjacencyMatrix& matrix);
    static void readIncidenceMatrix(const std::string& filename,IncidenceMatrix& matrix);
    static void readAdjacencyList(const std::string& filename, AdjacencyList& list);
};

#endif // GRAPHREADER_H
