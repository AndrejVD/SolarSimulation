#include "biellipticaltransfer.h"

#include <QDateTime>

#include "SolarSystem/SpaceObjects/CelestialObjects/rocket.h"
#include "SolarSystem/SpaceObjects/Trajectory/trajectory.h"


////////////////////////////////////////////////////////////////////////////////////////////// Constructor


BiEllipticalTransfer::BiEllipticalTransfer(const QMap<QString, QString>& settingsMap, SpaceScene* scene)
    : AbstractTrajectoryAction(settingsMap, scene, "Bi-elliptic Transfer")
    , m_pointInterStepCenter(0,0)
    , m_rRotAngle(0)
    , m_rT0(0)
    , m_rRb(0)
    , m_rA1(0)
    , m_rA2(0)
    , m_rDV3(0) {}


////////////////////////////////////////////////////////////////////////////////////////////// Functions


//  main sequence of actions for calculating and setting up the transfer orbit
void BiEllipticalTransfer::action() {
    // calculate characteristics of transfer orbit, time of flight and phase angle
    setTransferTrajectory();
    findTimeOfFlight();
    findPhaseAngle();

    // find departure date
    findWaitingTime();
    m_startDateTime = findStartDate();

    // find arrival date for the first and second transfer orbits
    QDate endDateTime1 = findEndDate(m_rT0 / 86400);
    m_endDateTime = findEndDate(m_rTotalTime);

    // calculate delta Vs
    findDV();
    findRequiredPropellant();

    // create two trajectories
    createFirstTrajectory(m_pRocket, m_rA1, (m_rRb - m_rStartRadius) / (m_rRb + m_rStartRadius), endDateTime1);
    createSecondTrajectory(m_pRocket, m_rA2, (m_rRb - m_rEndRadius) / (m_rRb + m_rEndRadius), endDateTime1);

    endPreparations();
}

// calculate semi-major axis of the transfer orbits
void BiEllipticalTransfer::setTransferTrajectory() {
    // determine the effective ratio of the orbit to be more efficient than Hohmann transfer
    if (m_rEndRadius / m_rStartRadius > 15.58)
        m_rRb = ((m_rEndRadius / m_rStartRadius) + 3) * m_rStartRadius;
    else if(m_rEndRadius < m_rStartRadius)
        m_rRb = 10 * m_rEndRadius;
    else
        m_rRb = 10 * m_rStartRadius;


    // semi-major axis of the transfer orbits
    m_rA1 = (m_rStartRadius + m_rRb) / 2;
    m_rA2 = (m_rRb + m_rEndRadius) / 2;
}



// calculate time of flight for both stages of the transfer orbit
void BiEllipticalTransfer::findTimeOfFlight() {
    // flight time in seconds for first and second thranfer orbit
    m_rT0 = M_PI * sqrt(std::pow(m_rA1,3) / mu);
    qreal t1 = M_PI * sqrt(std::pow(m_rA2,3) / mu);

    // total flight time in seconds and days
    m_rTotalTime = m_rT0 + t1;
    qreal tBh = m_rTotalTime / 86400;

    // setUp to rocket
    m_pRocket->setTOF(tBh);
}


// calculate phase angle
void BiEllipticalTransfer::findPhaseAngle() {
    // total time in days
    qreal tBh = m_rTotalTime / 86400;

    // number of additional rotations of the target planet
    int rot = tBh / m_pEndPosition->getPeriod();
    qreal tB1 = m_rTotalTime - rot * 86400 * m_pEndPosition->getPeriod();
    qreal phaseAngleRad =  -tB1  * sqrt(mu / std::pow(m_rEndRadius, 3));


    qreal phaseAngle = qRadiansToDegrees(phaseAngleRad);
    m_rTotalTime /= 86400;

    if (180 < phaseAngle)
        phaseAngle -= 360;


    m_rPhaseShift = phaseAngle;
}


// calculate required amount of fuel
void BiEllipticalTransfer::findRequiredPropellant() {
    m_pRocket->calculateRequiredPropellant(m_rTotalDV);
}


