#ifndef NEWTONAREA_H
#define NEWTONAREA_H

#include "nodearea.h"

// Newton interpolation polynomial through the nodes
class NewtonArea : public NodeArea
{
    Q_OBJECT
    bool drawPolynom;
    std::vector<double> newtonPolNodes;
    std::vector<double> newtonPolCoeff;

    void computeInterpol();
    double f(double x) const;
    void drawFunction(QPainter* painter);

protected:
    void paintEvent(QPaintEvent* event) override;
    void nodesChanged() override;

public:
    explicit NewtonArea(QWidget* parent = nullptr);

public slots:
    void onDraw();
    void onClear();
};

#endif // NEWTONAREA_H
