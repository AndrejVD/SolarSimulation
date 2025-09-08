#ifndef ORBITSETTING_H
#define ORBITSETTING_H

#include <QGroupBox>
#include "constants.h"

class QCheckBox;
class QRadioButton;
class SpaceScene;

class OrbitSetting : public QWidget {
    Q_OBJECT
public:
    OrbitSetting(QWidget* parent = nullptr);

    void setScene(SpaceScene*);

    void keyPressed(Qt::Key key);

signals:
    void orbitShapeChanged(OrbitShape);
    void orbitOrientationChanged(OrbitOrientation);

public slots:
    void changeOrbitShape();
    void changeOrbitOrientation();

    void setOrbitShape(OrbitShape);
    void setOrbitOrientation(OrbitOrientation);

private:
    QRadioButton* m_pCircleOrbitRadioButton;
    QRadioButton* m_pEllepticalOrbitRadioButton;
    QRadioButton* m_pCoaxialOrbitRadioButton;
    QRadioButton* m_pNormalOrbitRadioButton;
};

#endif // ORBITSETTING_H
