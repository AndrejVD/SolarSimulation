#ifndef BIELLIPTICALTRANSFER_H
#define BIELLIPTICALTRANSFER_H

#include <QDateTime>
#include <QPointF>
#include "abstracttrajectoryaction.h"

// forward declaration
class AbstractAdvanceObject;
class Rocket;
class SpaceScene;

class BiEllipticalTransfer : public AbstractTrajectoryAction {
    Q_OBJECT
public:
    BiEllipticalTransfer(const QMap<QString, QString>&, SpaceScene*);
    ~BiEllipticalTransfer() override = default;

public slots:
    void action() override;

private:
    // center and orientation of the intermediate transfer orbit
    QPointF m_pointInterStepCenter;
    qreal   m_rRotAngle;

    // intermediate orbit flight time
    qreal m_rT0;

    // distance to the Sun from the apogee of the intermediate transfer orbit
    qreal m_rRb;

    // semi-major axis of the two transfer orbits
    qreal m_rA1;
    qreal m_rA2;

    // delta V for the capture burn
    qreal m_rDV3;


private:
    // transfer orbit and phase anfle
    void setTransferTrajectory();
    void createFirstTrajectory(std::shared_ptr<Rocket>, qreal, qreal, const QDate& _endDate);
    void createSecondTrajectory(std::shared_ptr<Rocket>, qreal, qreal, const QDate& _starDate);
    void findPhaseAngle();

    // Time section
    QDate findStartDate();
    QDate findEndDate(qreal);
    void findTimeOfFlight();
    void findWaitingTime();

    // delta V and fuel
    void findDV();
    void findRequiredPropellant();
};

#endif // BIELLIPTICALTRANSFER_H
