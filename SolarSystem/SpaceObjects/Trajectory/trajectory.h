#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include <SolarSystem/SpaceObjects/Trajectory/abstracttrajectory.h>

#include <QDate>

class Trajectory : public AbstractTrajectory {
    Q_OBJECT
public:
    Trajectory(Settings* settings, const QString& name, const QDate&, const QDate&, const QString&);
    ~Trajectory() override = default;

    void initiateTrajectory(qreal sMajor, qreal sMinor, qreal _angle, qreal _startAngle, qreal _endAngle);
    void setTrajectoryInformation(const QColor& _color = Qt::green, qreal dv1 = 0, qreal dv2 = 0);

    // virtual functions
    QString getInfo() const override;
    void    draw(QPainter* painter, DrawSettings* settings) const override;


    QString getTrajectoryInfo() const;

private:
    // basic information about the trajectory
    QString m_strMethod;
    QDate   m_startDate;
    QDate   m_endDate;

    // start and end angles
    qreal m_rStartAngle;
    qreal m_rEndAngle;

    qreal m_rStartAngleD;
    qreal m_rEndAngleD;

    // delta Vs at the initial and final points
    qreal m_rDV1;
    qreal m_rDV2;

private:
    qreal calculatePeriod();
    qreal calculateEccentricityca();
    bool  checkAngle(qreal angle) const override;
};

#endif // TRAJECTORY_H
