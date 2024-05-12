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
    auto welcomeLayout = new QVBoxLayout;
    _welcome ->setLayout(welcomeLayout);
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
                (adjMatrixButton->isChecked()) || incMatrixButton->isChecked() || adjListButton->isChecked()){
                _fileName = QFileDialog::getOpenFileName(nullptr, "Выберите текстовый файл", QDir::homePath(), "Текстовые файлы (*.txt)");
                fileChooseLabel->setText("Choosed graph file: "+_fileName);
            }
        });

    connect(readFromFileButton, 
    &QPushButton::clicked, 
    [this, adjMatrixButton, adjListButton, incMatrixButton, radioDirButton, radioUndirButton, inputField](){
            if( _fileName.size()){
                _graph->setDirection(radioDirButton->isChecked());
                if(adjMatrixButton->isChecked()){
                    _graph->setSize(inputField->text().toInt());
                    _graph->adjMatrix().matrix() = _reader->readGraph(_fileName.toStdString(), GraphReader::GraphType::AdjacencyMatrix);
                    _graph->getDfsTree();
                } else {

                }
            }
        });


}

void MainWindow::_initMetrics(){
    
}

void MainWindow::_initAlgo(){
    
}

void MainWindow::_initAction(){
    _action = new QStackedWidget(_main);
    _welcome = new QWidget(_action); 
    _load = new QWidget(_action);
    _metrics = new QWidget(_action);
    _algo = new QWidget(_action);

    _mainWindowLayout->addWidget(_action, 4, Qt::AlignTop);

    _action->addWidget(_welcome); 
    _action->addWidget(_load); 
    _action->addWidget(_metrics);
    _action->addWidget(_algo);
    _action->setCurrentIndex(0);

    _initWelcome();
    _initLoad();
};

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    _reader = new GraphReader;
    _graph = new GAGraph;

    this->setWindowTitle("Graph Algorithms");
    _main = new QWidget(this);
    _mainWindowLayout = new QHBoxLayout;
    _main->setLayout(_mainWindowLayout);
    resize(QSize(1200,1000));
    _initNavigation();
    _initAction();
    QPalette mainWindowPalette = this->palette();
    mainWindowPalette.setColor(QPalette::Background, Qt::cyan);
    this->setPalette(mainWindowPalette);
    this->setCentralWidget(_main);
    showMaximized();
    this->show();
}

MainWindow::~MainWindow() {
    delete _graph;
    delete _reader;
}