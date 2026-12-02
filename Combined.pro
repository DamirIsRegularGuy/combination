QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11
TARGET = Combined
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    coordwidget.cpp \
    nodearea.cpp \
    newtonarea.cpp \
    bezierarea.cpp \
    levelcurvearea.cpp \
    R2Graph.cpp \
    newton.cpp \
    ExprParser/ExprParser.cpp

HEADERS += \
    mainwindow.h \
    coordwidget.h \
    nodearea.h \
    newtonarea.h \
    bezierarea.h \
    levelcurvearea.h \
    R2Graph.h \
    newton.h \
    ExprParser/ExprParser.h
