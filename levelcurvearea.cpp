#include "levelcurvearea.h"
#include <cmath>
#include <limits>

LevelCurveArea::LevelCurveArea(QWidget* parent) :
    CoordWidget(parent),
    parser(),
    parseSuccess(false)
{
}

bool LevelCurveArea::setExpression(
    const std::string& expr, std::string& message
) {
    parser.init(expr.c_str());
    message.clear();
    parseSuccess = parser.parse(message);
    if (parseSuccess)
        message = "Parsing: Success";
    update();
    return parseSuccess;
}

double LevelCurveArea::value(double x, double y) const {
    try {
        double v = parser.evaluate(x, y);
        if (!std::isfinite(v))
            return std::numeric_limits<double>::quiet_NaN();
        return v;
    } catch (const ParserException& /* e */) {
        return std::numeric_limits<double>::quiet_NaN();
    }
}

void LevelCurveArea::drawCurve(QPainter* painter) {
    const double CELL = 4.;     // cell size in pixels
    int nx = int(std::ceil(width()/CELL));
    int ny = int(std::ceil(height()/CELL));
    if (nx < 1 || ny < 1)
        return;
    double hx = (xmax - xmin)/nx;
    double hy = (ymax - ymin)/ny;

    // Values of the function in the vertices of the grid
    std::vector<double> v(size_t(nx + 1)*size_t(ny + 1));
    for (int j = 0; j <= ny; ++j) {
        for (int i = 0; i <= nx; ++i) {
            v[size_t(j)*(nx + 1) + i] = value(xmin + i*hx, ymin + j*hy);
        }
    }

    QVector<QLineF> segments;
    for (int j = 0; j < ny; ++j) {
        for (int i = 0; i < nx; ++i) {
            // Cell corners: a(i,j) b(i+1,j) c(i+1,j+1) d(i,j+1)
            R2Point P[4] = {
                R2Point(xmin + i*hx,       ymin + j*hy),
                R2Point(xmin + (i + 1)*hx, ymin + j*hy),
                R2Point(xmin + (i + 1)*hx, ymin + (j + 1)*hy),
                R2Point(xmin + i*hx,       ymin + (j + 1)*hy)
            };
            double F[4] = {
                v[size_t(j)*(nx + 1) + i],
                v[size_t(j)*(nx + 1) + i + 1],
                v[size_t(j + 1)*(nx + 1) + i + 1],
                v[size_t(j + 1)*(nx + 1) + i]
            };
            // Two triangles: (a, b, c) and (a, c, d)
            static const int T[2][3] = { {0, 1, 2}, {0, 2, 3} };
            for (int t = 0; t < 2; ++t) {
                const int* id = T[t];
                double f0 = F[id[0]], f1 = F[id[1]], f2 = F[id[2]];
                if (std::isnan(f0) || std::isnan(f1) || std::isnan(f2))
                    continue;
                bool s0 = f0 > 0., s1 = f1 > 0., s2 = f2 > 0.;
                if (s0 == s1 && s1 == s2)
                    continue;       // no intersection
                // Find the vertex with the sign different from the others
                int k, m, n;
                if (s1 == s2)      { k = 0; m = 1; n = 2; }
                else if (s0 == s2) { k = 1; m = 0; n = 2; }
                else               { k = 2; m = 0; n = 1; }
                int ik = id[k], im = id[m], in = id[n];
                // Linear interpolation on the edges (k, m) and (k, n)
                double tm = F[ik]/(F[ik] - F[im]);
                double tn = F[ik]/(F[ik] - F[in]);
                R2Point a(
                    P[ik].x + (P[im].x - P[ik].x)*tm,
                    P[ik].y + (P[im].y - P[ik].y)*tm
                );
                R2Point b(
                    P[ik].x + (P[in].x - P[ik].x)*tn,
                    P[ik].y + (P[in].y - P[ik].y)*tn
                );
                segments.push_back(QLineF(mapToPixels(a), mapToPixels(b)));
            }
        }
    }
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::blue, 2));
    painter->drawLines(segments);
}

void LevelCurveArea::paintEvent(QPaintEvent* /* event */) {
    QPainter painter(this);
    drawGrid(&painter);
    if (parseSuccess)
        drawCurve(&painter);
}
