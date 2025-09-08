#include "SolarSystem/SpaceObjects/CelestialObjects/moon.h"

#include "SolarSystem/SpaceObjects/Trajectory/orbit.h"


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor / Destructor


Moon::Moon(const QString& name, const QMap<QString, qreal>& elements, const QPointF& parentCenter, Settings* settings)
    : AbstractSpaceObject(std::make_shared<Orbit>(parentCenter, elements, settings, elements["a"] * 5000 + 300), parentCenter, 25, 25) {

    setColor(Qt::green);
    setName(name);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Public Slots

void Moon::setFocus(const QPointF &point) {
    m_pOrbit->setFocus(point);
}

QString Moon::getInfo() const {
    return QString("Name : %1\nType : Natural Satellite").arg(m_strName);
}
