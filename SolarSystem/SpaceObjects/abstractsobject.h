#ifndef ABSTRACTSOBJECT_H
#define ABSTRACTSOBJECT_H

#include "SolarSystem/Items/ellipseitem.h"

class AbstractSObject : public EllipseItem  {
    Q_OBJECT

public:
    explicit AbstractSObject(QObject *parent = nullptr);
    explicit AbstractSObject(const QRectF& rect, QObject *parent = nullptr);
    AbstractSObject(qreal centerX, qreal centerY, qreal semiMajor, qreal semiMinor, QObject *parent = nullptr);
    AbstractSObject(const QPointF& center, const QSizeF& radius, QObject *parent = nullptr);
    AbstractSObject(const QPointF& _center, qreal semiMajor, qreal semiMinor, QObject* parent = nullptr);
    ~AbstractSObject() = default;

    virtual QString getInfo() const = 0;

    void setName(const QString&);
    QString name() const;

protected:
    QString m_strName;
};

#endif // ABSTRACTSOBJECT_H
