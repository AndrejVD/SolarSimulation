#include "trajectory.h"


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor


Trajectory::Trajectory(Settings* settings, const QString& _name, const QDate& _startDate, const QDate& _endDate, const QString& _method)
    :  AbstractTrajectory(settings, _startDate.toJulianDay())
    ,  m_strMethod(_method)
    ,  m_startDate(_startDate)
    ,  m_endDate(_endDate)
    ,  m_rStartAngle(0)
    ,  m_rEndAngle(180)
    ,  m_rDV1(0)
    ,  m_rDV2(0) {

    m_strName = _name;
    setTransformation(false);
}

void Trajectory::initiateTrajectory(qreal _sMajor, qreal _sMinor, qreal _angle, qreal _startAngle, qreal _endAngle) {
    m_rSemiMajorAxis = _sMajor;
    m_rSemiMinorAxis= _sMinor;
    m_rAngle = _angle;

    m_rStartAngleD = _startAngle;
    m_rEndAngleD = _startAngle + _endAngle;

    m_rStartAngle =  _startAngle * 16;
    m_rEndAngle = _endAngle * 16;

    m_rEccentricity = calculateEccentricityca();
    m_rPeriod = calculatePeriod();
    m_rAE = m_rEccentricity * m_rSemiMajorAxis;

    if(_startAngle == 180)
        m_rTimeOfPeriapsis = m_rTimeOfPeriapsis -  m_rPeriod / 2;


    m_pointFocus = m_pSettings->UniverseCenter;

    QPointF center = calculateCenter(m_pointFocus);
    setBoundRect(QRect(center.x() - m_rSemiMajorAxis, center.y() - m_rSemiMinorAxis, 2 * m_rSemiMajorAxis, 2 * m_rSemiMinorAxis));
}

void Trajectory::setTrajectoryInformation(const QColor& _color, qreal _dv1, qreal _dv2) {
    m_rDV1 = _dv1;
    m_rDV2 = _dv2;

    setPen(QPen(_color, 10));
    setBrush(Qt::NoBrush);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Virtual


// render the orbit
void Trajectory::draw(QPainter* painter, DrawSettings*) const {
    painter->save();

    // translate to the center and rotate by the longitude of pericenter angle
    painter->translate(getCenter());
    painter->rotate(-m_rAngle);
    painter->translate(-getCenter());

    // render the orbit
    painter->drawArc(boundRect(), m_rStartAngle, m_rEndAngle);

    // restore painter
    painter->restore();
}

QString Trajectory::getTrajectoryInfo() const {
    QString str = "----------Information---------\n %1"
                  "\nMethod : %2"
                  "\n-----------Time---------------"
                  "\nStart Date : %3"
                  "\nEnd Date : %4"
                  "\nWaiting Time : %5 days"
                  "\nTime of Flight : %6 days"
                  "\n------------DV----------------"
                  "\nTotal dV1 : %7 km/s"
                  "\nTotal dV2 : %8 km/s"
                  "\nTotal dV : %9 km/s"
                  "\nFuel Required : %10 t";



    return str.arg(m_strMethod, m_strMethod, m_startDate.toString("dd.MM.yyyy"), m_endDate.toString("dd.MM.yyyy"), "%5",
                   "%6", QString::number(m_rDV1), QString::number(m_rDV2), "%9", "%10");
}

// print this information on the trajectory information interface
QString Trajectory::getInfo() const {
    QString info =  "%1 "
                   "\nSemi Major Axis : %2 km"
                   "\nSemi Minor Axis : %3 km"
                   "\nEccentricity : %4"
                   "\nInclination : %5"
                   "\nLongitude Ascending Node : %6"
                   "\nPerifocus Argument : %7"
                   "\nTime Of Periapsis : %8"
                   "\nPeriod : %9";

    return  info.arg(m_strName
                    , QString::number(m_rSemiMajorAxis * 149597887.5 / 2000, 'g', 2)
                    , QString::number(m_rSemiMinorAxis * 149597887.5 / 2000, 'g', 2)
                    , QString::number(m_rEccentricity, 'g', 2)
                    , QString::number(m_rInclination, 'g', 2)
                    , QString::number(m_rLongAscendingNode, 'g', 2)
                    , QString::number(m_rPerifocusArgument, 'g', 2)
                    , QString::number(m_rTimeOfPeriapsis, 'g', 2)
                    , QString::number(m_rPeriod));
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////   Private Functions



qreal Trajectory::calculateEccentricityca() {
    qreal a = m_rSemiMajorAxis * 149597887500 / 2000;
    qreal b = m_rSemiMinorAxis * 149597887500 / 2000;
    return sqrt(1 - (b * b) / (a * a));
}

// calculate the period
qreal Trajectory::calculatePeriod() {
    qreal a = m_rSemiMajorAxis * 149597887500 / 2000;

    qreal num = 4 * M_PI * M_PI * std::pow(a,3);
    qreal denom = 1.327124400189e20;
    return sqrt(num / denom) / 86400;
}


bool Trajectory::checkAngle(qreal angle) const {
    return angle < m_rStartAngleD || m_rEndAngleD < angle;
}
