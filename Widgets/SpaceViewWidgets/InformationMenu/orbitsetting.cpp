#include "orbitsetting.h"

#include <QCheckBox>
#include <QRadioButton>
#include <QShortcut>
#include <QVBoxLayout>

#include "Space/SpaceSceneView/spacescene.h"

OrbitSetting::OrbitSetting(QWidget* parent)
    : QWidget {parent}
    , m_pCircleOrbitRadioButton     (new QRadioButton("Circular Orbits"))
    , m_pEllepticalOrbitRadioButton (new QRadioButton("Elleptical Orbits"))
    , m_pCoaxialOrbitRadioButton    (new QRadioButton("Coaxial Orbits"))
    , m_pNormalOrbitRadioButton     (new QRadioButton("Non-Coaxial Orbits")) {

    // Initial states
    m_pNormalOrbitRadioButton->setChecked(true);
    m_pEllepticalOrbitRadioButton->setChecked(true);

    // Shortcuts
    m_pCircleOrbitRadioButton->setShortcut(Qt::Key_A);
    m_pEllepticalOrbitRadioButton->setShortcut(Qt::Key_S);
    m_pCoaxialOrbitRadioButton->setShortcut(Qt::Key_D);
    m_pNormalOrbitRadioButton->setShortcut(Qt::Key_F);

    // Connections
    // Orbit shape signals
    connect(m_pCircleOrbitRadioButton,     &QRadioButton::clicked, this, &OrbitSetting::changeOrbitShape);
    connect(m_pEllepticalOrbitRadioButton, &QRadioButton::clicked, this, &OrbitSetting::changeOrbitShape);

    // Orbit orientation
    connect(m_pCoaxialOrbitRadioButton, &QRadioButton::clicked, this, &OrbitSetting::changeOrbitOrientation);
    connect(m_pNormalOrbitRadioButton,  &QRadioButton::clicked, this, &OrbitSetting::changeOrbitOrientation);

    // Layouts
    // Orbit Shape Layout
    QGroupBox* shapeGroup = new QGroupBox("Orbits Shape");
    QVBoxLayout* shapeLay = new QVBoxLayout;
    shapeLay->addWidget(m_pCircleOrbitRadioButton);
    shapeLay->addWidget(m_pEllepticalOrbitRadioButton);
    shapeGroup->setLayout(shapeLay);

    // Orbit Orientation Layout
    QGroupBox*  orientationGroup = new QGroupBox("Orbits Orientation");
    QVBoxLayout* orientationLay = new QVBoxLayout;
    orientationLay->addWidget(m_pCoaxialOrbitRadioButton);
    orientationLay->addWidget(m_pNormalOrbitRadioButton);
    orientationGroup->setLayout(orientationLay);

    // Main Layout
    QVBoxLayout* lay = new QVBoxLayout;
    lay->addWidget(shapeGroup);
    lay->addWidget(orientationGroup);
    setLayout(lay);
}


void OrbitSetting::setScene(SpaceScene* scene) {
    connect(this, &OrbitSetting::orbitShapeChanged,       scene, &SpaceScene::setOrbitShape);
    connect(this, &OrbitSetting::orbitOrientationChanged, scene, &SpaceScene::setOrbitOrientation);
}

// change orbit shape
void OrbitSetting::changeOrbitShape() {
    if(m_pCircleOrbitRadioButton->isChecked())
        emit orbitShapeChanged(OrbitShape::Circular);
    else
        emit orbitShapeChanged(OrbitShape::Elleptical);
}

// change orbit orientation
void OrbitSetting::changeOrbitOrientation() {
    if(m_pCoaxialOrbitRadioButton->isChecked())
        emit orbitOrientationChanged(OrbitOrientation::Coaxial);
    else
        emit orbitOrientationChanged(OrbitOrientation::Normal);
}

void OrbitSetting::setOrbitShape(OrbitShape shape) {
    if(shape == OrbitShape::Circular)
        m_pCircleOrbitRadioButton->click();
    else
        m_pEllepticalOrbitRadioButton->click();
}

void OrbitSetting::setOrbitOrientation(OrbitOrientation orientation) {
    if(orientation == OrbitOrientation::Coaxial)
        m_pCoaxialOrbitRadioButton->click();
    else
        m_pNormalOrbitRadioButton->click();
}

void OrbitSetting::keyPressed(Qt::Key key) {
    switch(key) {
    case (Qt::Key_A) :
        m_pCircleOrbitRadioButton->click();
        break;
    case (Qt::Key_S) :
        m_pEllepticalOrbitRadioButton->click();
        break;
    case (Qt::Key_D) :
        m_pCoaxialOrbitRadioButton->click();
        break;
    case (Qt::Key_F) :
        m_pNormalOrbitRadioButton->click();
        break;
    default:
        break;
    }
}
