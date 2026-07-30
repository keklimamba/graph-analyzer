#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QHBoxLayout>
#include <QPalette>
#include <QtWidgets>
#include <QPushButton>
#include <QStackedWidget>
#include <iostream>
#include <QScrollArea>
#include <QTableWidget>
#include "../Graph/Graph.hpp"
#include "../IO/GraphReader.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    GAGraph* _graph;
    GraphReader* _reader;
    QHBoxLayout* _mainWindowLayout;
    QVBoxLayout* _navigationLayout;
    QWidget* _navigation;
    QStackedWidget* _action;
    QWidget* _main;
    QWidget* _welcome;
    QWidget* _load;
    QWidget* _metrics;
    QWidget* _algo;
    QString _fileName;

    void _initNavigationButtons();
    void _initNavigation();
    void _initAction();
    void _initWelcome();
    void _initLoad();
    void _initMetrics();
    void _initAlgo();
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif