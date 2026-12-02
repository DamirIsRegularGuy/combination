#include "newtonarea.h"
#include "newton.h"
#include <QPainterPath>
#include <cmath>

NewtonArea::NewtonArea(QWidget* parent) :
    NodeArea(parent),
    drawPolynom(false),
    newtonPolNodes(),
    newtonPolCoeff()
{
}

double NewtonArea::f(double t) const {
    size_t n = newtonPolNodes.size() - 1;
    return newtonPolValue(newtonPolNodes, newtonPolCoeff, n, t);
}

void NewtonArea::computeInterpol() {
    newtonPolNodes.resize(nodes.size());
    std::vector<double> y(nodes.size());
    for (size_t i = 0; i < nodes.size(); ++i) {
        newtonPolNodes[i] = nodes[i].x;
        y[i] = nodes[i].y;
    }
    computeNewtonPol(newtonPolNodes, y, newtonPolCoeff);
}

void NewtonArea::nodesChanged() {
    if (nodes.empty()) {
        drawPolynom = false;
    } else if (drawPolynom) {
        computeInterpol();
    }
}

void NewtonArea::onDraw() {
    if (nodes.empty())
        return;
    computeInterpol();
    drawPolynom = true;
    update();
}

void NewtonArea::onClear() {
    drawPolynom = false;
    clearNodes();
}

void NewtonArea::drawFunction(QPainter* painter) {
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::blue, 2));

    QPainterPath path;
    const double dx = (xmax - xmin)/double(width() > 0 ? width() : 1);
    const double limit = 1e4*(ymax - ymin);
    bool started = false;
    for (double x = xmin; x <= xmax; x += dx) {
        double y = f(x);
        if (!std::isfinite(y) || std::fabs(y) > limit) {
            started = false;
            continue;
        }
        QPointF q = mapToPixels(R2Point(x, y));
        if (!started) {
            path.moveTo(q);
            started = true;
        } else {
            path.lineTo(q);
        }
    }
    painter->drawPath(path);
}

void NewtonArea::paintEvent(QPaintEvent* /* e */) {
    QPainter painter(this);
    drawGrid(&painter);
    if (drawPolynom && !nodes.empty())
        drawFunction(&painter);
    drawNodes(&painter);
}
