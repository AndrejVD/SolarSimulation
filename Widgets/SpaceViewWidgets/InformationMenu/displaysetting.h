#ifndef DISPLAYSETTING_H
#define DISPLAYSETTING_H

#include <QGroupBox>
#include "constants.h"

class SpaceScene;

class DisplaySetting : public QWidget {
    Q_OBJECT
public:
    DisplaySetting(QWidget* parent = nullptr);

    void setScene(SpaceScene *scene);

    void keyPressed(Qt::Key key);

signals:
    void hideButtonPressed(SpaceObjectsType, bool);
};


#endif // DISPLAYSETTING_H
