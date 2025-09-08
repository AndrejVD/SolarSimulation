#include "asteroid.h"
#include "SolarSystem/SpaceObjects/Trajectory/orbit.h"

#include "Space/SceneView/Optimization/drawsettings.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor / Destructor

Asteroid::Asteroid(const QString& name, const QMap<QString, qreal>& elements, Settings* settings, const QPointF& _center)
    : AbstractSpaceObject(std::make_shared<Orbit>(_center, elements, settings, elements["a"] * 2000), _center, 15, 15) {

    setPen(QPen(Qt::blue, 20));
    setSelectedPen(QPen(Qt::white, 20));
    setBrush(Qt::NoBrush);

    setName(name);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Functions

QString Asteroid::getInfo() const {
    return QString("Name : %1\nType : Asteroid").arg(m_strName);
}

void Asteroid::draw(QPainter *painter, DrawSettings*) const {
    painter->drawPoint(boundRect().center());
}

