#include "mainwindow.h"
#include "newtonarea.h"
#include "levelcurvearea.h"
#include "bezierarea.h"

#include <QTabWidget>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <string>

static QWidget* makePage(QWidget* area, QWidget* panel) {
    QWidget* page = new QWidget;
    QHBoxLayout* layout = new QHBoxLayout(page);
    layout->addWidget(area, 1);
    panel->setFixedWidth(240);
    layout->addWidget(panel, 0);
    return page;
}

MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent),
    tabs(new QTabWidget),
    newtonArea(nullptr),
    levelArea(nullptr),
    bezierArea(nullptr),
    expressionEdit(nullptr),
    messageLabel(nullptr)
{
    setWindowTitle("Newton polynomial, level curve, Bezier curve");
    tabs->addTab(makeNewtonPage(), "Newton polynomial");
    tabs->addTab(makeLevelPage(), "Level curve f(x, y) = 0");
    tabs->addTab(makeBezierPage(), "Bezier curve");
    setCentralWidget(tabs);
    resize(960, 600);
    onParse();      // draw the default level curve
}

QWidget* MainWindow::makeRangeBox(CoordWidget* area) {
    QGroupBox* box = new QGroupBox("Range of x");
    QFormLayout* form = new QFormLayout(box);
    QLineEdit* xMin = new QLineEdit(QString::number(area->getXMin()));
    QLineEdit* xMax = new QLineEdit(QString::number(area->getXMax()));
    QPushButton* apply = new QPushButton("Redraw");
    form->addRow("x min:", xMin);
    form->addRow("x max:", xMax);
    form->addRow(apply);

    auto applyRange = [area, xMin, xMax]() {
        bool ok1 = false, ok2 = false;
        double a = xMin->text().toDouble(&ok1);
        double b = xMax->text().toDouble(&ok2);
        if (ok1 && ok2)
            area->setXRange(a, b);
    };
    connect(apply, &QPushButton::clicked, this, applyRange);
    connect(xMin, &QLineEdit::returnPressed, this, applyRange);
    connect(xMax, &QLineEdit::returnPressed, this, applyRange);
    return box;
}

QWidget* MainWindow::makeNewtonPage() {
    newtonArea = new NewtonArea;

    QWidget* panel = new QWidget;
    QVBoxLayout* v = new QVBoxLayout(panel);
    v->addWidget(new QLabel(
        "Left click: add node\n"
        "Drag node: move it\n"
        "Right click on node: remove"
    ));
    QPushButton* draw = new QPushButton("Draw");
    QPushButton* clear = new QPushButton("Clear");
    v->addWidget(draw);
    v->addWidget(clear);
    v->addWidget(makeRangeBox(newtonArea));
    v->addStretch(1);

    connect(draw, &QPushButton::clicked, newtonArea, &NewtonArea::onDraw);
    connect(clear, &QPushButton::clicked, newtonArea, &NewtonArea::onClear);
    return makePage(newtonArea, panel);
}

QWidget* MainWindow::makeLevelPage() {
    levelArea = new LevelCurveArea;

    QWidget* panel = new QWidget;
    QVBoxLayout* v = new QVBoxLayout(panel);
    v->addWidget(new QLabel("f(x, y) ="));
    expressionEdit = new QLineEdit("x*x + y*y - 9");
    v->addWidget(expressionEdit);
    QPushButton* parse = new QPushButton("Draw f(x, y) = 0");
    v->addWidget(parse);
    messageLabel = new QLabel;
    messageLabel->setWordWrap(true);
    messageLabel->setFrameShape(QFrame::Panel);
    v->addWidget(messageLabel);
    v->addWidget(new QLabel(
        "Examples:\n"
        "y - sin(x)\n"
        "x^2 - y^2 - 1\n"
        "sin(x)*cos(y) - 0.3\n"
        "(x^2 + y^2)^2 - 18*(x^2 - y^2)"
    ));
    v->addWidget(makeRangeBox(levelArea));
    v->addStretch(1);

    connect(parse, &QPushButton::clicked, this, &MainWindow::onParse);
    connect(expressionEdit, &QLineEdit::returnPressed,
            this, &MainWindow::onParse);
    return makePage(levelArea, panel);
}

QWidget* MainWindow::makeBezierPage() {
    bezierArea = new BezierArea;

    QWidget* panel = new QWidget;
    QVBoxLayout* v = new QVBoxLayout(panel);
    v->addWidget(new QLabel(
        "Left click: add node\n"
        "Drag node: the curve changes\n"
        "Right click on node: remove"
    ));
    QCheckBox* polygon = new QCheckBox("Show control polygon");
    polygon->setChecked(true);
    QPushButton* ex3 = new QPushButton("Example: 3 nodes");
    QPushButton* ex4 = new QPushButton("Example: 4 nodes");
    QPushButton* clear = new QPushButton("Clear");
    v->addWidget(polygon);
    v->addWidget(ex3);
    v->addWidget(ex4);
    v->addWidget(clear);
    v->addWidget(makeRangeBox(bezierArea));
    v->addStretch(1);

    connect(polygon, &QCheckBox::toggled,
            bezierArea, &BezierArea::setShowPolygon);
    connect(ex3, &QPushButton::clicked, bezierArea, &BezierArea::onExample3);
    connect(ex4, &QPushButton::clicked, bezierArea, &BezierArea::onExample4);
    connect(clear, &QPushButton::clicked, bezierArea, &BezierArea::onClear);
    return makePage(bezierArea, panel);
}

void MainWindow::onParse() {
    std::string expr = expressionEdit->text().toUtf8().constData();
    std::string message;
    levelArea->setExpression(expr, message);
    messageLabel->setText(QString::fromUtf8(message.c_str()));
}
