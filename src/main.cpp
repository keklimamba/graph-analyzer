#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include "../inc/Graph/Graph.hpp"

int main(int argc, char *argv[]) {
  GAGraph graph;
  graph.setSize(10);
  graph.adjMatrix() = AdjacencyMatrix(10, true);
  srand(time(0));
  const int V = 10;
  const int numEdges = 20;
  for (int i = 0; i < numEdges; ++i) {
        int u = rand() % V;
        int v = rand() % V;
        graph.addEdge(u, v);
    }
  graph.getBfsTree();  
  return 0;
}
