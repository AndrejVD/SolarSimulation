#include "planet.h"

#include "SolarSystem/SpaceObjects/Trajectory/orbit.h"
#include "Action/DataManagement/loadobjects.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor / Destructor


Planet::Planet(const QString& name, const QMap<QString, qreal>& elements, const QColor& color, Settings* settings, const QPointF& center)
    : AbstractSpaceObject(std::make_shared<Orbit>(center, elements, settings, elements["a"] * 2000), center, 155, 155)  {

    addChild(m_pOrbit);
    m_pOrbit->setName(name + "'s Orbit");
    connect(this, &Planet::hideOrbit, m_pOrbit.get(), &Orbit::hide);

    setName(name);
    setColor(color);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Functions

void Planet::advance() {
    AbstractSpaceObject::advance();
    emit positionChanged(getCenter());
}

// Information displayed on the information widget
QString Planet::getInfo() const {
    LoadObjects l;
    return l.getInfo(SpaceObjectsType::Planets, m_strName);
}

void Planet::addMoon(std::shared_ptr<Moon> moon) {
    addChild(moon);
}

