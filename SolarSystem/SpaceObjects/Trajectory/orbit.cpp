#include <QtMath>
#include "orbit.h"


///////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor

Orbit::Orbit(const QPointF& _center, const QMap<QString, qreal>& elements, Settings* _settings, qreal factor)
    :  AbstractTrajectory(_settings, _center, elements, factor)
    ,  m_rPerihelion(elements["q"])
    ,  m_rAphelion(elements["dist"]) {

    connect(m_pSettings, &Settings::orientationChanged, this, &Orbit::changeOrientation);
    connect(m_pSettings, &Settings::shapeChanged, this, &Orbit::changeShape);

    setPen(QPen(Qt::white, 3));
    setBrush(Qt::NoBrush);

    QPointF center = calculateCenter(_center);
    setBoundRect(QRect(center.x() - m_rSemiMajorAxis, center.y() - m_rSemiMinorAxis, 2 * m_rSemiMajorAxis, 2 * m_rSemiMinorAxis));
}

///////////////////////////////////////////////////////////////////////////////////////////////////////// Virtual

// get
QString Orbit::getInfo() const {
    QString info =  "%1 "
                    "\nSemi Major Axis : %2 km"
                    "\nSemi Minor Axis : %3 km"
                    "\nEccentricity : %4"
                    "\nInclination : %5"
                    "\nLongitude Ascending Node : %6"
                    "\nPerifocus Argument : %7"
                    "\nPerihelion : %8"
                    "\nAphelion : %9"
                    "\nTime Of Periapsis : %10"
                    "\nPeriod : %11";

    return  info.arg(m_strName
                    , QString::number(m_rSemiMajorAxis * 149597887.5 / 2000, 'g', 2)
                    , QString::number(m_rSemiMinorAxis * 149597887.5 / 2000, 'g', 2)
                    , QString::number(m_rEccentricity, 'g', 2)
                    , QString::number(m_rInclination, 'g', 2)
                    , QString::number(m_rLongAscendingNode, 'g', 2)
                    , QString::number(m_rPerifocusArgument, 'g', 2)
                    , QString::number(m_rPerihelion, 'g', 2)
                    , QString::number(m_rAphelion, 'g', 2)
                    , QString::number(m_rTimeOfPeriapsis, 'g', 2)
                    , QString::number(m_rPeriod));
}


void Orbit::advance() {}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Slots


void Orbit::changeShape() {
    if(m_pSettings->Shape == OrbitShape::Circular) {
        setCenter(m_pointFocus);
        setSize(QSize(2 * m_rSemiMajorAxis, 2 * m_rSemiMajorAxis));
    }
    else {
        setCenter(calculateCenter(m_pointFocus));
        setSize(QSize(2 * m_rSemiMajorAxis, 2 * m_rSemiMinorAxis));
    }
}

void Orbit::changeOrientation() {
    setRotationAngle(m_pSettings->Orientation == OrbitOrientation::Coaxial ? 0 : m_rAngle);
    setCenter(calculateCenter(m_pointFocus));
}

