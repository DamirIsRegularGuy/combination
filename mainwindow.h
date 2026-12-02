#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class CoordWidget;
class NewtonArea;
class LevelCurveArea;
class BezierArea;
class QLineEdit;
class QLabel;
class QTabWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    QTabWidget* tabs;

    NewtonArea* newtonArea;
    LevelCurveArea* levelArea;
    BezierArea* bezierArea;

    QLineEdit* expressionEdit;
    QLabel* messageLabel;

    QWidget* makeRangeBox(CoordWidget* area);
    QWidget* makeNewtonPage();
    QWidget* makeLevelPage();
    QWidget* makeBezierPage();

private slots:
    void onParse();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif // MAINWINDOW_H
