#include "nodearea.h"
#include <cmath>

static QPointF eventPos(const QMouseEvent* e) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return e->position();
#else
    return QPointF(e->pos());
#endif
}

NodeArea::NodeArea(QWidget* parent) :
    CoordWidget(parent),
    nodes(),
    dragNode(-1)
{
    setMouseTracking(true);
}

int NodeArea::searchNode(const QPointF& pixel) const {
    int best = -1;
    double bestDist = HIT_RADIUS;
    for (size_t i = 0; i < nodes.size(); ++i) {
        QPointF q = mapToPixels(nodes[i]);
        double d = std::hypot(q.x() - pixel.x(), q.y() - pixel.y());
        if (d <= bestDist) {
            bestDist = d;
            best = int(i);
        }
    }
    return best;
}

void NodeArea::drawNodes(QPainter* painter) {
    painter->setRenderHint(QPainter::Antialiasing);
    for (size_t i = 0; i < nodes.size(); ++i) {
        QPointF q = mapToPixels(nodes[i]);
        painter->setPen(QPen(Qt::red, 2));
        painter->setBrush(int(i) == dragNode ? QBrush(Qt::yellow)
                                             : QBrush(Qt::white));
        painter->drawEllipse(q, 5., 5.);
        painter->setPen(Qt::black);
        painter->drawText(q + QPointF(8., -8.), QString::number(i));
    }
    painter->setBrush(Qt::NoBrush);
}

void NodeArea::mousePressEvent(QMouseEvent* event) {
    QPointF p = eventPos(event);
    int idx = searchNode(p);
    if (event->button() == Qt::LeftButton) {
        if (idx >= 0) {
            dragNode = idx;
            setCursor(Qt::ClosedHandCursor);
        } else {
            nodes.push_back(mapFromPixels(p));
            nodesChanged();
            update();
        }
    } else if (event->button() == Qt::RightButton && idx >= 0) {
        nodes.erase(nodes.begin() + idx);
        dragNode = -1;
        nodesChanged();
        update();
    }
}

void NodeArea::mouseReleaseEvent(QMouseEvent* /* event */) {
    if (dragNode >= 0) {
        dragNode = -1;
        setCursor(Qt::ArrowCursor);
        update();
    }
}

void NodeArea::mouseMoveEvent(QMouseEvent* event) {
    QPointF p = eventPos(event);
    if (dragNode >= 0) {
        nodes[dragNode] = mapFromPixels(p);
        nodesChanged();     // recompute in real time
        update();
    } else {
        setCursor(searchNode(p) >= 0 ? Qt::OpenHandCursor : Qt::ArrowCursor);
    }
}

void NodeArea::clearNodes() {
    nodes.clear();
    dragNode = -1;
    nodesChanged();
    update();
}

void NodeArea::setNodes(const std::vector<R2Point>& pts) {
    nodes = pts;
    dragNode = -1;
    nodesChanged();
    update();
}
