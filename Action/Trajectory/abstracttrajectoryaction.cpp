#include "abstracttrajectoryaction.h"

#include "Space/SpaceSceneView/spacescene.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/rocket.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/abstractspaceobject.h"

AbstractTrajectoryAction::AbstractTrajectoryAction(const QMap<QString, QString>& settingsMap,  SpaceScene* scene, const QString& _name)
    : m_strName(_name)
    , m_pStartPosition(scene->getPlanetaryObject(settingsMap["Start"]))
    , m_pEndPosition(scene->getPlanetaryObject(settingsMap["End"]))
    , m_pRocket(std::static_pointer_cast<Rocket>(scene->addRocket(settingsMap["Rocket"])))
    , m_rPhaseShift(0)
    , m_rStartRadius(m_pStartPosition->getSemiMajrAxis() * 149597887.5 / 2000.0)
    , m_rEndRadius(m_pEndPosition->getSemiMajrAxis() * 149597887.5 / 2000.0)
    , m_searchDate(QDate::fromString(settingsMap["Date"], "dd.MM.yyyy"))
    , m_startDateTime(m_searchDate)
    , m_endDateTime(m_searchDate)
    , m_rTotalTime(0)
    , m_rWaitingTime(0)
    , m_pScene(scene) {

    // gconnect it to the target planet to calculate the distance between the objects during simulation
    connect(m_pRocket.get(),      &Rocket::updateVelocity,           this,                 &AbstractTrajectoryAction::rocketPositionChanged);
    connect(m_pRocket.get(),      &Rocket::getPositions,             m_pEndPosition.get(), &AbstractSpaceObject::positionCall);
    connect(m_pEndPosition.get(), &AbstractSpaceObject::getPosition, m_pRocket.get(),      &Rocket::sendInfo);


    // Set current time to selected time
    m_pRocket->m_pSettings->currentDateJul = m_startDateTime.toJulianDay();
    m_pRocket->m_pSettings->Shape = OrbitShape::Circular;
    m_pRocket->prepare(m_startDateTime);

    m_pStartPosition->advance();
    m_pEndPosition->advance();
}


std::shared_ptr<AbstractSpaceObject> AbstractTrajectoryAction::getRocket() const {
    return m_pRocket;
}

QMap<QString, QString> AbstractTrajectoryAction::getInfo() const {
    return m_pRocket->getOrbitsInfo();
}

qint64 AbstractTrajectoryAction::getStartDate() const {
    return m_pRocket->m_pSettings->currentDateJul;
}

void AbstractTrajectoryAction::endPreparations() {
    m_pRocket->m_pSettings->currentDateJul = m_pRocket->getStartDate().toJulianDay();
    m_pScene->updateObjects();
}

QDate AbstractTrajectoryAction::getSearchDate() const {
    return m_searchDate;
}

void AbstractTrajectoryAction::setSearchDate(const QDate &newSearchDate) {
    m_searchDate = newSearchDate;
}
