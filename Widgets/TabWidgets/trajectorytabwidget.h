#ifndef TRAJECTORYTABWIDGET_H
#define TRAJECTORYTABWIDGET_H

#include "abstracttabwidget.h"

class TrajectoryTabWidget : public AbstractTabWidget {
    Q_OBJECT
public:
    explicit TrajectoryTabWidget(QWidget* parent = nullptr);
    ~TrajectoryTabWidget() = default;
};

#endif // TRAJECTORYTABWIDGET_H
