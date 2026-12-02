#include "coordwidget.h"
#include <cmath>

CoordWidget::CoordWidget(QWidget* parent) :
    QWidget(parent),
    xmin(-8.),
    xmax(8.),
    ymin(-6.),
    ymax(6.)
{
    setMinimumSize(200, 200);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void CoordWidget::updateYRange() {
    if (width() <= 0 || height() <= 0)
        return;
    double dy = (xmax - xmin)*double(height())/double(width());
    ymin = -dy/2.;
    ymax = dy/2.;
}

bool CoordWidget::setXRange(double xMin, double xMax) {
    if (!(xMax > xMin))
        return false;
    xmin = xMin;
    xmax = xMax;
    updateYRange();
    update();
    return true;
}

void CoordWidget::resizeEvent(QResizeEvent* /* event */) {
    updateYRange();
}

void CoordWidget::drawGrid(QPainter* painter) {
    painter->fillRect(rect(), QBrush(Qt::lightGray));

    QPen grayPen(Qt::gray, 1);
    QPen blackPen(Qt::black, 2);

    // Grid step: one unit, but not too dense
    double step = 1.;
    while ((xmax - xmin)/step > 60.)
        step *= 10.;

    painter->setPen(grayPen);
    for (double x = std::ceil(xmin/step)*step; x <= xmax; x += step) {
        painter->drawLine(
            mapToPixels(R2Point(x, ymin)),
            mapToPixels(R2Point(x, ymax))
        );
    }
    for (double y = std::ceil(ymin/step)*step; y <= ymax; y += step) {
        painter->drawLine(
            mapToPixels(R2Point(xmin, y)),
            mapToPixels(R2Point(xmax, y))
        );
    }

    painter->setPen(blackPen);
    painter->drawLine(
        mapToPixels(R2Point(xmin, 0.)),
        mapToPixels(R2Point(xmax, 0.))
    );
    painter->drawLine(
        mapToPixels(R2Point(0., ymin)),
        mapToPixels(R2Point(0., ymax))
    );
}
