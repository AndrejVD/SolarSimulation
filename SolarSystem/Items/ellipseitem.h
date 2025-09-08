#ifndef ELLIPSEITEM_H
#define ELLIPSEITEM_H

#include "drawableitem.h"

class EllipseItem : public AbstractDrawableItem {
    Q_OBJECT

public:
    explicit EllipseItem(QObject *parent = nullptr);
    explicit EllipseItem(const QRectF& rect, QObject *parent = nullptr);
    EllipseItem(qreal centerX, qreal centerY, qreal semiMajor, qreal semiMinor, QObject *parent = nullptr);
    EllipseItem(const QPointF& center, const QSizeF& radius, QObject *parent = nullptr);
    EllipseItem(const QPointF& center, qreal semiMajor, qreal semiMinor, QObject *parent = nullptr);
    ~EllipseItem() = default;

    // Virtual interface
    void draw(QPainter *, DrawSettings *) const override;
    bool mouseInteraction(const QPointF &pos) const override;
    bool inRect(const QRectF &rect, qreal zoom) const override;

private:
    QSizeF m_sizeAxes;
};

#endif // ELLIPSEITEM_H
