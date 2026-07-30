#include "../../inc/MainWindow/MainWindow.hpp"

void MainWindow::_initNavigationButtons(){
    auto homeButton = new QPushButton(_navigation);
    homeButton->setText("Home");
    QPixmap homeIcon(":/img/home.svg");
    homeButton->setIcon(homeIcon);
    homeButton->setIconSize(QSize(20,20));
    _navigationLayout->addWidget(homeButton,0 , Qt::AlignTop);
    homeButton->setStyleSheet("QPushButton {"
                      "background-color: none;" // Удаляем фон кнопки
                      "border: none;"           // Удаляем обводку кнопки
                      "text-align: left;"      // Выравниваем содержимое по правому краю
                      "}");

    auto loadButton = new QPushButton(_navigation);
    loadButton->setText("Load");
    QPixmap loadIcon(":/img/load.svg");
    loadButton->setIcon(loadIcon);
    loadButton->setIconSize(QSize(20,20));
    _navigationLayout->addWidget(loadButton,0, Qt::AlignTop);
    loadButton->setStyleSheet("QPushButton {"
                      "background-color: none;" // Удаляем фон кнопки
                      "border: none;"           // Удаляем обводку кнопки
                      "text-align: left;"      // Выравниваем содержимое по правому краю
                      "}");

    auto metricsButton = new QPushButton(_navigation);
    metricsButton->setText("Metrics");
    QPixmap metricsIcon(":/img/metrics.svg");
    metricsButton->setIcon(metricsIcon);
    metricsButton->setIconSize(QSize(20,20));
    _navigationLayout->addWidget(metricsButton,0, Qt::AlignTop);
    metricsButton->setStyleSheet("QPushButton {"
                      "background-color: none;" // Удаляем фон кнопки
                      "border: none;"           // Удаляем обводку кнопки
                      "text-align: left;"      // Выравниваем содержимое по правому краю
                      "}");

    auto algoButton = new QPushButton(_navigation);
    algoButton->setText("Algorithms");
    QPixmap algoIcon(":/img/algo.svg");
    algoButton->setIcon(algoIcon);
    algoButton->setIconSize(QSize(20,20));
    _navigationLayout->addWidget(algoButton,0, Qt::AlignTop);
    algoButton->setStyleSheet("QPushButton {"
                      "background-color: none;" // Удаляем фон кнопки
                      "border: none;"           // Удаляем обводку кнопки
                      "text-align: left;"      // Выравниваем содержимое по правому краю
                      "}");

    QObject::connect(homeButton, &QPushButton::clicked, [this]() {_action->setCurrentIndex(0); });
    QObject::connect(loadButton, &QPushButton::clicked, [this]() {_action->setCurrentIndex(1); });
    QObject::connect(metricsButton, &QPushButton::clicked, [this]() {_action->setCurrentIndex(2); });
    QObject::connect(algoButton, &QPushButton::clicked, [this]() {_action->setCurrentIndex(3);});
}

void MainWindow::_initNavigation(){
    _navigation = new QWidget(_main);
    _navigationLayout = new QVBoxLayout;
    _navigation->setLayout(_navigationLayout);
    _mainWindowLayout->addWidget(_navigation, 1, Qt::AlignTop);
    _navigationLayout->setSpacing(5);
    _initNavigationButtons();

};

