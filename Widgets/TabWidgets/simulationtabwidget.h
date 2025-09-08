#ifndef SIMULATIONTABWIDGET_H
#define SIMULATIONTABWIDGET_H

#include "abstracttabwidget.h"

class SimulationTabWidget : public AbstractTabWidget {
    Q_OBJECT
public:
    explicit SimulationTabWidget(QWidget *parent = nullptr);
};

#endif // SIMULATIONTABWIDGET_H
