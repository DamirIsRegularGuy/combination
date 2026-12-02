#ifndef NODEAREA_H
#define NODEAREA_H

#include <vector>
#include <QMouseEvent>
#include "coordwidget.h"

// Drawing area with nodes:
//   left click on empty place  - add a node
//   left press on a node + move - drag the node
//   right click on a node       - remove the node
class NodeArea : public CoordWidget
{
    Q_OBJECT
protected:
    std::vector<R2Point> nodes;
    int dragNode;

    static const int HIT_RADIUS = 9;    // pixels

    int searchNode(const QPointF& pixel) const;
    void drawNodes(QPainter* painter);

    // Called after any change of the nodes
    virtual void nodesChanged() {}

    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

public:
    explicit NodeArea(QWidget* parent = nullptr);
    virtual void clearNodes();
    void setNodes(const std::vector<R2Point>& pts);
};

#endif // NODEAREA_H
