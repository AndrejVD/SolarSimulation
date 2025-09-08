#ifndef ATRAJECTORY_H
#define ATRAJECTORY_H

#include "SolarSystem/SpaceObjects/abstractsobject.h"
#include "Space/SpaceSceneView/Settings/settings.h"

class DrawSettings;

class AbstractTrajectory : public AbstractSObject {
    Q_OBJECT

    enum class Transformation { No = 0, Yes };

public:
    Settings* m_pSettings;

public:
    AbstractTrajectory(Settings*, qreal timeP);
    AbstractTrajectory(Settings*, const QPointF& _center, const QMap<QString, qreal>& elements, qreal factor);
    ~AbstractTrajectory() override = default;

    // virtual interface
    void draw(QPainter* painter, DrawSettings* settings) const override;
    bool mouseInteraction(const QPointF& pos) const override;
    bool inRect(const QRectF& rect, qreal zoomValue) const override;
    void advance() override;

    // setters
    void setTransformation(bool value);
    void setFocus(const QPointF& newFocus);

    // getters
    qreal   eccentricity()      const;
    qreal   timeOfPeriapsis()   const;
    qreal   semiMajorAxis()     const;
    qreal   semiMinorAxis()     const;
    qreal   period()            const;
    QPointF getObjectPosition(qreal trueAnom) const;
    qreal   getFullAngle(qreal trueAnom);

protected:
    QPointF m_pointFocus;

    qreal   m_rTimeOfPeriapsis;
    qreal   m_rEccentricity;
    qreal   m_rSemiMajorAxis;
    qreal   m_rSemiMinorAxis;
    qreal   m_rInclination;
    qreal   m_rLongAscendingNode;
    qreal   m_rPerifocusArgument;
    qreal   m_rMeanMotion;

    qreal   m_rAngle;
    qreal   m_rPeriod;
    qreal   m_rAE;

protected:
    QPointF calculateCenter(const QPointF& focus) const;
    QPointF calculateFocus(const QPointF& center) const;
    virtual bool checkAngle(qreal angle) const;

private:
    qreal getPAngle() const;
    qreal getAE()     const;
    bool checkPoint(QPointF pos) const;

private:
    Transformation m_eTransformation;
};

#endif // ATRAJECTORY_H
