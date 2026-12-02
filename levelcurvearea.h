#ifndef LEVELCURVEAREA_H
#define LEVELCURVEAREA_H

#include <string>
#include <QVector>
#include <QLineF>
#include "coordwidget.h"
#include "ExprParser/ExprParser.h"

// Level curve f(x, y) = 0. The plane is split into small triangles;
// in every triangle where f changes sign a segment is computed
// by linear interpolation along the edges.
class LevelCurveArea : public CoordWidget
{
    Q_OBJECT
    Parser parser;
    bool parseSuccess;

    double value(double x, double y) const;     // NaN if undefined
    void drawCurve(QPainter* painter);

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    explicit LevelCurveArea(QWidget* parent = nullptr);

    // Parse the expression. Returns true on success,
    // otherwise message contains the error description.
    bool setExpression(const std::string& expr, std::string& message);
};

#endif // LEVELCURVEAREA_H