void MainWindow::_initWelcome(){
    _welcome->resize(QSize(960,1000));
    auto welcomeLayout = new QVBoxLayout;
    _welcome ->setLayout(welcomeLayout);
    welcomeLayout->setAlignment(Qt::AlignTop);
    _action->widget(0)->setMaximumHeight(this->height());
    auto welcomeLabel = new QLabel;
    welcomeLabel->setText(R"(
        <html>
        <body>
        <h1>Homepage</h1>
        </body>
        </html>)");
    welcomeLayout->addWidget(welcomeLabel);
    QLabel *welcomeText = new QLabel;
    QString htmlText = R"(
        <html>
        <body>
        <h1>Welcome to Graph Algorithms Application!</h1>
        <p>Dear user,</p>
        <p>Welcome to Graph Algorithms, your go-to tool for calculating various graph metrics, analyzing graph data, and visualizing algorithms. We're excited to have you join us on this journey of exploration and discovery in the world of graphs.</p>
        <h2>What Can You Expect?</h2>
        <ul>
        <li><b>Graph Analysis Made Easy:</b> With Graph Algorithms, you can effortlessly calculate a wide range of graph metrics, from centrality measures to connectivity analysis, empowering you to gain deeper insights into the structure and properties of your graphs.</li>
        <li><b>Data Import:</b> Easily load graph data from text files, allowing you to work with your own datasets and analyze real-world network data.</li>
        <li><b>Algorithm Execution and Visualization:</b> Run and visualize algorithms directly within the application, seeing firsthand how they interact with your graph data. Whether it's traversing graphs, finding shortest paths, or clustering nodes, our built-in algorithms provide powerful tools for graph exploration.</li>
        <li><b>Intuitive Interface:</b> Our intuitive and user-friendly interface ensures that navigating through the application and accessing its powerful features is a seamless experience.</li>
        </ul>
        <h2>Getting Started</h2>
        <p>To begin exploring your graphs and analyzing their properties, simply load your graph data from a text file using the "Load" option. From there, you can select the desired metric or algorithm to apply to your graph and visualize the results in real-time.</p>
        <h2>Have Questions or Feedback?</h2>
        <p>If you have any questions, feedback, or need assistance, our dedicated support team is here to help. Feel free to reach out to us at keklimamba8@gmail.com.</p>
        <p>Thank you for choosing Graph Algorithms. We're excited to embark on this graph analysis journey with you!</p>
        <p>Best regards, <br> The Graph Algorithms Team</p>
        </body>
        </html>)"; 
    welcomeText->setText(htmlText);
    welcomeText->setWordWrap(true);
    welcomeLayout->addWidget(welcomeText);
}

void MainWindow::_initLoad(){
    auto loadLayout = new QVBoxLayout;
    loadLayout->setAlignment(Qt::AlignTop);
    _load ->setLayout(loadLayout);
    _action->widget(1)->setMaximumHeight(this->height());
    auto loadLabel = new QLabel;
    loadLabel->setText(R"(
        <html>
        <body>
        <h1>Load graph from file</h1>
        </body>
        </html>)");
    loadLayout->addWidget(loadLabel);
    QLabel *orientationLabel = new QLabel("Choose graph orientation: ");
    loadLayout->addWidget(orientationLabel);
    QRadioButton *radioDirButton = new QRadioButton("Directed graph");
    loadLayout->addWidget(radioDirButton);
    QRadioButton *radioUndirButton = new QRadioButton("Undirected graph");
    loadLayout->addWidget(radioUndirButton);
    QButtonGroup* dirButton = new QButtonGroup(_action);
    dirButton->addButton(radioDirButton);
    dirButton->addButton(radioUndirButton);

    QLabel *sizeLabel = new QLabel("Insert graph size: ");
    loadLayout->addWidget(sizeLabel);
    QLineEdit* inputField = new QLineEdit;
    inputField->setPlaceholderText("5 e.g.");
    inputField->setMaximumWidth(200);
    loadLayout->addWidget(inputField);

    QLabel *selectStructureLabel = new QLabel("Select graph structure: ");
    loadLayout->addWidget(selectStructureLabel);
    QRadioButton *adjMatrixButton = new QRadioButton("Adjacency matrix");
    loadLayout->addWidget(adjMatrixButton);
    QRadioButton *incMatrixButton = new QRadioButton("Incidence matrix");
    loadLayout->addWidget(incMatrixButton);
    QRadioButton *adjListButton = new QRadioButton("Adjacency list");
    loadLayout->addWidget(adjListButton);
    QButtonGroup* dsButton = new QButtonGroup(_action);
    dsButton->addButton(adjMatrixButton);
    dsButton->addButton(adjListButton);
    dsButton->addButton(incMatrixButton);

    QLabel *fileChooseLabel = new QLabel("Choosed graph file: none");
    QPushButton* fileChooseButton = new QPushButton("Choose file");
    QPushButton* readFromFileButton = new QPushButton("Load from file");
    readFromFileButton->setMaximumWidth(200);
    fileChooseButton->setMaximumWidth(200);
    loadLayout->addWidget(fileChooseLabel);
    loadLayout->addWidget(fileChooseButton);
    loadLayout->addWidget(readFromFileButton);
    
    
    connect(fileChooseButton, 
    &QPushButton::clicked, 
    [adjMatrixButton, adjListButton, incMatrixButton, radioDirButton, radioUndirButton, this, fileChooseLabel](){
            if( (radioDirButton->isChecked() || radioUndirButton->isChecked()) &&
                (adjMatrixButton->isChecked() || incMatrixButton->isChecked() || adjListButton->isChecked())){
                _fileName = QFileDialog::getOpenFileName(nullptr, "Выберите текстовый файл", QDir::homePath(), "Текстовые файлы (*.txt)");
                fileChooseLabel->setText("Choosed graph file: "+_fileName);
            }
        });

    connect(readFromFileButton, 
    &QPushButton::clicked, 
    [this, adjMatrixButton, adjListButton, incMatrixButton, radioDirButton, radioUndirButton, inputField](){
            if( _fileName.size()){
                _graph->setDirection(radioDirButton->isChecked());
                _graph->setSize(inputField->text().toInt());
                if(adjMatrixButton->isChecked()){
                    _reader->readAdjacencyMatrix(_fileName.toStdString(),_graph->adjMatrix());
                    _graph->buildAdjacencyListFromAdjacencyMatrix();
                } else if (adjListButton->isChecked()){
                    _reader->readAdjacencyList(_fileName.toStdString(), _graph->adjList());
                    _graph->buildAdjacencyMatrixFromAdjacencyList();
                } else {
                    _reader->readIncidenceMatrix(_fileName.toStdString(), _graph->incMatrix());
                }
            }
        });


}

