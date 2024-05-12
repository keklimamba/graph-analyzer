#include "../inc/Graph/Graph.hpp"
#include "../inc/MainWindow/MainWindow.hpp"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  MainWindow mw;
  return app.exec();
}
