#include "hohmanntransfer.h"

#include <QDateTime>

#include "SolarSystem/SpaceObjects/CelestialObjects/rocket.h"
#include "SolarSystem/SpaceObjects/Trajectory/trajectory.h"
#include "Space/SpaceSceneView/spacescene.h"

////////////////////////////////////////////////////////////////////////////////////////////// Constructor


HohmannTransfer::HohmannTransfer(const QMap<QString, QString>& settingsMap,  SpaceScene* scene)
    : AbstractTrajectoryAction(settingsMap, scene, "Hohmann Transfer")
    , m_rTH(0)
    , m_rWaitingTime(0)
    , m_rA(0)
    , m_rE(0) {}


////////////////////////////////////////////////////////////////////////////////////////////// Functions


// main sequence of actions for calculating and setting up the transfer orbit
void HohmannTransfer::action() {

    // calculate characteristics of transfer orbit and phase angle
    setTransferTrajectory();
    findPhaseAngle();

    // Time section
    findTimeOfFlight();
    findWaitingTime();

    m_startDateTime = findStartDate();
    m_endDateTime   = findEndDate();

    // set up rocket and transfer orbit
    findDV();
    findRequiredPropellant();
    createTrajectory();

    endPreparations();
}


// calculate parameters of the transfer orbit: semi-major axis and eccentricity
void HohmannTransfer::setTransferTrajectory() {
    m_rA = (m_rStartRadius + m_rEndRadius) / 2;
    m_rE = 1 - (m_rStartRadius / m_rA);
}


// calculate time of flight in seconds
void HohmannTransfer::findTimeOfFlight() {
    m_rTotalTime = M_PI * sqrt(std::pow(m_rA,3)/mu);
    m_pRocket->setTOF(m_rTotalTime / 86400.0);
}

// calculate the phase angle between planets
void HohmannTransfer::findPhaseAngle() {
    qreal phaseAngle = M_PI * (1 - (1 /(2 * sqrt(2)))* sqrt(std::pow((m_rStartRadius / m_rEndRadius) + 1, 3)));
    m_rPhaseShift = qRadiansToDegrees(phaseAngle);

    if(m_rPhaseShift < -180)
        m_rPhaseShift += 360;
}


// calculate waiting time
void HohmannTransfer::findWaitingTime() {
    // find current angle between planets
    QPointF universeCenter =  m_pRocket->m_pSettings->UniverseCenter;
    QPointF targetPlanet = QPointF(m_pEndPosition->getCenter().x() - universeCenter.x(), -1 * (m_pEndPosition->getCenter().y() - universeCenter.y()));
    QPointF earth = QPointF(m_pStartPosition->getCenter().x() - universeCenter.x(), -1 * (m_pStartPosition->getCenter().y() - universeCenter.y()));
    qreal res = std::atan2(targetPlanet.y() * earth.x() - targetPlanet.x() * earth.y(), targetPlanet.x() * earth.x() + targetPlanet.y() * earth.y());
    qreal n1 = sqrt(mu/std::pow(m_rStartRadius,3));
    qreal n2 = sqrt(mu/std::pow(m_rEndRadius,3));


    // calculate waiting time
    int k = 0;
    qreal pi2 = -2 * M_PI;
    if(m_rEndRadius < m_rStartRadius)
        pi2 *= -1;

    do {
        m_rWaitingTime = ( (qDegreesToRadians(m_rPhaseShift) - res + pi2 * (k++)) / (n2 - n1) ) / 86400;
    } while(m_rWaitingTime < 0);

    // set waiting time
    m_pRocket->setWaitingTime(m_rWaitingTime);
}


// find departure date
QDate HohmannTransfer::findStartDate() {
    QDate starDate = m_pRocket->getEndDate();

    // shift time to departure date
    m_pRocket->m_pSettings->currentDateJul += m_rWaitingTime;

    // advance objects to start positions
    m_pStartPosition->advance();
    m_pEndPosition->advance();

    return starDate.addDays(m_rWaitingTime);
}

// find arrival date
QDate HohmannTransfer::findEndDate() {
    return m_startDateTime.addDays(m_rTotalTime / 86400);
}


// calculate delta V
void HohmannTransfer::findDV() {
    qreal v0 = sqrt(mu / m_rStartRadius);
    qreal v1 = sqrt(mu / m_rEndRadius);

    m_rDV1 = v0 * (sqrt(m_rEndRadius / m_rA) - 1);
    m_rDV2 = v1 * (1 - sqrt(m_rStartRadius / m_rA));
    m_rTotalDV = m_rDV1 + m_rDV2;

    m_pRocket->setDV(m_rTotalDV);
}

// find required amount of fuel
void HohmannTransfer::findRequiredPropellant() {
    m_pRocket->calculateRequiredPropellant(m_rTotalDV);
}



// create trajectory
void HohmannTransfer::createTrajectory() const {
    m_pRocket->m_pSettings->currentDateJul = m_endDateTime.toJulianDay();
    m_pEndPosition->advance();

    // scale semi-major and semi-minor axis
    qreal a2 = (m_rA / 149597887.5) * 2000.0;
    qreal b = a2 * sqrt(1 - m_rE * m_rE);

    // angle by which trajectory must be rotated to fit the start and end positions
    qreal angle = m_pStartPosition->getFullAngle();

   // determine if the start position is perigee or apogee
   int initAngle = 0;
   if(m_pEndPosition->getSemiMajrAxis() < m_pStartPosition->getSemiMajrAxis()) {
       angle += 180;
       initAngle = 180;
    }

    // Name of the trajectory
    QString trajectoryName = m_pStartPosition->name() + " -> " + m_pEndPosition->name();

    // set start and end dates
    m_pRocket->setStartDate(m_startDateTime);
    m_pRocket->setEndDate(m_endDateTime);

    // create trajectory
    auto ptr = std::make_shared<Trajectory>(m_pRocket->m_pSettings, trajectoryName, m_startDateTime, m_endDateTime, m_strName);
    ptr->initiateTrajectory(a2, b, angle, initAngle,180);
    ptr->setTrajectoryInformation(Qt::green,  m_rDV1, m_rDV2);
    m_pRocket->addTrajectory(ptr, m_endDateTime);
}


