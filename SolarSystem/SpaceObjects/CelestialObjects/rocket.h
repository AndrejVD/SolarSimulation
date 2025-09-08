#ifndef ROCKET_H
#define ROCKET_H

#include "abstractspaceobject.h"

#include <QDateTime>
#include "Space/SpaceSceneView/Settings/settings.h"

class Trajectory;

class Rocket : public AbstractSpaceObject {
    Q_OBJECT

public:
    using TrajectoryPtr = std::shared_ptr<Trajectory>;

    Settings* m_pSettings;

public:
    explicit Rocket(const QMap<QString, QString>&, Settings* settings = nullptr);
    ~Rocket() override = default;

    void prepare(const QDate& date);
    void addTrajectory(TrajectoryPtr trajectory, const QDate& date);

    // Virtual functions
    void    advance() override;
    QString getInfo() const override;

    // Getters
    QDate getStartDate() const;
    QDate getEndDate() const;
    QMap<QString, QString> getOrbitsInfo() const;

    // Setters
    void setWaitingTime(qreal newWaitingTime);
    void setTOF(qreal newTOF);
    void setDV(qreal newDV);
    void setStartDate(const QDate& _startDate);
    void setEndDate(const QDate& _endDate);

    void calculateRequiredPropellant(qreal totalDv, qreal g0 = 9.81);

signals:
    void updateVelocity(const QMap<char, QString>&);
    void getPositions();

public slots:
    void sendInfo(QPointF);

private:
    QMap<qint64, TrajectoryPtr> m_mapTrajectory;

    QDate m_startDate;
    QDate m_endDate;
    qreal m_rTrueAnom;
    qreal m_rMass;
    qreal m_rEmptyMass;
    qreal m_rFuelMass;
    qreal m_rI;
    qreal m_rDV;
    qreal m_rTOF;
    qreal m_rWaitingTime;
    qreal m_rRequiredFuelMass;
};

#endif // ROCKET_H
