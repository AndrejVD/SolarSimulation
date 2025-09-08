#include "ellipseitem.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Constructors

EllipseItem::EllipseItem(QObject *parent)
    : EllipseItem(QRectF(), parent) {}

EllipseItem::EllipseItem(const QRectF& rect, QObject *parent)
    : AbstractDrawableItem(rect, parent)
    , m_sizeAxes(rect.size() / 2) {}

EllipseItem::EllipseItem(qreal centerX, qreal centerY, qreal semiMajor, qreal semiMinor, QObject *parent)
    : EllipseItem(QRectF(centerX - semiMajor, centerY - semiMinor, 2 * semiMajor, 2 * semiMinor), parent) {}

EllipseItem::EllipseItem(const QPointF& center, const QSizeF& radius, QObject *parent)
    : EllipseItem(QRectF(center.x() - radius.width(), center.y() - radius.height(), 2 * radius.width(), 2 * radius.height()), parent) {}

EllipseItem::EllipseItem(const QPointF &center, qreal semiMajor, qreal semiMinor, QObject *parent)
    : EllipseItem(QRectF(center.x() - semiMajor, center.y() - semiMinor, 2 * semiMajor, 2 * semiMinor), parent) {}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Virtual

void EllipseItem::draw(QPainter* painter, DrawSettings*) const {
    painter->drawEllipse(boundRect());
}

bool EllipseItem::mouseInteraction(const QPointF& pos) const {
    // get center point of the object
    QPointF centerO = boundRect().center();

    // calculates the distance to the center from the mouse position
    qreal dist = std::pow(centerO.x() - pos.x(), 2) + std::pow(centerO.y() - pos.y(), 2);
    qreal radS = std::pow(m_sizeAxes.width(), 2);

    return dist <= radS;
}

bool EllipseItem::inRect(const QRectF& rect, qreal zoom) const {
    return rect.contains(boundRect().center() * zoom);
}


