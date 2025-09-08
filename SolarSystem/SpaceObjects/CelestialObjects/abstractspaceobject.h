#ifndef SPACEOBJECT_H
#define SPACEOBJECT_H


#include "SolarSystem/SpaceObjects/abstractsobject.h"
#include "SolarSystem/SpaceObjects/Trajectory/abstracttrajectory.h"

class AbstractSpaceObject : public AbstractSObject {
    Q_OBJECT

public:
    using AbstractOrbitPtr = std::shared_ptr<AbstractTrajectory>;

    explicit AbstractSpaceObject(QObject* parent = nullptr);
    explicit AbstractSpaceObject(AbstractOrbitPtr orbit, const QRectF& rect, QObject *parent = nullptr);
    AbstractSpaceObject(AbstractOrbitPtr orbit, const QPointF& center, const QSizeF& radius, QObject *parent = nullptr);
    AbstractSpaceObject(AbstractOrbitPtr orbit, const QPointF& center, qreal semiMajor, qreal semiMinor, QObject *parent = nullptr);
    ~AbstractSpaceObject() = default;

    // Virtual Interface
    void advance() override;
    bool comp(const QString &name) const override;

    // Getters
    qreal getFullAngle()    const;
    qreal getSemiMajrAxis() const;
    qreal getPeriod()       const;

    void setColor(const QColor &color);

signals:
    void noMoreSpace();
    void getPosition(const QPointF&);

public slots:
    void positionCall();

protected:
    qreal   m_rTrueAnomaly;
    AbstractOrbitPtr m_pOrbit;
};

#endif // SPACEOBJECT_H
