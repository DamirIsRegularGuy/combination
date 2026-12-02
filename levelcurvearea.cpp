#include "levelcurvearea.h"
#include <cmath>
#include <functional>
#include <limits>
#include <vector>

// ---------------------------------------------------------------------------
// Settings (change and rebuild)
// ---------------------------------------------------------------------------
// Fine grid: used for the smooth blue curve (pixels per cell)
static const double CELL_CURVE = 3.;
// Coarse grid: used only to show triangles and points (pixels per cell)
static const double CELL_DEMO = 40.;
// Draw triangles (black) crossed by the curve on the coarse grid
static const bool SHOW_TRIANGLES = true;
// Draw the points (red) on the sides of those triangles
static const bool SHOW_POINTS = true;
// true  - move each red point exactly onto the true curve (bisection),
//         so the points lie on the smooth line
// false - pure linear interpolation (points are only approximately on it)
static const bool REFINE_POINTS = true;
// ---------------------------------------------------------------------------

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

namespace {
// One piece of the level curve found inside one triangle
struct Seg {
    double ax, ay, bx, by;      // segment ends (linear interpolation)
    double tx[3], ty[3];        // triangle vertices
    double kx, ky;              // the "lonely" vertex
    double mx, my;              // second vertex of edge (k, m)
    double px, py;              // second vertex of edge (k, n)
    bool kPositive;             // sign of f at the lonely vertex
};
}

void LevelCurveArea::drawCurve(QPainter* painter) {
    // Runs the triangle algorithm on a grid with the given cell size
    auto march = [this](double cell, std::vector<Seg>& out) {
        int nx = int(std::ceil(width()/cell));
        int ny = int(std::ceil(height()/cell));
        if (nx < 1 || ny < 1)
            return;
        double hx = (xmax - xmin)/nx;
        double hy = (ymax - ymin)/ny;

        // Values of the function in the vertices of the grid
        std::vector<double> v(size_t(nx + 1)*size_t(ny + 1));
        for (int j = 0; j <= ny; ++j)
            for (int i = 0; i <= nx; ++i)
                v[size_t(j)*(nx + 1) + i] = value(xmin + i*hx, ymin + j*hy);

        for (int j = 0; j < ny; ++j) {
            for (int i = 0; i < nx; ++i) {
                // Cell corners: a(i,j) b(i+1,j) c(i+1,j+1) d(i,j+1)
                double X[4] = {
                    xmin + i*hx, xmin + (i + 1)*hx,
                    xmin + (i + 1)*hx, xmin + i*hx
                };
                double Y[4] = {
                    ymin + j*hy, ymin + j*hy,
                    ymin + (j + 1)*hy, ymin + (j + 1)*hy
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
                        continue;   // no intersection
                    // Find the vertex with the sign different from the others
                    int k, m, n;
                    if (s1 == s2)      { k = 0; m = 1; n = 2; }
                    else if (s0 == s2) { k = 1; m = 0; n = 2; }
                    else               { k = 2; m = 0; n = 1; }
                    int ik = id[k], im = id[m], in = id[n];
                    // Linear interpolation on the edges (k, m) and (k, n)
                    double tm = F[ik]/(F[ik] - F[im]);
                    double tn = F[ik]/(F[ik] - F[in]);

                    Seg s;
                    s.ax = X[ik] + (X[im] - X[ik])*tm;
                    s.ay = Y[ik] + (Y[im] - Y[ik])*tm;
                    s.bx = X[ik] + (X[in] - X[ik])*tn;
                    s.by = Y[ik] + (Y[in] - Y[ik])*tn;
                    for (int q = 0; q < 3; ++q) {
                        s.tx[q] = X[id[q]];
                        s.ty[q] = Y[id[q]];
                    }
                    s.kx = X[ik]; s.ky = Y[ik];
                    s.mx = X[im]; s.my = Y[im];
                    s.px = X[in]; s.py = Y[in];
                    s.kPositive = F[ik] > 0.;
                    out.push_back(s);
                }
            }
        }
    };

    // Finds the zero of f on the segment from (x0,y0) to (x1,y1) by bisection.
    // The sign of f at (x0,y0) is given by positive0.
    auto refine = [this](double x0, double y0, double x1, double y1,
                         bool positive0, double& rx, double& ry) {
        double lo = 0., hi = 1.;
        for (int it = 0; it < 40; ++it) {
            double mid = 0.5*(lo + hi);
            double f = value(x0 + (x1 - x0)*mid, y0 + (y1 - y0)*mid);
            if (std::isnan(f))
                break;
            if ((f > 0.) == positive0)
                lo = mid;
            else
                hi = mid;
        }
        double tt = 0.5*(lo + hi);
        rx = x0 + (x1 - x0)*tt;
        ry = y0 + (y1 - y0)*tt;
    };

    painter->setRenderHint(QPainter::Antialiasing);

    // 1) Coarse triangles (black)
    std::vector<Seg> coarse;
    if (SHOW_TRIANGLES || SHOW_POINTS)
        march(CELL_DEMO, coarse);

    if (SHOW_TRIANGLES) {
        QVector<QLineF> edges;
        for (const Seg& s : coarse) {
            QPointF q0 = mapToPixels(R2Point(s.tx[0], s.ty[0]));
            QPointF q1 = mapToPixels(R2Point(s.tx[1], s.ty[1]));
            QPointF q2 = mapToPixels(R2Point(s.tx[2], s.ty[2]));
            edges.push_back(QLineF(q0, q1));
            edges.push_back(QLineF(q1, q2));
            edges.push_back(QLineF(q2, q0));
        }
        painter->setPen(QPen(Qt::black, 1));
        painter->drawLines(edges);
    }

    // 2) Smooth curve (blue) from the fine grid
    std::vector<Seg> fine;
    march(CELL_CURVE, fine);
    QVector<QLineF> lines;
    lines.reserve(int(fine.size()));
    for (const Seg& s : fine) {
        lines.push_back(QLineF(
            mapToPixels(R2Point(s.ax, s.ay)),
            mapToPixels(R2Point(s.bx, s.by))
        ));
    }
    painter->setPen(QPen(Qt::blue, 2));
    painter->drawLines(lines);

    // 3) Points on the triangle sides (red)
    if (SHOW_POINTS) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(Qt::red);
        for (const Seg& s : coarse) {
            double ax = s.ax, ay = s.ay, bx = s.bx, by = s.by;
            if (REFINE_POINTS) {
                refine(s.kx, s.ky, s.mx, s.my, s.kPositive, ax, ay);
                refine(s.kx, s.ky, s.px, s.py, s.kPositive, bx, by);
            }
            painter->drawEllipse(mapToPixels(R2Point(ax, ay)), 4., 4.);
            painter->drawEllipse(mapToPixels(R2Point(bx, by)), 4., 4.);
        }
        painter->setBrush(Qt::NoBrush);
    }
}

void LevelCurveArea::paintEvent(QPaintEvent* /* event */) {
    QPainter painter(this);
    drawGrid(&painter);
    if (parseSuccess)
        drawCurve(&painter);
}
