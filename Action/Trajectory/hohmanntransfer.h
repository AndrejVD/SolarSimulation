#ifndef HOHMANNTRANSFER_H
#define HOHMANNTRANSFER_H

#include "abstracttrajectoryaction.h"

#include <QDateTime>

class AbstractPlanetaryObject;
class Rocket;
class SpaceScene;


class HohmannTransfer : public AbstractTrajectoryAction {
    Q_OBJECT
public:
    HohmannTransfer(const QMap<QString, QString>&, SpaceScene*);
    ~HohmannTransfer() override = default;

public slots:
    void action() override;

private:
    // time of flight
    qreal m_rTH;
    qreal m_rWaitingTime;

    // semi-major axis and ecentricity of the transfer orbit
    qreal m_rA;
    qreal m_rE;

private:
    // transfer orbit and phase anfle
    void setTransferTrajectory();
    void createTrajectory() const;
    void findPhaseAngle();

    // Time section
    QDate findStartDate();
    QDate findEndDate();
    void  findWaitingTime();
    void  findTimeOfFlight();

    // delta V and fuel
    void findDV();
    void findRequiredPropellant();
};

#endif // HOHMANNTRANSFER_H