void MainWindow::_initMetrics(){
    auto metricsLayout = new QVBoxLayout;
    metricsLayout->setAlignment(Qt::AlignTop);
    _metrics ->setLayout(metricsLayout);
    _action->widget(2)->setMaximumHeight(1500);
    auto metricsLabel = new QLabel;
    metricsLabel->setText(R"(
        <html>
        <body>
        <h1>Graph metrics</h1>
        </body>
        </html>)");
    metricsLayout->addWidget(metricsLabel);
    QLabel *orientationLabel = new QLabel("Graph orientation: ");
    metricsLayout->addWidget(orientationLabel);

    QLabel *sizeLabel = new QLabel("Number of vertices: ");
    metricsLayout->addWidget(sizeLabel);

    QLabel *numberOfEdgesLabel = new QLabel("Number of edges: ");
    metricsLayout->addWidget(numberOfEdgesLabel);

    QLabel *graphDensityLabel = new QLabel("Graph density: ");
    metricsLayout->addWidget(graphDensityLabel);
    /*
    QLabel *eulerLabel = new QLabel("Graph is Euleran: ");
    metricsLayout->addWidget(eulerLabel);

    QLabel *cycleLabel = new QLabel("Graph has cycles: ");
    metricsLayout->addWidget(cycleLabel);

    QLabel *connectionLabel = new QLabel("Graph is connected: ");
    metricsLayout->addWidget(connectionLabel);

    QLabel *articulationPointsLabel = new QLabel("Articulation points: ");
    metricsLayout->addWidget(articulationPointsLabel);

    QLabel *bridgesLabel = new QLabel("Bridges: ");
    metricsLayout->addWidget(bridgesLabel);
    */

    QLineEdit* shortestPathInputField = new QLineEdit;
    shortestPathInputField->setPlaceholderText("5 e.g.");
    shortestPathInputField->setMaximumWidth(200);
    metricsLayout->addWidget(shortestPathInputField);

    auto shortestPathTable = new QTableWidget;
    metricsLayout->addWidget(shortestPathTable);
    shortestPathTable->setMaximumWidth(1000);
    shortestPathTable->setMaximumHeight(150);

    auto shortestPathsTable = new QTableWidget;
    metricsLayout->addWidget(shortestPathsTable);
    shortestPathsTable->setMaximumWidth(1000);
    shortestPathsTable->setMaximumHeight(750);

    auto calcMetrics = new QPushButton("Calculate");
    calcMetrics->setMaximumWidth(200);
    metricsLayout->addWidget(calcMetrics);

    connect(calcMetrics, &QPushButton::clicked,

    [orientationLabel, 
    sizeLabel,
    numberOfEdgesLabel,
    graphDensityLabel, 
    /*
    eulerLabel,
    cycleLabel,
    connectionLabel,
    articulationPointsLabel,
    bridgesLabel,
    */
    shortestPathInputField,
    shortestPathTable,
    shortestPathsTable,
    this](){
        if(_graph->size()){
            orientationLabel->setText("Graph orientation: " + (_graph->direction() ? QString("Directed"): QString("Undirected")));
            sizeLabel->setText("Number of vertices: " + QString::number(_graph->size()));
            numberOfEdgesLabel->setText("Number of edges: " + QString::number(_graph->numberOfEdges()));
            graphDensityLabel->setText("Graph density: " + QString::number(1.0 * (2 - (int)_graph->direction()) * _graph->numberOfEdges() / (_graph->size() * (_graph->size()-1))));
            //connectionLabel->setText("Graph is connected: " + QString::number(_graph->direction()? _graph->isStronglyConnected():_graph->isConnected()));
            
            shortestPathTable->setRowCount(1);
            shortestPathTable->setColumnCount(_graph->size());
            QStringList shortestPathTableHeaders;
            for(int i = 0; i<_graph->size();i++){
                shortestPathTableHeaders.push_back(QString::number(i));
            }

            _graph->floydWarshall();

            shortestPathsTable->setRowCount(_graph->size());
            shortestPathsTable->setColumnCount(_graph->size());
            shortestPathsTable->setVerticalHeaderLabels(shortestPathTableHeaders);
            shortestPathsTable->setHorizontalHeaderLabels(shortestPathTableHeaders);
            
            for (int i = 0; i < _graph->size(); ++i) {
                for (int j = 0; j < _graph->size(); ++j) {
                    QString value = (_graph->shortestPaths()[i][j] == INF) ? "INF" : QString::number(_graph->shortestPaths()[i][j]);
                    QTableWidgetItem* item = new QTableWidgetItem(value);
                    shortestPathsTable->setItem(i, j, item);
                }
            }


            if(!shortestPathInputField->text().size()) return;
                std::vector<int> shortestPath = _graph->shortestPath(shortestPathInputField->text().toInt());
                for (int column = 0; column < _graph->size(); ++column) {
                    QTableWidgetItem *item = new QTableWidgetItem(QString::number(shortestPath[column] == INF ? -1 : shortestPath[column]));
                    shortestPathTable->setItem(0, column, item);
            }

        }
    });
}

