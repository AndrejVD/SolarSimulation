#include "abstracttrajectory.h"


////////////////////////////////////////////////////////////////////////////////////////// Constructors


AbstractTrajectory::AbstractTrajectory(Settings* settings, qreal timeP)
    :  AbstractSObject()
    ,  m_pSettings(settings)
    ,  m_pointFocus{}
    ,  m_rTimeOfPeriapsis{timeP}
    ,  m_rEccentricity{}
    ,  m_rSemiMajorAxis{}
    ,  m_rSemiMinorAxis{}
    ,  m_rInclination{}
    ,  m_rLongAscendingNode{}
    ,  m_rPerifocusArgument{}
    ,  m_rMeanMotion{}
    ,  m_rAngle{}
    ,  m_rPeriod{}
    ,  m_rAE(0)
    ,  m_eTransformation(Transformation::Yes) {}



AbstractTrajectory::AbstractTrajectory(Settings* settings, const QPointF& _center, const QMap<QString, qreal>& elements, qreal a)
    :  AbstractSObject()
    ,  m_pSettings(settings)
    ,  m_pointFocus(_center)
    ,  m_rTimeOfPeriapsis(elements["Tp_jd"])
    ,  m_rEccentricity(elements["e"])
    ,  m_rSemiMajorAxis(a)
    ,  m_rSemiMinorAxis(m_rSemiMajorAxis * sqrt(1 - pow(m_rEccentricity, 2)))
    ,  m_rInclination(elements["i"])
    ,  m_rLongAscendingNode(elements["omega"])
    ,  m_rPerifocusArgument(elements["w"])
    ,  m_rMeanMotion(elements["n"])
    ,  m_rAngle(m_rLongAscendingNode + m_rPerifocusArgument)
    ,  m_rPeriod(elements["p"])
    ,  m_rAE(m_rSemiMajorAxis * m_rEccentricity)
    ,  m_eTransformation(Transformation::Yes){

    setRotationAngle(m_rAngle);
}


////////////////////////////////////////////////////////////////////////////////////////// Virtual

void AbstractTrajectory::advance() {}

bool AbstractTrajectory::checkAngle(qreal) const {
    return false;
}

bool AbstractTrajectory::mouseInteraction(const QPointF& event) const  {
    QPointF pos = event;
    QPointF centers = getCenter();

    translateToCenter(pos);
    rotate(pos, qDegreesToRadians(getPAngle()));


    if(!checkPoint(pos))
        return false;

    translateToScene(pos);


    int dev  = 50;
    qreal firstNumer = std::pow((pos.x() - centers.x()), 2);
    qreal secondNumer = std::pow((pos.y() - centers.y()), 2);

    qreal equation =  firstNumer / std::pow(m_rSemiMajorAxis + dev, 2) + secondNumer / std::pow(m_rSemiMinorAxis + dev, 2);
    qreal equation2 =  firstNumer / std::pow(m_rSemiMajorAxis - dev, 2) + secondNumer / std::pow(m_rSemiMinorAxis - dev, 2);

    if(equation <= 1 && 1 <= equation2)
        return true;

    return false;
}

bool AbstractTrajectory::checkPoint(QPointF pos) const {
    qreal angleD = qRadiansToDegrees(qAtan2(-pos.y(), pos.x()));
    if(angleD < 0)
        angleD += 360;

    // Change
    if(checkAngle(angleD))
        return false;

    return true;
}

void AbstractTrajectory::draw(QPainter *painter, DrawSettings *) const {
    painter->save();

    // translate the coordinates system to the center of the orbit
    // and rotate it by the longitude of pericenter angle
    painter->translate(getCenter());
    painter->rotate(-rotationAngle());
    painter->translate(-getCenter());

    painter->drawEllipse(boundRect());

    painter->restore();
}

bool AbstractTrajectory::inRect(const QRectF &, qreal) const {
    return true;
}

QPointF AbstractTrajectory::calculateCenter(const QPointF& focus) const {
    qreal ae = getAE();
    qreal angleP = getPAngle();

    QPointF newCenter(focus.x() + ae * (-1) * std::cos(qDegreesToRadians(angleP)),
                      focus.y() + ae * std::sin(qDegreesToRadians(angleP)));

    return newCenter;
}

QPointF AbstractTrajectory::calculateFocus(const QPointF&) const {
    return {};
}


////////////////////////////////////////////////////////////////////////////////////////// Functions


QPointF AbstractTrajectory::getObjectPosition(qreal trueAnom) const {
    // gets the correct data for ecentricity and longitude of pericenter
    qreal angleP = getPAngle();
    qreal e = eccentricity();

    // converts angles to radians
    qreal trueAnomRad = qDegreesToRadians(trueAnom);
    qreal angleShiftRad = qDegreesToRadians(angleP);
    qreal rotAngle = trueAnomRad + angleShiftRad;

    // the distance from the main focus to the position of the object
    qreal r = m_rSemiMajorAxis * (1 - e * e) / (1 + e * qCos(trueAnomRad));

    // rotates this 2D vector by the longitude of pericenter angle
    QPointF newCenter (r, 0);
    QPointF newPoint = QPointF(newCenter.x() * std::cos(rotAngle), -newCenter.x() * std::sin(rotAngle));

    // translates the point to the scene reference frame
    newPoint.rx() += m_pointFocus.x();
    newPoint.ry() += m_pointFocus.y();

    // return the obtained point
    return newPoint;
}

////////////////////////////////////////////////////////////////////////////////////////// Getters

qreal AbstractTrajectory::timeOfPeriapsis() const {
    return m_rTimeOfPeriapsis;
}

qreal AbstractTrajectory::semiMajorAxis() const {
    return m_rSemiMajorAxis;
}

qreal AbstractTrajectory::semiMinorAxis() const {
    return m_rSemiMinorAxis;
}

qreal AbstractTrajectory::period() const {
    return m_rPeriod;
}

qreal AbstractTrajectory::getFullAngle(qreal trueAnom) {
    return trueAnom + getPAngle();
}

qreal AbstractTrajectory::eccentricity() const {
    qreal e = m_rEccentricity;

    if(m_eTransformation == Transformation::No)
        return e;

    if (m_pSettings->Shape == OrbitShape::Circular)
        e = 0;

    return e;
}

// get the correct angle of the orbit according to its orientation
qreal AbstractTrajectory::getPAngle() const {
    qreal angle = m_rAngle;

    if(m_eTransformation == Transformation::No)
        return angle;

    if (m_pSettings->Orientation == OrbitOrientation::Coaxial)
        angle = 0;

    return angle;
}

// get the a * e of the orbit according to its shape
qreal AbstractTrajectory::getAE() const{
    qreal ae = m_rAE;

    if(m_eTransformation == Transformation::No)
        return ae;


    if (m_pSettings->Shape == OrbitShape::Circular)
        ae = 0;

    return ae;
}

////////////////////////////////////////////////////////////////////////////////////////// Setters

void AbstractTrajectory::setFocus(const QPointF &newFocus) {
    m_pointFocus = newFocus;
}

void AbstractTrajectory::setTransformation(bool value) {
    m_eTransformation = (value ? Transformation::Yes : Transformation::No);
}