// calculate delta V
void BiEllipticalTransfer::findDV() {
    qreal mu2 = 2 * mu;

    // find delta V for each burn
    m_rDV1 = sqrt((mu2 / m_rStartRadius) - (mu / m_rA1)) - sqrt(mu/m_rStartRadius);
    m_rDV2 = sqrt((mu2 / m_rRb) - (mu / m_rA2)) - sqrt((mu2 / m_rRb) - (mu / m_rA1));
    m_rDV3 = sqrt((mu2 / m_rEndRadius) - (mu / m_rA2)) - sqrt(mu/m_rEndRadius);
    m_rTotalDV = m_rDV1 + m_rDV2 + m_rDV3;

    // set it to rocket
    m_pRocket->setDV(m_rTotalDV);
}


// calculate waiting time
void BiEllipticalTransfer::findWaitingTime() {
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
        m_rWaitingTime = ( (qDegreesToRadians(m_rPhaseShift) - res + pi2 * k++) / (n2 - n1) ) / 86400;
    } while(m_rWaitingTime < 0);


    m_pRocket->setWaitingTime(m_rWaitingTime);
}

// find departure date
QDate BiEllipticalTransfer::findStartDate() {
    QDate starDateTime = m_pRocket->getEndDate();

    // shift time to departure date
    m_pRocket->m_pSettings->currentDateJul += m_rWaitingTime;

    // advance objects to start positions
    m_pStartPosition->advance();
    m_pEndPosition->advance();

    return starDateTime.addDays(m_rWaitingTime);
}


// find arrival date
QDate BiEllipticalTransfer::findEndDate(qreal tB) {
    return m_startDateTime.addDays(tB);
}


// calculate first transfer orbit
void BiEllipticalTransfer::createFirstTrajectory(std::shared_ptr<Rocket> rocket, qreal a, qreal e, const QDate& _endDate) {
        // scaled characteristics of the orbit
        a = (a / 149597887.5) * 2000.0;
        qreal b = a * sqrt(1-e*e);


        // angle by which trajectory must be rotated to fit the start and end positions
        qreal angle = m_pStartPosition->getFullAngle();
        m_rRotAngle = angle;

        //  Find the center of the intermediate transfer orbit
        qreal ae = a * e;
        QPointF newCenter(m_pRocket->m_pSettings->UniverseCenter.x() + ae * (-1) * std::cos(qDegreesToRadians(angle)),
                          m_pRocket->m_pSettings->UniverseCenter.y() + ae * std::sin(qDegreesToRadians(angle)));

        // center of the first trajectory
        m_pointInterStepCenter = newCenter;

        // Trajectory name
        QString trajectoryName = m_pStartPosition->name() + " -> Inter Point";

        // set start date and create trajectory
        rocket->setStartDate(m_startDateTime);

        // create trajectory
        auto ptr = std::make_shared<Trajectory>(m_pRocket->m_pSettings, trajectoryName, m_startDateTime, _endDate, m_strName);
        ptr->initiateTrajectory(a, b, m_pStartPosition->getFullAngle(), 0, 180);
        ptr->setTrajectoryInformation(Qt::green, m_rDV1, m_rDV2);
        rocket->addTrajectory(ptr, _endDate);
}

// calculate second transfer orbit
void BiEllipticalTransfer::createSecondTrajectory(std::shared_ptr<Rocket> rocket, qreal a, qreal e, const QDate& _starDate) {
    // scaled characteristics of the orbit
    a = (a / 149597887.5) * 2000.0;
    qreal b = a * sqrt(1-e*e);


    // angle by which trajectory must be rotated to fit the start position of the intermediate transfer orbit
    qreal angle = m_rRotAngle;


    // Trajectory name
   // QString trajectoryName =  "Inter Point -> " + targetVec[1]->getName();
    QString trajectoryName = "Inter Point -> " + m_pEndPosition->name();

    // set end date and create trajectory
    rocket->setEndDate(m_endDateTime);


    // create trajectory
    auto ptr = std::make_shared<Trajectory>(m_pRocket->m_pSettings,  trajectoryName, _starDate, m_endDateTime, m_strName);
    ptr->initiateTrajectory(a, b, angle, 180, 180);
    ptr->setTrajectoryInformation(Qt::blue, m_rDV2, m_rDV3);
    rocket->addTrajectory(ptr, m_endDateTime);
}


