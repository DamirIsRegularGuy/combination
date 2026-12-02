#ifndef BEZIERAREA_H
#define BEZIERAREA_H

#include "nodearea.h"

// Bezier curve built on the nodes marked by mouse clicks.
// The curve is recomputed in real time when a node is dragged.
class BezierArea : public NodeArea
{
    Q_OBJECT
    bool showPolygon;

    // Pascal triangle: row n contains C(n,0), ..., C(n,n)
    static std::vector<double> binomialRow(size_t n);

public:
    explicit BezierArea(QWidget* parent = nullptr);

    // B(t) = sum_k C(n,k) (1-t)^(n-k) t^k p_k
    static R2Point bezierPoint(
        const std::vector<R2Point>& p,
        const std::vector<double>& binom,
        double t
    );

    // Recursive definition: B(t) = B0(t)*(1-t) + B1(t)*t  (de Casteljau)
    static R2Point bezierPointRecursive(
        const std::vector<R2Point>& p, size_t first, size_t last, double t
    );

protected:
    void paintEvent(QPaintEvent* event) override;

public slots:
    void setShowPolygon(bool on);
    void onClear();
    void onExample3();
    void onExample4();
};

#endif // BEZIERAREA_H
