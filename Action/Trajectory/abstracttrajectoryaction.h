#ifndef TRAJECTORYACTION_H
#define TRAJECTORYACTION_H

#include <QDateTime>


// forward declarations
class AbstractSpaceObject;
class Rocket;
class SpaceScene;

// Abstract Trajectory class
class AbstractTrajectoryAction : public QObject {
    Q_OBJECT
public:
    AbstractTrajectoryAction(const QMap<QString, QString>&, SpaceScene*, const QString&);
    virtual ~AbstractTrajectoryAction() = default;

    std::shared_ptr<AbstractSpaceObject> getRocket() const;

    QMap<QString, QString> getInfo() const;
    qint64 getStartDate() const;

    void endPreparations();

    QDate getSearchDate() const;
    void setSearchDate(const QDate &newSearchDate);

signals:
    void rocketPositionChanged(const QMap<char, QString>&);

public slots:
    virtual void action() = 0;

protected:
    QString m_strName;

    std::shared_ptr<AbstractSpaceObject> m_pStartPosition;
    std::shared_ptr<AbstractSpaceObject> m_pEndPosition;

    std::shared_ptr<Rocket> m_pRocket;

    // start angle
    qreal m_rPhaseShift;

    // radii of initial and final orbits
    qreal m_rStartRadius;
    qreal m_rEndRadius;

    // start end dates
    QDate m_searchDate;
    QDate m_startDateTime;
    QDate m_endDateTime;

    qreal m_rTotalTime;;
    qreal m_rWaitingTime;

    // delta Vs
    qreal m_rDV1;
    qreal m_rDV2;
    qreal m_rTotalDV;

    SpaceScene* m_pScene;

    // Standard gravitational parameter of the sun
    static constexpr qreal mu = 1.32712440018e11;
};

#endif // TRAJECTORYACTION_H
