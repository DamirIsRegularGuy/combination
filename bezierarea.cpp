#include "bezierarea.h"
#include <QPainterPath>

BezierArea::BezierArea(QWidget* parent) :
    NodeArea(parent),
    showPolygon(true)
{
}

std::vector<double> BezierArea::binomialRow(size_t n) {
    // Pascal triangle: C(n+1,k) = C(n,k) + C(n,k-1)
    std::vector<double> row(1, 1.);
    for (size_t m = 0; m < n; ++m) {
        std::vector<double> next(row.size() + 1, 1.);
        for (size_t k = 1; k < row.size(); ++k)
            next[k] = row[k] + row[k - 1];
        row = next;
    }
    return row;
}

R2Point BezierArea::bezierPoint(
    const std::vector<R2Point>& p,
    const std::vector<double>& binom,
    double t
) {
    size_t n = p.size() - 1;
    double x = 0., y = 0.;
    // Powers of t and (1-t)
    std::vector<double> tp(n + 1, 1.), sp(n + 1, 1.);
    for (size_t i = 1; i <= n; ++i) {
        tp[i] = tp[i - 1]*t;
        sp[i] = sp[i - 1]*(1. - t);
    }
    for (size_t k = 0; k <= n; ++k) {
        double c = binom[k]*sp[n - k]*tp[k];
        x += c*p[k].x;
        y += c*p[k].y;
    }
    return R2Point(x, y);
}

R2Point BezierArea::bezierPointRecursive(
    const std::vector<R2Point>& p, size_t first, size_t last, double t
) {
    if (first == last)
        return p[first];
    R2Point b0 = bezierPointRecursive(p, first, last - 1, t);
    R2Point b1 = bezierPointRecursive(p, first + 1, last, t);
    return R2Point(
        b0.x*(1. - t) + b1.x*t,
        b0.y*(1. - t) + b1.y*t
    );
}

void BezierArea::paintEvent(QPaintEvent* /* event */) {
    QPainter painter(this);
    drawGrid(&painter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Control polygon
    if (showPolygon && nodes.size() >= 2) {
        painter.setPen(QPen(Qt::darkGray, 1, Qt::DashLine));
        for (size_t i = 0; i + 1 < nodes.size(); ++i)
            painter.drawLine(mapToPixels(nodes[i]), mapToPixels(nodes[i + 1]));
    }

    // Bezier curve
    if (nodes.size() >= 2) {
        std::vector<double> binom = binomialRow(nodes.size() - 1);
        const int STEPS = 300;
        QPainterPath path;
        path.moveTo(mapToPixels(nodes[0]));
        for (int i = 1; i <= STEPS; ++i) {
            double t = double(i)/double(STEPS);
            path.lineTo(mapToPixels(bezierPoint(nodes, binom, t)));
        }
        painter.setPen(QPen(Qt::blue, 3));
        painter.drawPath(path);
    }

    drawNodes(&painter);
}

void BezierArea::setShowPolygon(bool on) {
    showPolygon = on;
    update();
}

void BezierArea::onClear() {
    clearNodes();
}

void BezierArea::onExample3() {
    std::vector<R2Point> p;
    p.push_back(R2Point(-5., -3.));
    p.push_back(R2Point(0., 5.));
    p.push_back(R2Point(5., -3.));
    setNodes(p);
}

void BezierArea::onExample4() {
    std::vector<R2Point> p;
    p.push_back(R2Point(-6., -3.));
    p.push_back(R2Point(-3., 5.));
    p.push_back(R2Point(3., -5.));
    p.push_back(R2Point(6., 3.));
    setNodes(p);
}
