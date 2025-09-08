#include "aviewinterface.h"


#include <QStyle>
#include <QResizeEvent>
#include <QShortcut>

AViewInterface::AViewInterface(const QRect& rect, QWidget *parent, Qt::Alignment flags)
    : AHiddenWidget{parent}
    , m_rectShift(rect)
    , m_rect(rect)
    , m_eAligmentFlags(flags) {

    setFixedSize(rect.width(), rect.height());
    setAutoFillBackground(true);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

QRect AViewInterface::getRect() const { return m_rect; }
QSize AViewInterface::getSize() const { return QSize(m_rectShift.width(), m_rectShift.height()); }

void AViewInterface::setSize(const QSize &newSize) {
    m_rectShift.setSize(newSize);
    setFixedSize(newSize);
}
void AViewInterface::setRect(const QRect& rect) {
    m_rect = rect;
    setGeometry(m_rect);
}

void AViewInterface::setOn(bool value)  { hideInterfacePrivate(!value); }
void AViewInterface::setOff(bool value) { hideInterfacePrivate(value); }


///////////////////////////////////////////////////////////////////////////////////////////////////////

void AViewInterface::hideInterface() {
    hideInterfacePrivate(isVisible());
}

void AViewInterface::hideInterfacePrivate(bool value) {
    if(value) {
        setGeometry(QRect(0,0,0,0));
        setFixedSize(0,0);
        hideItem();
    } else {
        setGeometry(m_rect);
        setFixedSize(m_rectShift.width(), m_rectShift.height());
        showItem();
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

QSize AViewInterface::resizeInterface(QResizeEvent*) {
    return QSize(m_rectShift.width(), m_rectShift.height());
}

void AViewInterface::calculateRect(QResizeEvent* event) {
    QSize windowSize = event->size();;
    QSize widgetSize = resizeInterface(event);

    if(m_eAligmentFlags & Qt::AlignLeft)
        m_rect.setX(m_rectShift.x());
    else if(m_eAligmentFlags & Qt::AlignHCenter)
        m_rect.setX(windowSize.width() / 2 + m_rectShift.x() - m_rectShift.width() / 2);
    else if(m_eAligmentFlags & Qt::AlignRight)
        m_rect.setX(windowSize.width() + m_rectShift.x() - m_rectShift.width());

    if(m_eAligmentFlags & Qt::AlignTop)
        m_rect.setY(m_rectShift.y());
    else if(m_eAligmentFlags & Qt::AlignVCenter)
        m_rect.setY(windowSize.height() / 2 + m_rectShift.y() - m_rectShift.height() / 2);
    else if(m_eAligmentFlags & Qt::AlignBottom)
        m_rect.setY(windowSize.height() + m_rectShift.y() - m_rectShift.height());

    m_rect.setSize(widgetSize);
    setGeometry(m_rect);
}

void AViewInterface::keyPressed(Qt::Key) {}

