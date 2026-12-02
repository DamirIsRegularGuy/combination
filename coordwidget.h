#ifndef COORDWIDGET_H
#define COORDWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QResizeEvent>
#include "R2Graph.h"

// Base class for all drawing areas: mathematical coordinate system,
// mapping math <-> pixels, grid and axes.
class CoordWidget : public QWidget
{
    Q_OBJECT
protected:
    double xmin;
    double xmax;
    double ymin;
    double ymax;

    void updateYRange();               // keep square pixels
    void drawGrid(QPainter* painter);

public:
    explicit CoordWidget(QWidget* parent = nullptr);

    QPointF mapToPixels(const R2Point& p) const {
        double x = width()*(p.x - xmin)/(xmax - xmin);
        double y = height()*(ymax - p.y)/(ymax - ymin);
        return QPointF(x, y);
    }

    R2Point mapFromPixels(const QPointF& q) const {
        double x = 0.;
        if (width() > 0)
            x = xmin + (xmax - xmin)*q.x()/double(width());
        double y = 0.;
        if (height() > 0)
            y = ymax - (ymax - ymin)*q.y()/double(height());
        return R2Point(x, y);
    }

    double getXMin() const { return xmin; }
    double getXMax() const { return xmax; }

    // Returns false if the range is not valid
    bool setXRange(double xMin, double xMax);

protected:
    void resizeEvent(QResizeEvent* event) override;
};

#endif // COORDWIDGET_H
