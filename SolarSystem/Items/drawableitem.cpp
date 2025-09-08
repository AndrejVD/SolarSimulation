#include "drawableitem.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Constructors

AbstractDrawableItem::AbstractDrawableItem(QObject *parent)
    : AbstractDrawableItem{QRectF{}, parent} {}

AbstractDrawableItem::AbstractDrawableItem(qreal x, qreal y, qreal width, qreal height, QObject *parent)
    : AbstractDrawableItem(QRectF(x, y, width, height), parent) {}

AbstractDrawableItem::AbstractDrawableItem(const QRectF &rect, QObject *parent)
    : QObject{parent}
    , m_IsSelected(IsSelected::NotSelected)
    , m_eHideMode(HideMode::HideOff)
    , m_pen{}
    , m_penSelected(QPen(Qt::white, 10))
    , m_brush{}
    , m_rectBound(rect)
    , m_pointCenter(rect.center())
    , m_rRotationAngle{} {}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Virtual

bool AbstractDrawableItem::comp(const QString&) const {
    return false;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Item status

bool AbstractDrawableItem::isSelected() const {
    return m_IsSelected == IsSelected::Selected;
}

bool AbstractDrawableItem::isShown()    const {
    return m_eHideMode == HideMode::HideOff;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Pen & Brush settings

void AbstractDrawableItem::selectPen(QPainter* painter) const {
    m_IsSelected == IsSelected::Selected ? painter->setPen(m_penSelected) : painter->setPen(m_pen);
}

void AbstractDrawableItem::selectBrush(QPainter* painter) const {
    painter->setBrush(m_brush);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Setters

void AbstractDrawableItem::setPen(QPen newPen) {
    m_pen = newPen;
}

void AbstractDrawableItem::setSelectedPen(QPen pen) {
    m_penSelected = pen;
}

void AbstractDrawableItem::setBrush(QBrush newBrush)    {
    m_brush = newBrush;
}

void AbstractDrawableItem::setBoundRect(QRectF newRect) {
    m_rectBound = newRect;
    m_pointCenter = newRect.center();
}

void AbstractDrawableItem::setCenter(const QPointF& newCenter) {
    m_pointCenter = newCenter;
    m_rectBound.moveCenter(newCenter);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Getters

QPointF AbstractDrawableItem::getCenter() const {
    return m_pointCenter;
}

QPen AbstractDrawableItem::pen() const {
    return m_pen;
}

QBrush AbstractDrawableItem::brush() const {
    return m_brush;
}

QRectF AbstractDrawableItem::boundRect() const {
    return m_rectBound;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Children

void AbstractDrawableItem::addChild(std::shared_ptr<AbstractDrawableItem> child) {
    m_listChildren.append(child);
}

void AbstractDrawableItem::removeChild(std::shared_ptr<AbstractDrawableItem> child) {
    m_listChildren.removeOne(child);
    child->clearChildren();
}

QList<std::shared_ptr<AbstractDrawableItem>>& AbstractDrawableItem::childrenList() {
    return m_listChildren;
}

bool AbstractDrawableItem::hasChildren() const {
    return !m_listChildren.isEmpty();
}

void AbstractDrawableItem::clearChildren() {
    for (auto &child : m_listChildren)
        child->clearChildren();

    m_listChildren.clear();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Slots

void AbstractDrawableItem::select(bool cond) {
    m_IsSelected = (cond ? IsSelected::Selected : IsSelected::NotSelected);
}

void AbstractDrawableItem::unselect(bool cond) {
    m_IsSelected = (cond ? IsSelected::NotSelected : IsSelected::Selected);
}

void AbstractDrawableItem::show(bool cond) {
    m_eHideMode = (cond ? HideMode::HideOff : HideMode::HideOn);
}

void AbstractDrawableItem::hide(bool cond)  {
    m_eHideMode = (cond ? HideMode::HideOn : HideMode::HideOff);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////  Transformations

void AbstractDrawableItem::translateToCenter(QPointF &point) const {
    point -= m_pointCenter;
}

void AbstractDrawableItem::translateToScene(QPointF &point)  const{
    point += m_pointCenter;
}

void AbstractDrawableItem::rotate(QPointF &point, qreal angle) const {
    QPointF newP(point.x() * std::cos(angle) - point.y() * std::sin(angle),
                 point.x() * std::sin(angle) + point.y() * std::cos(angle));
    point = newP;
}

void AbstractDrawableItem::moveBoundRect(const QPointF& center) {
    m_rectBound.moveCenter(center);
}
void AbstractDrawableItem::setSize(QSize newSize) {
    m_rectBound.setSize(newSize);
}
