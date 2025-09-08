#include "rocket.h"

#include "SolarSystem/SpaceObjects/Trajectory/abstracttrajectory.h"
#include "SolarSystem/SpaceObjects/Trajectory/trajectory.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor


Rocket::Rocket(const QMap<QString, QString>& info, Settings* settings)
    :  AbstractSpaceObject(nullptr, QRectF(0,0, 80, 80))
    ,  m_pSettings(settings)
    ,  m_startDate{}
    ,  m_endDate{}
    ,  m_rTrueAnom{}
    ,  m_rMass(info["gross_mass"].toDouble())
    ,  m_rEmptyMass(info["empty_mass"].toDouble())
    ,  m_rFuelMass(info["propellant_mass"].toDouble())
    ,  m_rI(info["specific_impulse"].toDouble())
    ,  m_rDV{}
    ,  m_rTOF{}
    ,  m_rWaitingTime{}
    ,  m_rRequiredFuelMass{} {

    setName(info["Name"]);
    setColor(Qt::yellow);
}

void Rocket::addTrajectory(TrajectoryPtr trajectory, const QDate& _date) {
    m_mapTrajectory[_date.toJulianDay()] = trajectory;

    addChild(trajectory);
}

void Rocket::prepare(const QDate &date) {
    m_startDate = date;
    m_endDate = date;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Virtual


QString Rocket::getInfo()    const {
    return "Rocket : " + m_strName;
}


void Rocket::advance() {
    auto it = m_mapTrajectory.lowerBound(m_pSettings->currentDateJul);
    if(m_pSettings->currentDateJul < m_startDate.toJulianDay() || it == m_mapTrajectory.end()) {
        emit noMoreSpace();
        return;
    }

    m_pOrbit = it.value();
    AbstractSpaceObject::advance();
    emit getPositions();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Functions


void Rocket::calculateRequiredPropellant(qreal totalDv, qreal g0) {
    qreal massi = m_rMass;
    qreal I = m_rI;

    qreal c = I * g0;
    qreal poww = qAbs(totalDv) * 1000 / c;
    qreal massf = massi *(1- std::pow(M_E, -poww));
    m_rRequiredFuelMass = massf;
}



// This information will be displayed on the trajectory interface widget
QMap<QString, QString> Rocket::getOrbitsInfo() const {
    QMap<QString, QString> map;
    for(auto [key, trajectory] : m_mapTrajectory.asKeyValueRange()) {
        QString info = trajectory->getTrajectoryInfo();
        map[trajectory->name()] = info.arg(QString::number(int(m_rWaitingTime)),
                                           QString::number(int(m_rTOF)),
                                           QString::number(m_rDV),
                                           QString::number(m_rRequiredFuelMass));
    }

    return map;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Slot


// sensd the information about velocity of the rocket and distance to the target object
void Rocket::sendInfo(QPointF targetCenter) {
    int dist = sqrt(std::pow((targetCenter.x() - getCenter().x()), 2)
                    + std::pow((targetCenter.y() - getCenter().y()), 2)) * 149597887.5 / 2000.0;;

    qreal trueAnomRad = qDegreesToRadians(m_rTrueAnomaly);
    qreal e = m_pOrbit->eccentricity();

    qreal mu = 1.32712440018e11;
    qreal a = m_pOrbit->semiMajorAxis() * 149597887.5 / 2000.0;
    qreal r = a * (1 - e * e) / (1 + e * qCos(trueAnomRad));
    qreal v = sqrt(mu * ((2/r) - (1/a)));

    QMap<char, QString> infoMap;
    infoMap['d'] = QString::number(dist) + "km";
    infoMap['v'] = QString::number(v) + "km/s";
    emit updateVelocity(infoMap);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Setters

void Rocket::setStartDate(const QDate& newStartDate) {
    m_startDate = newStartDate;
}

void Rocket::setEndDate(const QDate& newEndDate) {
    m_endDate = newEndDate;
}

void Rocket::setDV(qreal newDV) {
    m_rDV = newDV;
}

void Rocket::setTOF(qreal newTOF) {
    m_rTOF = newTOF;
}

void Rocket::setWaitingTime(qreal newWaitingTime) {
    m_rWaitingTime = newWaitingTime;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Getters

QDate Rocket::getStartDate() const {
    return m_startDate;
}

QDate Rocket::getEndDate()   const {
    return m_endDate;
}

