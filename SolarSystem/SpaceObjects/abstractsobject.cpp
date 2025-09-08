#include "abstractsobject.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Constructors

AbstractSObject::AbstractSObject(QObject* parent)
    : AbstractSObject(QRect{}, parent) {}

AbstractSObject::AbstractSObject(const QRectF& rect, QObject* parent)
    : EllipseItem(rect, parent) {}

AbstractSObject::AbstractSObject(qreal centerX, qreal centerY, qreal semiMajor, qreal semiMinor, QObject* parent)
    : AbstractSObject(QRectF(centerX - semiMajor, centerY - semiMinor, 2 * semiMajor, 2 * semiMinor), parent) {}

AbstractSObject::AbstractSObject(const QPointF& center, const QSizeF& radius, QObject* parent)
    : AbstractSObject(QRectF(center.x() - radius.width(), center.y() - radius.height(), 2 * radius.width(), 2 * radius.height()), parent) {}

AbstractSObject::AbstractSObject(const QPointF& center, qreal semiMajor, qreal semiMinor, QObject* parent)
    : AbstractSObject(QRectF(center.x() - semiMajor, center.y() - semiMinor, 2 * semiMajor, 2 * semiMinor), parent) {}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Functions

void AbstractSObject::setName(const QString& newName) {
    m_strName = newName;
}

QString AbstractSObject::name() const {
    return m_strName;
}
