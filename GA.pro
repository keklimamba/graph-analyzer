QT       += core gui

TARGET = GA

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets svg

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/main.cpp \
    src/DataStructures/AdjacencyList.cpp \
    src/DataStructures/AdjacencyMatrix.cpp \
    src/DataStructures/IncidenceMatrix.cpp \
    src/Graph/Graph.cpp \
    src/IO/GraphReader.cpp\
    src/IO/GraphWriter.cpp\
    src/MainWindow/MainWindow.cpp\


HEADERS += \
    inc/Graph/Graph.hpp \
    inc/IO/GraphReader.hpp\
    inc/IO/GraphWriter.hpp\
    inc/DataStructures/AdjacencyList.hpp \
    inc/DataStructures/AdjacencyMatrix.hpp \
    inc/DataStructures/IncidenceMatrix.hpp\
    inc/MainWindow/MainWindow.hpp\

RESOURCES += res.qrc\


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
