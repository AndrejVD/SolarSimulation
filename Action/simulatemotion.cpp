#include "simulatemotion.h"

#include <QApplication>
#include <QTimer>
#include <QDate>

SimulateMotion::SimulateMotion()
    : m_rStartDateJ(QDate::currentDate().toJulianDay())
    , m_nStep(SimulationStep::Min)
    , m_eSimulationState(SimulationState::SimulationOff)
    , m_eSimulationBlock(SimulationBlock::BlockOff) {}


// check if the simulation is started
bool SimulateMotion::isStarted() const {
    return m_eSimulationState == SimulationState::SimulationOn;
}

void SimulateMotion::startSimulation() {
    // check if simulation is blocked
    if (m_eSimulationBlock == SimulationBlock::BlockOn) {
        emit simulationBlocked();
        return;
    }

    // if not change state
    m_eSimulationState = SimulationState::SimulationOn;
    emit simulationStarted();

    // if simulation is On
    while(m_eSimulationState == SimulationState::SimulationOn) {
        // update objects
        emit timeChanged(m_nStep);

        // give time to process other events
        QTime waitTime = QTime::currentTime().addMSecs(10);
        while (QTime::currentTime() < waitTime)
            QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    }
}

// restart the simulation to the start date
void SimulateMotion::resetStartDate() {
    emit dateChanged(m_rStartDateJ);

    // unblock
    m_eSimulationBlock = SimulationBlock::BlockOff;

    emit timeChanged(m_nStep);
}

// change state of the simulation
void SimulateMotion::stopSimulation() {
    m_eSimulationState = SimulationState::SimulationOff;
    emit simulationPaused();
}

// change the start date of the simulation
void SimulateMotion::setStartDate(qint64 _startDateJ) {
    m_rStartDateJ = _startDateJ;
}

void SimulateMotion::changeDate(const QDate& date) {
    emit dateChanged(date.toJulianDay());
}

// reverse direction of the time
void SimulateMotion::reverseSimulation() {
    if (m_eSimulationBlock == SimulationBlock::BlockOn)
        m_eSimulationBlock = SimulationBlock::BlockOff;

    m_nStep *= -1;
}

// increase the time step
void SimulateMotion::increaseTimeStep() {
    if(qAbs(m_nStep) != SimulationStep::Max)
        m_nStep *= 2;
}

// decrease the time step
void SimulateMotion::decreaseTimeStep() {
    if(qAbs(m_nStep) != SimulationStep::Min)
        m_nStep /= 2;
}

// stop simulation
void SimulateMotion::blockSimulation() {
    if (m_eSimulationState == SimulationState::SimulationOff)
        return;

    emit timeChanged(-m_nStep);

    m_eSimulationState = SimulationState::SimulationOff;
    m_eSimulationBlock = SimulationBlock::BlockOn;

    emit simulationBlocked();
}

void SimulateMotion::unblockSimulation() {
    m_eSimulationBlock = SimulationBlock::BlockOff;

    emit simulationUnblocked();
}

