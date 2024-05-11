#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include "../inc/Graph/Graph.hpp"

int main(int argc, char *argv[]) {
  GAGraph graph;
  graph.setSize(5);
  graph.adjMatrix() = AdjacencyMatrix(5, false);
  std::cout<<graph.adjMatrix().matrix().size();
  graph.addEdge(0,1);
  graph.addEdgeProperty(0,1,"color","red");
  std::ofstream out("out.gv");
  graph.render(out);
  out.close();
  return 0;
}
