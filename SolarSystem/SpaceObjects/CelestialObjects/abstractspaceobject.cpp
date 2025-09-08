#include "abstractspaceobject.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructors

AbstractSpaceObject::AbstractSpaceObject(QObject* parent)
    : AbstractSpaceObject(nullptr, QRectF{}, parent) {}

AbstractSpaceObject::AbstractSpaceObject(AbstractOrbitPtr orbit, const QRectF& rect, QObject* parent)
    : AbstractSObject(rect, parent)
    , m_rTrueAnomaly(0)
    , m_pOrbit(orbit) {}

AbstractSpaceObject::AbstractSpaceObject(AbstractOrbitPtr orbit, const QPointF& center, const QSizeF& radius, QObject* parent)
    : AbstractSpaceObject(orbit, QRectF(center.x() - radius.width(), center.y() - radius.height(), 2 * radius.width(), 2 * radius.height()), parent) {}

AbstractSpaceObject::AbstractSpaceObject(AbstractOrbitPtr orbit, const QPointF& center, qreal semiMajor, qreal semiMinor, QObject* parent)
    : AbstractSpaceObject(orbit, QRectF(center.x() - semiMajor, center.y() - semiMinor, 2 * semiMajor, 2 * semiMinor), parent) {}


//////////////////////////////////////////////////////////////////////////////////////////  Virtual

// solution to the Kepler's equation
void AbstractSpaceObject::advance() {
    m_pOrbit->advance();

    // gets all necessary data for solving the equation
    qreal period = m_pOrbit->period();
    qreal e = m_pOrbit->eccentricity();
    qreal meanMotion = 2 * M_PI / period;

    // calculate the mean anomaly
    qreal M = meanMotion * (m_pOrbit->m_pSettings->currentDateJul - m_pOrbit->timeOfPeriapsis());

    // initial guess E = M
    qreal E = M;
    qreal lastE = E * 10;

    // iteration counter and tolerancce
    int it = 0;
    qreal tol = 1e-14;

    // iterate until the specified accuracy is reached, but not more than 100 iterations
    while(tol < abs(lastE - E) && it != 100) {
        qreal num =  E - e * qSin(E) - M;
        qreal denum = 1 - e * qCos(E);

        // update data
        lastE = E;
        E = E - num / denum;
        ++it;
    }

    // calculation of the true anomaly
    qreal sq = sqrt((1+e) / (1 - e));
    m_rTrueAnomaly = qRadiansToDegrees(2 * qAtan(sq * qTan(E / 2)));

    // find the correct position of the object
    setCenter(m_pOrbit->getObjectPosition(m_rTrueAnomaly));
}


////////////////////////////////////////////////////////////////////////////////////////// Getters

qreal AbstractSpaceObject::getFullAngle() const {
    return m_pOrbit->getFullAngle(m_rTrueAnomaly);
}

qreal AbstractSpaceObject::getSemiMajrAxis() const {
    return m_pOrbit->semiMajorAxis();
}

qreal AbstractSpaceObject::getPeriod() const {
    return m_pOrbit->period();
}

////////////////////////////////////////////////////////////////////////////////////////// Slots

// emits signal to calculate distance between the object and the rocket during flight event
void AbstractSpaceObject::positionCall() {
    emit getPosition(boundRect().center());
}

bool AbstractSpaceObject::comp(const QString& name) const {
    return m_strName == name;
}

void AbstractSpaceObject::setColor(const QColor &color) {
    setPen(color);
    setBrush(color);
}
