#ifndef SIMULATEMOTION_H
#define SIMULATEMOTION_H

#include <QObject>

// forward declaration
class SpaceSceneData;

class SimulateMotion : public QObject {
    Q_OBJECT

    // enumerators to control the simulation
    enum class SimulationState { SimulationOff = 0, SimulationOn };
    enum class SimulationBlock { BlockOff = 0, BlockOn };
    enum       SimulationStep  { Min = 1, Max = 8 };

public:
    SimulateMotion();
    ~SimulateMotion() = default;

    bool isStarted() const;

signals:
    // update information on the widgets
    void timeChanged(int);
    void dateChanged(int);

    void simulationStarted();
    void simulationPaused();

    void simulationBlocked();
    void simulationUnblocked();


public slots:
    // control simulation
    void startSimulation();
    void stopSimulation();
    void resetStartDate();
    void blockSimulation();
    void unblockSimulation();
    void increaseTimeStep();
    void decreaseTimeStep();
    void reverseSimulation();

    void setStartDate(qint64);
    void changeDate(const QDate&);

private:
    // start date of the simulation and time-step
    qreal m_rStartDateJ;
    int   m_nStep;

    // describe the state of the simulation
    SimulationState m_eSimulationState;
    SimulationBlock m_eSimulationBlock;
};

#endif // SIMULATEMOTION_H
