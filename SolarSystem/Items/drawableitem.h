#ifndef DRAWABLEITEM_H
#define DRAWABLEITEM_H

#include <QObject>
#include <QPainter>

class DrawSettings;

class AbstractDrawableItem : public QObject {
    Q_OBJECT

    enum class IsSelected { NotSelected = 0, Selected };
    enum class HideMode   { HideOff = 0, HideOn };

public:
    AbstractDrawableItem(QObject *parent = nullptr);
    explicit AbstractDrawableItem(const QRectF& rect, QObject* parent = nullptr);
    AbstractDrawableItem(qreal x, qreal y, qreal width, qreal height,  QObject* parent = nullptr);
    virtual ~AbstractDrawableItem() = default;

    // Virtual interface
    virtual void advance()                                    = 0;
    virtual void draw(QPainter*, DrawSettings*)         const = 0;
    virtual bool mouseInteraction(const QPointF& pos)   const = 0;
    virtual bool inRect(const QRectF& rect, qreal zoom) const = 0;
    virtual bool comp(const QString&)                   const;

    // Pen & Brush settings
    void selectPen(QPainter*) const;
    void selectBrush(QPainter*) const;

    // Item status
    bool isSelected() const;
    bool isShown()    const;

    void moveBoundRect(const QPointF& center);

    void translateToCenter(QPointF &point) const;
    void translateToScene(QPointF &point) const;
    void rotate(QPointF &point, qreal angle) const;

    // Setters
    void setPen(QPen newPen);
    void setBrush(QBrush newBrush);
    void setBoundRect(QRectF newRect);
    void setSelectedPen(QPen);

    void setSize(QSize newSize);

    void setRotationAngle(qreal newAngle) { m_rRotationAngle = newAngle; }
    qreal rotationAngle() const { return m_rRotationAngle; }

    QPointF getCenter() const;
    void setCenter(const QPointF &newCenter);

    // Getters
    QPen   pen() const;
    QBrush brush() const;
    QRectF boundRect() const;

    // Children
    void addChild(std::shared_ptr<AbstractDrawableItem> child);
    void removeChild(std::shared_ptr<AbstractDrawableItem> child);
    void clearChildren();

    bool hasChildren() const;
    QList<std::shared_ptr<AbstractDrawableItem>>& childrenList();

public slots:
    void select(bool);
    void unselect(bool);

    void show(bool);
    void hide(bool);

private:
    IsSelected  m_IsSelected;
    HideMode    m_eHideMode;

    QPen   m_pen;
    QPen   m_penSelected;
    QBrush m_brush;

    QRectF  m_rectBound;
    QPointF m_pointCenter;

    qreal m_rRotationAngle;

    QList<std::shared_ptr<AbstractDrawableItem>> m_listChildren;
};

#endif // DRAWABLEITEM_H