void MainWindow::_initAlgo(){   
    
    auto algoLayout = new QVBoxLayout(_algo);
    auto treesLayout = new QHBoxLayout;
    treesLayout->setSpacing(5);
    algoLayout->setAlignment(Qt::AlignTop);

    auto algoLabel = new QLabel;
    algoLabel->setText(R"(
        <html>
        <body>
        <h1>Algorithms processing and visualisation</h1>
        </body>
        </html>)");
    algoLayout->addWidget(algoLabel);
    algoLayout->addLayout(treesLayout);
    
    auto dfsLayout = new QVBoxLayout;
    treesLayout->addLayout(dfsLayout);
    auto dfsTreeLabel = new QLabel;
    dfsTreeLabel->setText(R"(
        <html>
        <body>
        <h3>DFS Tree</h3>
        </body>
        </html>)");
    dfsLayout->addWidget(dfsTreeLabel);
    auto showDFSTreeButton = new QPushButton(_algo);
    dfsLayout->addWidget(showDFSTreeButton);
    showDFSTreeButton->setText("Calculate DFS tree");
    showDFSTreeButton->setMaximumWidth(200);
    auto svgDFSTreeWidget = new QWidget(_algo);
    dfsLayout->addWidget(svgDFSTreeWidget);
    svgDFSTreeWidget->setFixedSize(500, 500);
    QPalette dfsPalette = this->palette();
    dfsPalette.setColor(QPalette::Window, Qt::white);
    svgDFSTreeWidget->setPalette(dfsPalette);
    svgDFSTreeWidget->setAutoFillBackground(true);


    auto bfsLayout = new QVBoxLayout;
    treesLayout->addLayout(bfsLayout);
    auto bfsTreeLabel = new QLabel(_algo);
    bfsTreeLabel->setText(R"(
        <html>
        <body>
        <h3>BFS Tree</h3>
        </body>
        </html>)");
    bfsLayout->addWidget(bfsTreeLabel);
    auto showBFSTreeButton = new QPushButton(_algo);
    bfsLayout->addWidget(showBFSTreeButton);
    showBFSTreeButton->setText("Calculate BFS tree");
    showBFSTreeButton->setMaximumWidth(200);
    auto svgBFSTreeWidget = new QWidget(_algo);
    bfsLayout->addWidget(svgBFSTreeWidget);
    svgBFSTreeWidget->setFixedSize(500, 500);
    QPalette bfsPalette = this->palette();
    bfsPalette.setColor(QPalette::Window, Qt::white);
    svgBFSTreeWidget->setPalette(bfsPalette);
    svgBFSTreeWidget->setAutoFillBackground(true);

    connect(showBFSTreeButton, 
    &QPushButton::clicked, 
    [this, svgBFSTreeWidget](){
            if(_fileName.size()){
                _graph->getBfsTree();
                QPixmap bfsTreeImage("bfs.svg");
                QPalette bfsTreePalette;
                bfsTreePalette.setBrush(svgBFSTreeWidget->backgroundRole(), QBrush(bfsTreeImage.scaled(500,500,Qt::KeepAspectRatio)));
                svgBFSTreeWidget->setPalette(bfsTreePalette);
            }
        });
    
    connect(showDFSTreeButton, 
    &QPushButton::clicked, 
    [this, svgDFSTreeWidget](){
            if(_fileName.size()){
                _graph->getDfsTree();
                QPixmap dfsTreeImage("dfs.svg");
                QPalette dfsTreePalette;
                dfsTreePalette.setBrush(svgDFSTreeWidget->backgroundRole(), QBrush(dfsTreeImage.scaled(500,500,Qt::KeepAspectRatio)));
                svgDFSTreeWidget->setPalette(dfsTreePalette);
            }
        });
}

void MainWindow::_initAction(){
    _action = new QStackedWidget(_main);
    _welcome = new QWidget(_action); 
    _load = new QWidget(_action);
    _metrics = new QWidget(_action);
    _algo = new QScrollArea(_action);
    _mainWindowLayout->addWidget(_action, 4, Qt::AlignTop);
    _action->addWidget(_welcome); 
    _action->addWidget(_load); 
    _action->addWidget(_metrics);
    _action->addWidget(_algo);
    _action->setCurrentIndex(0);

    _initWelcome();
    _initMetrics();
    _initLoad();
    _initAlgo();
};

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    _reader = new GraphReader;
    _graph = new GAGraph;

    this->setWindowTitle("Graph Algorithms");
    _main = new QWidget(this);
    _mainWindowLayout = new QHBoxLayout;
    _main->setLayout(_mainWindowLayout);
    _initNavigation();
    _initAction();
    QPalette mainWindowPalette = this->palette();
    mainWindowPalette.setColor(QPalette::Window, Qt::cyan);
    this->setPalette(mainWindowPalette);
    this->setCentralWidget(_main);
    this->showMaximized();
    this->show();
}

MainWindow::~MainWindow() {
    delete _graph;
    delete _reader;
}